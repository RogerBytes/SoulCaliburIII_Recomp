// The start-up loading screen. With this game's save on the card, the screens before the Namco logo (the start, the
// memory card's check: scenes 0x0, 0x1, 0x22 and 0x23) are hidden under black with a spinner at the bottom right and
// "Loading" in the game's language, muted, and run as fast as the PC goes (nothing of them is seen or heard: the card's
// check, about 4 s of messages, takes a moment). Then the Namco logo, as the game draws it (the texture pack's copy
// with it), with the spinner while the game loads its data under it (scene 0x2's steps, 0 to 8); once they are done,
// the spinner goes and the logos can be skipped at once. Since Dec. 2026 the logo itself is hidden too, and the logos and
// screens after it are passed by themselves: the intro film comes once the loads are done (sc3_frame.cpp). With no save on the card, the game's own screens (it asks to make
// one), and the spinner over the Namco logo all the same. SC3_MODERN_START=0: the game's own start-up, as on the PS2. A card's screen still on after 20 s of it (one that
// waits for the player: a damaged save) is shown.
//
// The spinner is Ludis's loading screen's (lib/zgu_screen_draw.py draw_spinner): 8 white spokes with round ends, 2.4
// pixels wide from radius - 3 to radius (radius = 20 / 2 - 2), spoke i at angle + i * 2 pi / 8 with an opacity of
// (i + 1) / 8, the angle 0.35 further every 60 ms; 28 pixels from the right, 24 from the bottom, the words 10 pixels
// to its left at 16 pixels, light grey (0.91). Its sizes in pixels of a 1080-line screen.
#include "sc3_log.h"
#include "sc3_draw.h"
#include "sc3_port.h"

#include "bozo/render/renderer.h"
#include "bozo/render/texture.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>

namespace sc3::loading
{
    namespace
    {
        constexpr uint32_t kCardCheck = 0x23u, kPalQuestion = 0x22u, kNamcoLogo = 0x2u;
        constexpr float kLeft = 2048.0f - 320.0f, kTop = 2048.0f - 224.0f, kWidth = 640.0f, kHeight = 448.0f;
        constexpr double kGiveUpSeconds = 20.0; // the card's check hidden at most this long (its frames go fast, hidden)
        constexpr uint64_t kLoadsMax = 900u;  // frames of the Namco logo's loads with the spinner at most
        constexpr uint64_t kDiscIdle = 20u;   // frames with no disc read: the Namco logo's loads are done
        constexpr float kPixel = 448.0f / 1080.0f; // a pixel of a 1080-line screen, in the GS's lines
        constexpr float kPi = 3.14159265f;

        bool g_enabled = true, g_save = false, g_hiddenOver = false, g_gaveUp = false, g_spinnerOver = false;
        std::atomic<bool> g_hidden{false};
        bool g_spinner = false, g_curtain = false;
        // Modern start-up: the Namco logo with PRESS START in the title's loop (scene 0xD, after a demo): never shown
        // (black, no spinner).
        constexpr uint32_t kNamcoLoop = 0xDu;
        bool g_namcoLoop = false;
        // The modern start-up, from the Namco logo's end to the intro film's first picture (the logos and screens passed
        // under it, the game's fades): black with the spinner, one wait with the loading screen's (it was black alone).
        bool g_waitFilm = false, g_waitedFilm = false;
        uint64_t g_waitFrames = 0;
        uint32_t g_scene = ~0u;
        uint64_t g_sceneFrames = 0, g_frames = 0, g_lastRead = 0;
        std::chrono::steady_clock::time_point g_sceneSince = std::chrono::steady_clock::now();
        const auto g_start = std::chrono::steady_clock::now();

        // The words: an image the window makes (setText), cut to the letters' ink, white.
        std::shared_ptr<bozo::render::Texture> g_text, g_waitText;

        bozo::render::Material flat()
        {
            bozo::render::Material m;
            m.textured = false;
            m.blend = bozo::render::Material::Blend::Alpha;
            m.depthTest = false;
            m.depthWrite = false;
            return m;
        }

        void vertex(std::vector<bozo::render::Vertex> &v, float x, float y, uint32_t rgba, float u = 0.0f, float t = 0.0f)
        {
            bozo::render::Vertex p;
            p.x = x, p.y = y, p.u = u, p.v = t, p.rgba = rgba;
            v.push_back(p);
        }

        void quad(std::vector<bozo::render::Vertex> &v, float x0, float y0, float x1, float y1, uint32_t rgba)
        {
            const float xs[4] = {x0, x1, x0, x1}, ys[4] = {y0, y0, y1, y1}, us[4] = {0, 1, 0, 1}, ts[4] = {0, 0, 1, 1};
            for (int i : {0, 1, 2, 1, 3, 2})
                vertex(v, xs[i], ys[i], rgba, us[i], ts[i]);
        }

        // A spoke: a line `width` pixels wide from a to b (pixels about the centre) with round ends, as one shape (its
        // pieces do not overlap: no part of it twice as opaque). xPixel: a pixel across in GS columns per GS line.
        void spoke(std::vector<bozo::render::Vertex> &v, float cx, float cy, float xPixel, float ax, float ay, float bx, float by,
                   float width, uint32_t rgba)
        {
            const auto at = [&](float px, float py) { vertex(v, cx + px * kPixel * xPixel, cy + py * kPixel, rgba); };
            const float dx = bx - ax, dy = by - ay, length = std::max(1e-4f, std::sqrt(dx * dx + dy * dy));
            const float nx = -dy / length * width * 0.5f, ny = dx / length * width * 0.5f;
            // The body.
            at(ax + nx, ay + ny), at(bx + nx, by + ny), at(ax - nx, ay - ny);
            at(bx + nx, by + ny), at(bx - nx, by - ny), at(ax - nx, ay - ny);
            // The ends: half discs, outward.
            constexpr int kSteps = 8;
            const float base = std::atan2(ny, nx);
            for (int end = 0; end < 2; ++end)
            {
                const float ex = end == 0 ? ax : bx, ey = end == 0 ? ay : by, turn = end == 0 ? 0.0f : kPi;
                for (int k = 0; k < kSteps; ++k)
                {
                    const float a0 = base + turn + kPi * static_cast<float>(k) / kSteps;
                    const float a1 = base + turn + kPi * static_cast<float>(k + 1) / kSteps;
                    at(ex, ey);
                    at(ex + std::cos(a0) * width * 0.5f, ey + std::sin(a0) * width * 0.5f);
                    at(ex + std::cos(a1) * width * 0.5f, ey + std::sin(a1) * width * 0.5f);
                }
            }
        }

        // A GS column's width against a GS line's height on the window (640 x 448 shown 16:9 or 4:3): a pixel across, in
        // GS columns (per GS line of height).
        float pixelAcross()
        {
            const float columnWidth = 448.0f * (twoD::screenWide() ? 16.0f / 9.0f : 4.0f / 3.0f) / 640.0f;
            return 1.0f / columnWidth;
        }

        // The spinner's spokes about (cx, cy), `scale` times its size.
        void drawSpokes(bozo::render::Renderer &renderer, float cx, float cy, float scale)
        {
            const float xPixel = pixelAcross();
            const float radius = (20.0f * 0.5f - 2.0f) * scale;
            const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - g_start).count();
            const float angle = 0.35f * static_cast<float>(std::floor(ms / 60.0));
            std::vector<bozo::render::Vertex> v;
            constexpr int kSpokes = 8;
            for (int i = 0; i < kSpokes; ++i)
            {
                const float a = angle + static_cast<float>(i) * (2.0f * kPi / kSpokes);
                const uint32_t alpha = static_cast<uint32_t>(std::lround(128.0f * static_cast<float>(i + 1) / kSpokes));
                spoke(v, cx, cy, xPixel, (radius - 3.0f * scale) * std::cos(a), (radius - 3.0f * scale) * std::sin(a), radius * std::cos(a),
                      radius * std::sin(a), 2.4f * scale, (alpha << 24) | 0x00808080u);
            }
            renderer.draw(flat(), draw::kIdentity, v.data(), static_cast<uint32_t>(v.size()));
        }

        // Quick saves, the memory card busy (its own box and message hidden): a box of ours at the screen's middle, flat
        // black at the help band's alpha (0x55), "Please wait" in it (the game's language), the spinner under the words,
        // 1.5 times the loading screen's sizes.
        void drawCardWait(bozo::render::Renderer &renderer)
        {
            const float xPixel = pixelAcross();
            constexpr float kScale = 1.5f, kFont = 16.0f * kScale, kSpinner = 20.0f * kScale, kGap = 14.0f * kScale;
            constexpr float kPadX = 40.0f * kScale, kPadY = 18.0f * kScale, kMinWide = 260.0f * kScale;
            const float textHigh = g_waitText ? static_cast<float>(g_waitText->height) / 4.0f * (kFont / 16.0f) : 0.0f;
            const float textWide = g_waitText ? static_cast<float>(g_waitText->width) / 4.0f * (kFont / 16.0f) : 0.0f;
            // Sizes in pixels of a 1080-line screen.
            const float boxWide = std::max(kMinWide, textWide + 2.0f * kPadX);
            const float boxHigh = kPadY + (g_waitText ? textHigh + kGap : 0.0f) + kSpinner + kPadY;
            const float cx = kLeft + kWidth * 0.5f, cy = kTop + kHeight * 0.5f;
            const float x0 = cx - boxWide * 0.5f * kPixel * xPixel, x1 = cx + boxWide * 0.5f * kPixel * xPixel;
            const float y0 = cy - boxHigh * 0.5f * kPixel, y1 = cy + boxHigh * 0.5f * kPixel;
            std::vector<bozo::render::Vertex> v;
            quad(v, x0, y0, x1, y1, 0x55000000u);
            renderer.draw(flat(), draw::kIdentity, v.data(), static_cast<uint32_t>(v.size()));
            float top = y0 + kPadY * kPixel;
            if (g_waitText)
            {
                const float h = textHigh * kPixel, w = textWide * kPixel * xPixel;
                v.clear();
                quad(v, cx - w * 0.5f, top, cx + w * 0.5f, top + h, 0x80747474u);
                bozo::render::Material m = flat();
                m.textured = true;
                m.clampU = m.clampV = true;
                renderer.draw(m, draw::kIdentity, v.data(), static_cast<uint32_t>(v.size()), g_waitText);
                top += h + kGap * kPixel;
            }
            drawSpokes(renderer, cx, top + kSpinner * 0.5f * kPixel, kScale);
        }

        // At the bottom right, the words left of it.
        void drawSpinner(bozo::render::Renderer &renderer)
        {
            const float xPixel = pixelAcross();
            constexpr float kSize = 20.0f, kMarginRight = 28.0f, kMarginBottom = 24.0f, kGap = 10.0f, kFont = 16.0f;
            const float cx = kLeft + kWidth - (kMarginRight + kSize * 0.5f) * kPixel * xPixel;
            const float cy = kTop + kHeight - (kMarginBottom + kSize * 0.5f) * kPixel;
            drawSpokes(renderer, cx, cy, 1.0f);
            std::vector<bozo::render::Vertex> v;
            if (!g_text)
                return;
            // The words (an image made at 4 times the font's 16 pixels, cut to their ink): their ink centred on the
            // spinner's height, 10 pixels left of it; 0.91 grey.
            const float h = static_cast<float>(g_text->height) / 4.0f * kPixel * (kFont / 16.0f);
            const float w = static_cast<float>(g_text->width) / 4.0f * kPixel * xPixel;
            const float right = cx - (kSize * 0.5f + kGap) * kPixel * xPixel;
            v.clear();
            quad(v, right - w, cy - h * 0.5f, right, cy + h * 0.5f, 0x80747474u);
            bozo::render::Material m = flat();
            m.textured = true;
            m.clampU = m.clampV = true;
            renderer.draw(m, draw::kIdentity, v.data(), static_cast<uint32_t>(v.size()), g_text);
        }
    }

    namespace
    {
        std::atomic<bool> g_modern = []
        {
            const char *modern = std::getenv("SC3_MODERN_START");
            return modern == nullptr || *modern == '\0' || *modern != '0';
        }();
    }

    bool modernStart() { return g_modern.load(std::memory_order_relaxed); }
    void setModernStart(bool on) { g_modern.store(on, std::memory_order_relaxed); }

    void setCard(const std::string &, bool saveOnCard)
    {
        g_enabled = modernStart();
        g_save = saveOnCard && g_enabled;
    }

    void setWaitText(std::vector<uint32_t> rgba, uint32_t width, uint32_t height)
    {
        if (rgba.empty() || width == 0u || height == 0u)
            return;
        auto text = std::make_shared<bozo::render::Texture>();
        text->width = width, text->height = height, text->rgba = std::move(rgba), text->key = 0x5741495457414954ull, text->version = 1;
        g_waitText = std::move(text);
    }

    void setText(std::vector<uint32_t> rgba, uint32_t width, uint32_t height)
    {
        if (width == 0u || height == 0u || rgba.size() != static_cast<size_t>(width) * height)
            return;
        auto text = std::make_shared<bozo::render::Texture>();
        text->width = width, text->height = height, text->rgba = std::move(rgba), text->key = 0x4C4F414449474E47ull, text->version = 1;
        g_text = std::move(text);
    }

    bool active() { return g_hidden.load(std::memory_order_relaxed); }

    void noteDiscRead() { g_lastRead = g_frames; }

    void setCurtain(bool on) { g_curtain = on && g_enabled; }

    // Not while the spinner turns: its picture goes on (the wait for the intro film is drawn black, with it).
    bool curtain() { return g_curtain && !g_spinner && !g_waitFilm; }

    void noteFilm(bool shown)
    {
        if (shown && g_waitFilm)
        {
            g_waitFilm = false;
            g_hidden.store(false, std::memory_order_relaxed);
        }
    }

    void frame(uint32_t scene, uint32_t namcoStep)
    {
        ++g_frames;
        if (scene != g_scene)
        {
            // The Namco logo passed (modern start-up): the wait for the intro film.
            if (g_enabled && g_scene == kNamcoLogo && !g_waitedFilm)
                g_waitFilm = g_waitedFilm = true, g_waitFrames = 0;
            // The title's loop, after a demo (0x8): the Namco logo with PRESS START (0xD, 4 s, then the title).
            g_namcoLoop = modernStart() && scene == kNamcoLoop && g_scene == 0x8u;
            g_scene = scene, g_sceneFrames = 0, g_sceneSince = std::chrono::steady_clock::now();
            if (scene == kNamcoLogo)
                g_lastRead = g_frames; // its loads start with it
        }
        else
            ++g_sceneFrames;
        // Hidden: the screens before the Namco logo, with a save on the card.
        bool hidden = false;
        if (g_save && !g_hiddenOver && !g_gaveUp)
        {
            if (scene <= 0x1u || scene == kPalQuestion || scene == kCardCheck)
            {
                hidden = true;
                if (scene == kCardCheck &&
                    std::chrono::duration<double>(std::chrono::steady_clock::now() - g_sceneSince).count() >= kGiveUpSeconds)
                {
                    g_gaveUp = true, hidden = false;
                    sc3::log::printf("[sc3:loading] the card's check still on after %.0f s: its own screens shown\n", kGiveUpSeconds);
                }
            }
            else
                g_hiddenOver = true; // past them: never again this run
        }
        // The Namco logo itself hidden too (the intro film opens with it), black with the spinner while its loads go on,
        // then black until the film (sc3_frame.cpp passes the logos).
        if (g_enabled && scene == kNamcoLogo)
            hidden = true;
        // The wait for the intro film: through the logos and screens passed (0x1D, 0x1E, 0x32, 0x31) to the film's scene
        // (0xC), 10 s at most.
        if (g_waitFilm)
        {
            const bool between = scene == 0x1Du || scene == 0x1Eu || scene == 0x32u || scene == 0x31u || scene == 0xCu;
            if (!between || ++g_waitFrames > 600u)
                g_waitFilm = false;
            else
                hidden = true;
        }
        if (g_namcoLoop && scene == kNamcoLoop)
            hidden = true;
        // The spinner over the Namco logo while its loads go on.
        bool spinner = false;
        if (g_enabled && !g_spinnerOver && scene == kNamcoLogo)
        {
            // Until its loads are done (its step at 8: the logo can be passed), else until the disc rests.
            const bool loading = namcoStep != ~0u ? namcoStep < 8u : g_frames - g_lastRead < kDiscIdle;
            spinner = loading && g_sceneFrames < kLoadsMax;
            if (!spinner)
                g_spinnerOver = true;
        }
        else if (scene != kNamcoLogo && g_spinner)
            g_spinnerOver = true;
        g_spinner = spinner;
        g_hidden.store(hidden, std::memory_order_relaxed);
    }

    void draw(bozo::render::Renderer &renderer)
    {
        if (active())
        {
            // Black over everything the game drew.
            std::vector<bozo::render::Vertex> v;
            bozo::render::Material black = flat();
            black.blend = bozo::render::Material::Blend::Opaque;
            quad(v, kLeft - 64.0f, kTop - 64.0f, kLeft + kWidth + 64.0f, kTop + kHeight + 64.0f, 0x80000000u);
            renderer.draw(black, draw::kIdentity, v.data(), static_cast<uint32_t>(v.size()));
            // The spinner: over the screens before the logo; over the logo while its loads go on.
            if ((g_scene != kNamcoLogo || g_spinner) && !g_namcoLoop)
                drawSpinner(renderer);
        }
        else if (g_spinner)
            drawSpinner(renderer);
        // Quick saves: the memory card busy, its message hidden: our box with "Please wait" and the spinner.
        else if (draw::cardHiding())
            drawCardWait(renderer);
    }
}

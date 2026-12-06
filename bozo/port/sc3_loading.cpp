// The start-up loading screen: with this game's save on the card, the start-up screens (the memory card's check, scenes
// 0x22 and 0x23, and the data the Namco logo's scene 0x2 loads) are drawn as one screen of the port's: black, the title
// screen's logo as the game drew it there last time (title_logo.bin in the card folder, made at the title screen), and a
// spinner at the bottom right with "Loading" in the game's language. Their sound is muted. The game runs as it would
// under it: it reads the save (and its 16:9 setting) and loads its data. With no save on the card, the game's own screens
// (it asks to make one). A screen that waits for the player (a damaged save) is shown after 20 seconds.
#include "sc3_draw.h"
#include "sc3_port.h"

#include "bozo/render/renderer.h"
#include "bozo/render/texture.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <vector>

namespace sc3::loading
{
    namespace
    {
        constexpr uint32_t kCardCheck = 0x23u, kPalQuestion = 0x22u, kNamcoLogo = 0x2u, kTitle = 0x6u;
        constexpr float kLeft = 2048.0f - 320.0f, kTop = 2048.0f - 224.0f, kWidth = 640.0f, kHeight = 448.0f;
        constexpr uint64_t kGiveUp = 20u * 60u;      // frames of the card's check hidden before the game's own screens show
        constexpr uint64_t kLoadsMax = 15u * 60u;    // frames of the Namco logo's loads at most under the screen
        constexpr uint64_t kDiscIdle = 20u;          // frames with no disc read: the Namco logo's loads are done
        constexpr uint64_t kTitleCapture = 90u;      // frames into the title screen: its logo taken then
        constexpr uint32_t kFileMagic = 0x4F4C3353u; // "S3LO"

        std::filesystem::path g_folder;
        bool g_save = false, g_over = false, g_gaveUp = false;
        std::atomic<bool> g_active{false};
        uint32_t g_scene = ~0u;
        uint64_t g_sceneFrames = 0, g_frames = 0, g_lastRead = 0;
        bool g_seenNamco = false;

        // A piece of the logo: its draw as the renderer took it at the title screen.
        struct Piece
        {
            bozo::render::Material::Blend blend = bozo::render::Material::Blend::Alpha;
            bool alphaTest = false, clampU = false, clampV = false;
            uint8_t alphaRef = 0;
            std::vector<bozo::render::Vertex> vertices;
            std::shared_ptr<bozo::render::Texture> texture;
        };
        std::vector<Piece> g_logo, g_taking;
        bool g_logoWide = false, g_logoRead = false, g_logoMade = false, g_taking16 = false;
        bool g_capturing = false;

        // The words: an image the window makes (setText), in the screen's height a twentieth.
        std::shared_ptr<bozo::render::Texture> g_text;

        template <typename T>
        void put(std::ofstream &out, const T &v) { out.write(reinterpret_cast<const char *>(&v), sizeof(T)); }
        template <typename T>
        bool get(std::ifstream &in, T &v) { return static_cast<bool>(in.read(reinterpret_cast<char *>(&v), sizeof(T))); }

        std::filesystem::path logoFile() { return g_folder / "title_logo.bin"; }

        void readLogo()
        {
            g_logoRead = true;
            std::ifstream in(logoFile(), std::ios::binary);
            uint32_t magic = 0, count = 0;
            uint8_t wide = 0;
            if (!in || !get(in, magic) || magic != kFileMagic || !get(in, wide) || !get(in, count) || count > 256u)
                return;
            std::vector<Piece> pieces(count);
            for (Piece &p : pieces)
            {
                uint8_t blend = 0, flags = 0;
                uint32_t vertices = 0, width = 0, height = 0;
                uint64_t key = 0;
                if (!get(in, blend) || !get(in, flags) || !get(in, p.alphaRef) || !get(in, vertices) || vertices > 4096u)
                    return;
                p.blend = static_cast<bozo::render::Material::Blend>(blend);
                p.alphaTest = (flags & 1u) != 0u, p.clampU = (flags & 2u) != 0u, p.clampV = (flags & 4u) != 0u;
                p.vertices.resize(vertices);
                if (!in.read(reinterpret_cast<char *>(p.vertices.data()), static_cast<std::streamsize>(vertices * sizeof(bozo::render::Vertex))))
                    return;
                if (!get(in, width) || !get(in, height) || !get(in, key) || width == 0u || height == 0u || width > 8192u || height > 8192u)
                    return;
                p.texture = std::make_shared<bozo::render::Texture>();
                p.texture->width = width, p.texture->height = height, p.texture->key = key, p.texture->asset = true;
                p.texture->version = 1;
                p.texture->rgba.resize(static_cast<size_t>(width) * height);
                if (!in.read(reinterpret_cast<char *>(p.texture->rgba.data()), static_cast<std::streamsize>(p.texture->rgba.size() * 4u)))
                    return;
            }
            g_logo = std::move(pieces);
            g_logoWide = wide != 0u;
        }

        void writeLogo(const std::vector<Piece> &pieces, bool wide)
        {
            std::ofstream out(logoFile(), std::ios::binary | std::ios::trunc);
            if (!out)
                return;
            put(out, kFileMagic);
            put(out, static_cast<uint8_t>(wide ? 1u : 0u));
            put(out, static_cast<uint32_t>(pieces.size()));
            for (const Piece &p : pieces)
            {
                put(out, static_cast<uint8_t>(p.blend));
                put(out, static_cast<uint8_t>((p.alphaTest ? 1u : 0u) | (p.clampU ? 2u : 0u) | (p.clampV ? 4u : 0u)));
                put(out, p.alphaRef);
                put(out, static_cast<uint32_t>(p.vertices.size()));
                out.write(reinterpret_cast<const char *>(p.vertices.data()), static_cast<std::streamsize>(p.vertices.size() * sizeof(bozo::render::Vertex)));
                put(out, p.texture->width);
                put(out, p.texture->height);
                put(out, p.texture->key);
                out.write(reinterpret_cast<const char *>(p.texture->rgba.data()), static_cast<std::streamsize>(p.texture->rgba.size() * 4u));
            }
            std::fprintf(stderr, "[sc3:loading] the title screen's logo kept for the loading screen: %zu pieces\n", pieces.size());
        }

        bozo::render::Material flat()
        {
            bozo::render::Material m;
            m.textured = false;
            m.blend = bozo::render::Material::Blend::Alpha;
            m.depthTest = false;
            m.depthWrite = false;
            return m;
        }

        void quad(std::vector<bozo::render::Vertex> &v, float x0, float y0, float x1, float y1, uint32_t rgba, float u0 = 0, float v0 = 0,
                  float u1 = 1, float v1 = 1)
        {
            const float xs[4] = {x0, x1, x0, x1}, ys[4] = {y0, y0, y1, y1}, us[4] = {u0, u1, u0, u1}, vs[4] = {v0, v0, v1, v1};
            for (int i : {0, 1, 2, 1, 3, 2})
            {
                bozo::render::Vertex p;
                p.x = xs[i], p.y = ys[i], p.u = us[i], p.v = vs[i], p.rgba = rgba;
                v.push_back(p);
            }
        }
    }

    void setCard(const std::string &folder, bool saveOnCard)
    {
        g_folder = folder;
        g_save = saveOnCard && !folder.empty();
    }

    void setText(std::vector<uint32_t> rgba, uint32_t width, uint32_t height)
    {
        if (width == 0u || height == 0u || rgba.size() != static_cast<size_t>(width) * height)
            return;
        auto text = std::make_shared<bozo::render::Texture>();
        text->width = width, text->height = height, text->rgba = std::move(rgba), text->key = 0x4C4F414449474E47ull, text->version = 1;
        g_text = std::move(text);
    }

    bool active() { return g_active.load(std::memory_order_relaxed); }

    void noteDiscRead() { g_lastRead = g_frames; }

    void frame(uint32_t scene)
    {
        ++g_frames;
        if (scene != g_scene)
        {
            g_scene = scene, g_sceneFrames = 0;
            if (scene == kNamcoLogo)
                g_seenNamco = true, g_lastRead = g_frames;
        }
        else
            ++g_sceneFrames;
        // The title screen: its logo taken once (its 2D in the screen's upper part, a few seconds in), for the next start.
        if (!g_logoMade && !g_folder.empty() && scene == kTitle && g_sceneFrames == kTitleCapture)
            g_capturing = true, g_taking.clear(), g_taking16 = twoD::screenWide();
        else if (g_capturing)
        {
            g_capturing = false;
            g_logoMade = true;
            if (!g_taking.empty())
                writeLogo(g_taking, g_taking16);
            g_taking.clear();
        }
        bool on = false;
        if (g_save && !g_over && !g_gaveUp)
        {
            if (scene <= 0x1u || scene == kPalQuestion || scene == kCardCheck)
            {
                on = true;
                if (scene == kCardCheck && g_sceneFrames >= kGiveUp)
                {
                    g_gaveUp = true, on = false;
                    std::fprintf(stderr, "[sc3:loading] the card's check still on after %llu s: its own screens shown\n",
                                 static_cast<unsigned long long>(kGiveUp / 60u));
                }
            }
            else if (scene == kNamcoLogo && g_frames - g_lastRead < kDiscIdle && g_sceneFrames < kLoadsMax)
                on = true;
            else
                g_over = true; // past the start-up: never again this run
        }
        g_active.store(on, std::memory_order_relaxed);
    }

    void noteDraw(const bozo::render::Material &material, const std::vector<bozo::render::Vertex> &vertices,
                  const std::shared_ptr<const bozo::render::Texture> &texture)
    {
        if (!g_capturing || !texture || !material.textured || texture->rgba.empty() || vertices.empty() || g_taking.size() >= 64u)
            return;
        float x0 = vertices[0].x, x1 = x0, y0 = vertices[0].y, y1 = y0;
        for (const bozo::render::Vertex &v : vertices)
        {
            if (v.q < 0.999f || v.q > 1.001f)
                return; // placed in the 3D scene
            x0 = std::min(x0, v.x), x1 = std::max(x1, v.x), y0 = std::min(y0, v.y), y1 = std::max(y1, v.y);
        }
        // The logo: in the screen's upper two thirds, not a full-screen picture, not a speck.
        if (y1 - kTop > 300.0f || x1 - x0 < 24.0f || y1 - y0 < 16.0f || (x1 - x0 >= 600.0f && y1 - y0 >= 400.0f))
            return;
        Piece p;
        p.blend = material.blend, p.alphaTest = material.alphaTest, p.alphaRef = material.alphaRef;
        p.clampU = material.clampU, p.clampV = material.clampV;
        p.vertices = vertices;
        p.texture = std::make_shared<bozo::render::Texture>();
        p.texture->width = texture->width, p.texture->height = texture->height, p.texture->rgba = texture->rgba;
        p.texture->key = texture->key, p.texture->asset = true, p.texture->version = 1;
        g_taking.push_back(std::move(p));
    }

    void draw(bozo::render::Renderer &renderer)
    {
        if (!active())
            return;
        if (!g_logoRead)
            readLogo();
        const bool wide = twoD::screenWide();
        // A GS pixel's width against its height on the window: 640 x 448 shown 16:9 or 4:3.
        const float across = 640.0f / (448.0f * (wide ? 16.0f / 9.0f : 4.0f / 3.0f));
        std::vector<bozo::render::Vertex> v;
        // Black over everything the game drew.
        bozo::render::Material black = flat();
        black.blend = bozo::render::Material::Blend::Opaque;
        quad(v, kLeft - 64.0f, kTop - 64.0f, kLeft + kWidth + 64.0f, kTop + kHeight + 64.0f, 0x80000000u);
        renderer.draw(black, draw::kIdentity, v.data(), static_cast<uint32_t>(v.size()));
        // The logo, as the title screen had it (in the shape it was taken in).
        if (g_logoWide == wide)
            for (const Piece &p : g_logo)
            {
                bozo::render::Material m;
                m.textured = true, m.blend = p.blend, m.alphaTest = p.alphaTest, m.alphaRef = p.alphaRef;
                m.clampU = p.clampU, m.clampV = p.clampV, m.depthTest = false, m.depthWrite = false;
                renderer.draw(m, draw::kIdentity, p.vertices.data(), static_cast<uint32_t>(p.vertices.size()), p.texture);
            }
        // The spinner at the bottom right: twelve dots round a circle, the lit one going round, the ones behind it fading.
        const float cx = kLeft + kWidth - 34.0f, cy = kTop + kHeight - 30.0f, radius = 10.0f, dot = 2.4f;
        const int lit = static_cast<int>((g_frames / 5u) % 12u);
        v.clear();
        for (int i = 0; i < 12; ++i)
        {
            const float a = static_cast<float>(i) * 3.14159265f / 6.0f;
            const float x = cx + std::sin(a) * radius * across, y = cy - std::cos(a) * radius;
            const int behind = (lit - i + 12) % 12;
            const uint32_t alpha = static_cast<uint32_t>(std::max(16, 128 - behind * 11));
            quad(v, x - dot * across, y - dot, x + dot * across, y + dot, (alpha << 24) | 0x00808080u);
        }
        renderer.draw(flat(), draw::kIdentity, v.data(), static_cast<uint32_t>(v.size()));
        // The words, left of it.
        if (g_text)
        {
            const float h = 16.0f, w = h * static_cast<float>(g_text->width) / static_cast<float>(g_text->height) * across;
            const float right = cx - radius * across - 14.0f * across;
            v.clear();
            quad(v, right - w, cy - h * 0.5f, right, cy + h * 0.5f, 0x80808080u);
            bozo::render::Material m = flat();
            m.textured = true;
            m.clampU = m.clampV = true;
            renderer.draw(m, draw::kIdentity, v.data(), static_cast<uint32_t>(v.size()), g_text);
        }
    }
}

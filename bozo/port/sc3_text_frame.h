#pragma once

#include "sc3_draw_data.h"
#include "sc3_text_state.h"

#include <cstring>
#include <string>

namespace sc3::memory
{
    class TextFrame : private DrawData<uint8_t>
    {
        template <class T>
        T &word(uint32_t address)
        {
            return *reinterpret_cast<T *>(at(ram, fieldOffset<sizeof(T)>(address), sizeof(T)));
        }

    public:
        TextFrame(uint8_t *ram, uint32_t callerSp) : DrawData(ram, callerSp - 0x4d0) {}

        uint32_t stack() const { return base; }
        uint32_t argumentSlot() const { return base + 4; }
        uint32_t buffer() const { return base + 0x10; }
        uint32_t layout() const { return base + 0x410; }
        uint32_t outputSlot() const { return layout() + 0x60; }

        uint32_t &input() { return word<uint32_t>(stack()); }
        uint32_t &argument() { return word<uint32_t>(argumentSlot()); }
        float &left() { return word<float>(layout()); }
        float &top() { return word<float>(layout() + 4); }
        float &right() { return word<float>(layout() + 8); }
        float &bottom() { return word<float>(layout() + 0xc); }
        float &spacing() { return word<float>(layout() + 0x10); }
        uint32_t &descriptor() { return word<uint32_t>(layout() + 0x14); }
        uint32_t &glyphSt() { return word<uint32_t>(layout() + 0x18); }
        uint32_t &kerning() { return word<uint32_t>(layout() + 0x1c); }
        float &originX() { return word<float>(layout() + 0x30); }
        uint32_t &glyphCount() { return word<uint32_t>(layout() + 0x3c); }
        uint32_t &depth() { return word<uint32_t>(layout() + 0x40); }
        uint16_t &tagGlyphs() { return word<uint16_t>(layout() + 0x44); }
        uint16_t &packetWords() { return word<uint16_t>(layout() + 0x46); }
        int16_t &offset() { return word<int16_t>(layout() + 0x4c); }
        uint32_t &trailingSpace() { return word<uint32_t>(layout() + 0x54); }
        float &widest() { return word<float>(layout() + 0x58); }
        float &aspect() { return word<float>(layout() + 0x5c); }
        uint32_t &output() { return word<uint32_t>(outputSlot()); }

        bool accented() { return word<uint8_t>(descriptor() + 0x19) != 0; }
        uint8_t advance(uint8_t code) { return word<uint8_t>(kerning() + code * 2u + 1u); }
        uint8_t bearing(uint8_t code) { return word<uint8_t>(kerning() + code * 2u); }

        std::array<uint64_t, 2> coordinates(uint8_t code)
        {
            const uint32_t first = glyphSt() + code * 16u;
            return {word<uint64_t>(first), word<uint64_t>(first + 8)};
        }

        void clearBuffer()
        {
            output() = buffer();
            word<uint64_t>(buffer()) = 0;
        }

        uint8_t nextCode()
        {
            const uint32_t address = input();
            const auto code = load<uint8_t>(ram, fieldOffset<1>(address));
            input() = address + 1;
            return code;
        }

        uint8_t glyph(uint32_t index) const { return field<uint8_t>(0x10 + index); }
        bool hasText() const { return glyph(0) != 0; }

        std::string text() const
        {
            std::string result;
            for (uint32_t i = 0; i < layout() - buffer(); ++i)
            {
                const auto code = glyph(i);
                if (!code)
                    break;
                result.push_back(static_cast<char>(code));
            }
            return result;
        }

        void validateOutput()
        {
            if (output() - buffer() >= layout() - buffer())
                clearBuffer();
        }

        void terminate()
        {
            validateOutput();
            word<uint8_t>(output()) = 0;
        }

        void append(uint8_t code, auto consume)
        {
            validateOutput();
            if (output() == layout() - 1)
            {
                terminate();
                consume();
                clearBuffer();
            }
            const uint32_t at = output();
            word<uint8_t>(at) = code;
            output() = at + 1;
        }

        void resetLayout(const TextState &state)
        {
            const auto cursor = state.cursorWords();
            std::memcpy(&word<uint64_t>(layout() + 0x38), &cursor[1], 8);
            std::memcpy(&word<uint64_t>(layout() + 0x30), &cursor[0], 8);
            word<uint32_t>(layout() + 0x28) = 0;
            word<uint32_t>(layout() + 0x2c) = 0;
            tagGlyphs() = 0;
            packetWords() = 0;
            glyphCount() = 0;
            spacing() = 0;
            word<uint32_t>(layout() + 0x50) = 0;
            trailingSpace() = 0;
        }
    };
}

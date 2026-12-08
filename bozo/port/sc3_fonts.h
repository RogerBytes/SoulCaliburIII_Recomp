// Modern fonts (test): the mode menu's labels written with a TrueType font (sc3_fonts.cpp).
#pragma once

#include "bozo/render/texture.h"

#include <cstdint>
#include <memory>
#include <string>

namespace sc3::fonts
{
    // A word's picture: `scale` of its texels a font page texel; its baseline's row; its ink's first and last columns.
    struct Word
    {
        std::shared_ptr<const bozo::render::Texture> texture;
        float scale = 1.0f, baseline = 0.0f, inkLeft = 0.0f, inkRight = 0.0f;
    };

    // The Game tab's "Modern fonts (test)" (SC3_TTF_FONTS, sc3.ini's ttf_fonts), off by default.
    bool on();
    void setOn(bool enabled);
    // The character in the font page's menu cell at texel (u, v) (its top-left corner), 0 if none or not a letter.
    char32_t menuLetter(float u, float v);
    // The ink (the letter and its outline) of the menu cell at texel (u, v): its first and last columns in the cell.
    bool menuInk(float u, float v, float &left, float &right);
    // The gap between two letters' inks (font page texels) from which the game's word has a space between them.
    float spaceGap();
    // Its capitals' height and their foot's row in the game's cell, in font page texels.
    float capHeight();
    float cellBaseline();
    // The line's picture (made once, kept): its white letters with their outline, or their shadow (black); underlined
    // with the font's own underline or not.
    const Word *menuWord(const std::u32string &text, bool shadow, bool underline);
}

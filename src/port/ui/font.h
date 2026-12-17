#pragma once
// Letters from the fonts built into the program, drawn with stb_truetype, for the launcher or the game's text.
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

struct stbtt_fontinfo;

namespace ui {

// The launcher menu's, the waiting screens' and the debug window's font
inline constexpr std::string_view kMenuFont = "Inter-SemiBold.ttf";

struct Glyph {
    // Where the letter is in the atlas, in pixels
    float atlas_x0 = 0, atlas_y0 = 0, atlas_x1 = 0, atlas_y1 = 0;
    // Where to put that rectangle relative to the pen position on the baseline, and how far the pen moves on
    float left = 0, top = 0, right = 0, bottom = 0;
    float advance = 0;
};

class Font {
public:
    // `name` is the font file's name. pixel_height runs from below the baseline to the top of the tallest letter.
    bool load(std::string_view name, float pixel_height, std::string& error);

    int atlas_width() const { return atlas_width_; }
    int atlas_height() const { return atlas_height_; }
    // One byte per pixel, for how much of the pixel the letter covers (0 to 255)
    const std::vector<uint8_t>& atlas() const { return atlas_; }

    const Glyph* glyph(char c) const;
    // The width of a line of text in pixels
    float measure(std::string_view text) const;
    float ascent() const { return ascent_; }    // from the baseline up to the top of the tallest letters
    float line_height() const { return line_height_; }

private:
    static constexpr char kFirst = ' ';
    static constexpr char kLast = '~';

    std::vector<uint8_t> atlas_;
    int atlas_width_ = 0, atlas_height_ = 0;
    std::vector<Glyph> glyphs_;
    float ascent_ = 0, line_height_ = 0;
};

// Makes a font's letters at any size as they are first needed
class LetterFont {
public:
    LetterFont();
    ~LetterFont();
    bool load(std::string_view name, std::string& error);

    // A letter in pixels, with each pixel's distance from its outline (128 on it, 255 and 1 at `range` pixels in
    // and out), the pen's start and advance.
    struct Letter {
        std::vector<uint8_t> distances;
        int width = 0, height = 0;
        float left = 0, top = 0, advance = 0;
    };
    // At `size` pixels, `stretch` times as wide as drawn, distances measured unstretched; false if no such letter
    bool make(uint32_t character, float size, float stretch, float range, Letter& letter) const;
    // How far the pen moves for these characters at this size, without making them
    float advance(std::u16string_view characters, float size) const;
    float cap_height(float size) const;
    // How far a letter reaches above and below the baseline at this size; false when the font has no such letter
    bool reach(uint32_t character, float size, float& above, float& below) const;
    // How far a letter reaches to the left and right of the pen at this size
    bool reach_across(uint32_t character, float size, float& left, float& right) const;

private:
    std::span<const uint8_t> bytes_;
    std::unique_ptr<stbtt_fontinfo> info_;
};

}  // namespace ui

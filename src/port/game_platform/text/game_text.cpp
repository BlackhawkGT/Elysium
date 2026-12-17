#include "game_platform/text/game_text.h"

#include "game_platform/game_prefix.h"
#include "game_platform/drawing/game_display.h"
#include "renderer/game_renderer.h"
#include "ui/font.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <string>
extern "C" {
#include "libgpu.h"
#include "packet_tags.h"
}

namespace {

// Shared with the renderer, which makes the letters as it first draws them
std::shared_ptr<ui::LetterFont> g_fonts[2];
// The images' fonts. A line draws an image as a character of the Unicode private use area, 0x200 for each font in
// IconFont's order from 0xE000.
constexpr int kIconFonts = 4;
constexpr char16_t kIconsStart = 0xE000, kIconsPerFont = 0x200;
std::array<std::shared_ptr<ui::LetterFont>, kIconFonts> g_icon_fonts;

const ui::LetterFont* font_of(game_text::Weight weight)
{
    return g_fonts[weight == game_text::kBold ? 1 : 0].get();
}

// The font that draws a character of a line, and the character in that font
const ui::LetterFont* font_for(uint32_t& character, game_text::Weight weight)
{
    if (character >= kIconsStart && character < kIconsStart + kIconFonts * kIconsPerFont) {
        const uint32_t font = (character - kIconsStart) / kIconsPerFont;
        character = kIconsStart + (character - kIconsStart) % kIconsPerFont;
        return g_icon_fonts[font].get();
    }
    return font_of(weight);
}

}  // namespace

namespace game_text {

bool connect(GameRenderer& renderer)
{
    const char* const files[2] = {"BIZUDPGothic-Regular.ttf", "BIZUDPGothic-Bold.ttf"};
    for (int weight = 0; weight < 2; ++weight) {
        auto font = std::make_shared<ui::LetterFont>();
        std::string error;
        if (!font->load(files[weight], error)) {
            SDL_Log("%s", error.c_str());
            return false;
        }
        g_fonts[weight] = std::move(font);
    }
    // Without the images' fonts, the controls are named in words
    const char* const icon_files[kIconFonts] = {"kenney_input_xbox_series.ttf", "kenney_input_playstation_series.ttf",
                                                "kenney_input_nintendo_switch.ttf",
                                                "kenney_input_keyboard_and_mouse.ttf"};
    for (int font = 0; font < kIconFonts; ++font) {
        auto icons = std::make_shared<ui::LetterFont>();
        std::string error;
        if (icons->load(icon_files[font], error)) {
            g_icon_fonts[size_t(font)] = std::move(icons);
        } else {
            SDL_Log("%s", error.c_str());
        }
    }
    renderer.set_letter_source([regular = g_fonts[0], bold = g_fonts[1], icons = g_icon_fonts](
                              uint32_t character, int weight, float size, float stretch, float range,
                              GameRenderer::Letter& letter) {
        const ui::LetterFont* font = weight == kBold ? bold.get() : regular.get();
        if (character >= kIconsStart && character < kIconsStart + kIconFonts * kIconsPerFont) {
            font = icons[(character - kIconsStart) / kIconsPerFont].get();
            character = kIconsStart + (character - kIconsStart) % kIconsPerFont;
        }
        ui::LetterFont::Letter made;
        if (!font || !font->make(character, size, stretch, range, made)) {
            return false;
        }
        letter = {std::move(made.distances), made.width, made.height, made.left, made.top, made.advance};
        return true;
    });
    return true;
}

float width(std::u16string_view text, const Style& style)
{
    float total = 0;
    for (const char16_t each : text) {
        uint32_t character = each;
        if (const ui::LetterFont* font = font_for(character, style.weight)) {
            const char16_t own = char16_t(character);
            total += font->advance(std::u16string_view(&own, 1), style.size);
        }
    }
    return total * style.squeeze;
}

void reach(std::u16string_view text, const Style& style, float& above, float& below)
{
    above = below = 0;
    for (const char16_t each : text) {
        uint32_t character = each;
        float up = 0, down = 0;
        const ui::LetterFont* font = font_for(character, style.weight);
        if (font && font->reach(character, style.size, up, down)) {
            above = std::max(above, up);
            below = std::max(below, down);
        }
    }
}

bool reach_across(char16_t each, const Style& style, float& left, float& right)
{
    uint32_t character = each;
    const ui::LetterFont* font = font_for(character, style.weight);
    return font && font->reach_across(character, style.size, left, right);
}

bool reach_up_and_down(char16_t each, const Style& style, float& above, float& below)
{
    uint32_t character = each;
    const ui::LetterFont* font = font_for(character, style.weight);
    return font && font->reach(character, style.size, above, below);
}

char16_t icon(IconFont font, char16_t glyph)
{
    return char16_t(kIconsStart + int(font) * kIconsPerFont + (glyph - kIconsStart));
}

bool ready()
{
    return g_fonts[0] != nullptr;
}

bool has_icons()
{
    return std::all_of(g_icon_fonts.begin(), g_icon_fonts.end(), [](const auto& font) { return font != nullptr; });
}

float cap_height(const Style& style)
{
    const ui::LetterFont* font = font_of(style.weight);
    return font ? font->cap_height(style.size) : style.size * 0.7f;
}

void add_line(uint32_t* table_place, float x, float y, std::u16string_view text, const Style& style)
{
    if (text.empty() || !g_fonts[0]) {
        return;
    }
    using namespace game_display;
    // A packet holds at most 255 words after its tag, and the mark and its settings come before the characters
    const uint32_t before_characters = kTextCharacters - 1;
    const size_t characters = std::min<size_t>(text.size(), 2 * (255 - before_characters));
    const uint32_t words = before_characters + uint32_t(characters + 1) / 2;
    uint32_t*& free = g_nextPacket;
    uint32_t* const packet = free;
    free += 1 + words;
    setlen(packet, words);
    packet[1] = kTextLine | (words - 1);
    auto in_steps = [](float value) { return uint32_t(uint16_t(int16_t(std::lround(value * kTextPixelSteps)))); };
    packet[kTextPlace] = in_steps(x) | in_steps(y) << 16;
    packet[kTextStyle] = text_style(style.size, style.weight == kBold, style.squeeze);
    packet[kTextColor] = with_top_byte(style.color, style.thicker);
    packet[kTextBorder] = with_top_byte(style.border_color, style.border);
    for (size_t i = 0; i < characters; i += 2) {
        packet[kTextCharacters + i / 2] = uint32_t(text[i]) | (i + 1 < characters ? uint32_t(text[i + 1]) << 16 : 0);
    }
    addPrim(table_place, packet);
}

}  // namespace game_text

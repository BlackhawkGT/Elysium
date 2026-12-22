// Typesets the game's text in the font, narrowing a piece's letters only where it would run past the game's line end.
// Digits, padding, spaces, dashes and button symbols keep the game's places so columns line up.
#include "game_platform/text/message_text.h"

#include "game_platform/screens/control_images.h"
#include "game_platform/text/disc_text.h"
#include "game_platform/drawing/game_display.h"
#include "game_platform/game_prefix.h"
#include "game_platform/text/game_text.h"
#include "game_platform/text/japanese_letters.h"
#include "game_platform/screens/menu_look.h"
#include "input/controller.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <string>
#include <unordered_map>
extern "C" {
#include "colors.h"
#include "libgpu.h"
#include "message_script_encoding.h"
#include "packet_tags.h"
#include "message_data.h"
}

extern "C" {
#include "message_button_names.h"
#include "message_font_data.h"
}

namespace {

constexpr uint32_t kMaxLetters = 60;
// The glyphs' capitals fill rows 2 to 11 and have no descenders, so the font at this size has capitals of 10 pixels
constexpr float kSize = 13.07f, kBaseline = 12;
// The letters' width against the font's own
constexpr float kSqueeze = 0.85f;
// The images for the PS1's buttons are drawn at this size, then scaled to the room the game's symbols take
constexpr float kButtonSize = 18;
// The font's image has 4 bits a texel and 12 x 12 glyphs, 20 to a row, the letters' glyphs in the low 2 bits
constexpr int kFontX = 960, kFontY = 256;
// The font's texture page, which the glyphs leave the drawing mode at
constexpr uint32_t kFontPage = game_display::kDrawingMode | ps1_gpu::texture_page(kFontX, kFontY);

// What each code of the US font is, a letter (space included), the zenny mark, the number padding space, a PS1 button
// (kButton + its input::Action), or 0 for the font's own glyph
constexpr char16_t kGap = 1, kZenny = 2, kButton = 0xF000;
constexpr char16_t button(input::Action action)
{
    return char16_t(kButton + char16_t(action));
}
// Fullwidth letters such as ～ (U+FF5E) lie above the buttons
// Whether text is a button's name the game put into a message, taken by InsertButtonName from g_buttonNameTexts
bool is_button_name(const uint8_t* text)
{
    static const DiscText* const names = std::find_if(
        g_discTexts, g_discTexts + g_discTextCount, [](const DiscText& table) { return table.table == g_buttonNameTexts; });
    const auto* first = static_cast<const uint8_t*>(names->table);
    return text >= first && text < first + names->room;
}

// Off draws the game's own glyphs, as when the font can't be read
bool g_sharp_letters = true;

bool sharp_letters()
{
    return g_sharp_letters && game_text::ready();
}

bool is_button(char16_t meaning)
{
    return meaning >= kButton && meaning < kButton + input::kActionCount;
}
constexpr char16_t kUsLetters[107] = {
    u'0', u'1', u'2', u'3', u'4', u'5', u'6', u'7', u'8', u'9',
    u'、', u'。', u'\'', u'!', u'?', u'「', u'・', u'(', u')', u':',
    u'A', u'B', u'C', u'D', u'E', u'F', u'G', u'H', u'I', u'J', u'K', u'L', u'M',
    u'N', u'O', u'P', u'Q', u'R', u'S', u'T', u'U', u'V', u'W', u'X', u'Y', u'Z',
    u'a', u'b', u'c', u'd', u'e', u'f', u'g', u'h', u'i', u'j', u'k', u'l', u'm',
    u'n', u'o', u'p', u'q', u'r', u's', u't', u'u', u'v', u'w', u'x', u'y', u'z',
    u'&', kZenny, u'¥', u'/', u' ', u'」', u'～', u'—',
    kGap, button(input::Action::Circle), button(input::Action::Triangle), button(input::Action::Cross),
    button(input::Action::Square), button(input::Action::L1), button(input::Action::L2), button(input::Action::R1),
    button(input::Action::R2),
    u',', u'"', u'.', u'…', 0, u'+', u'%',
    0, u'-', u'=', u';', u'α', u'Ω', u'↑', u'↓', u'←', u'→', u'#',
};

// The Japanese font's buttons are U+E001 to U+E008 in this order
constexpr input::Action kJapaneseButtons[8] = {input::Action::Circle, input::Action::Triangle, input::Action::Cross,
                                               input::Action::Square, input::Action::L1,       input::Action::L2,
                                               input::Action::R1,     input::Action::R2};

char16_t meaning(uint32_t code)
{
    if (g_englishVersion) {
        return code < std::size(kUsLetters) ? kUsLetters[code] : 0;
    }
    const char16_t m = japanese_letters::of(code);
    if (m >= 0xE001 && m <= 0xE008) {
        return button(kJapaneseButtons[m - 0xE001]);
    }
    return m == u'Ƶ' ? kZenny : m == u' ' ? kGap : m;
}

// Kana and kanji stand on one baseline; the rest is drawn as the US font is
bool japanese_letter(char16_t m)
{
    return (m >= 0x3041 && m <= 0x30FA) || m == 0x30FC || m == 0x3005 || (m >= 0x4E00 && m <= 0x9FFF);
}

bool is_letter(char16_t meaning)
{
    return meaning == kZenny || (meaning > kZenny && !is_button(meaning));
}

char16_t letter_of(char16_t meaning)
{
    return meaning == kZenny ? u'Z' : meaning;
}

int game_width(uint32_t code)
{
    return g_englishVersion && code < std::size(kUsLetters) ? g_optionFontGlyphWidths[code] : 12;
}

bool is_digit(uint32_t code)
{
    return code < 10;
}

bool alphabetic(char16_t meaning)
{
    return (meaning >= u'A' && meaning <= u'Z') || (meaning >= u'a' && meaning <= u'z');
}

bool is_dash(char16_t meaning)
{
    return meaning == u'-' || meaning == u'—';
}

// A digit, or the dash an empty number or time shows in its place
bool is_figure(uint32_t code)
{
    return is_digit(code) || meaning(code) == u'—';
}

// Whether a letter is typeset in the font. Digits, long dashes, marks between figures, spaces, hyphens, the padding,
// symbols and glyphs keep the game's room.
bool typeset(const uint32_t* codes, uint32_t count, uint32_t i, bool after_figure)
{
    // Every Japanese glyph keeps its 12 columns
    if (!g_englishVersion) {
        return false;
    }
    const uint32_t code = codes[i] & 0xFFFF;
    const char16_t m = meaning(code);
    if (!is_letter(m) || is_figure(code)) {
        return false;
    }
    if (m == u' ' || m == u'-') {
        return !(i > 0 && meaning(codes[i - 1] & 0xFFFF) == m) && !(i + 1 < count && meaning(codes[i + 1] & 0xFFFF) == m);
    }
    const bool figure_before = i > 0 ? is_figure(codes[i - 1] & 0xFFFF) : after_figure;
    if (m == u':') {
        return !figure_before;
    }
    const bool mark = m == u'.' || m == u',' || m == u'\'' || m == u'"' || m == u'/';
    return !(mark && figure_before && i + 1 < count && is_figure(codes[i + 1] & 0xFFFF));
}

// A piece's packet holds the header, the game's place for its first glyph, where it is typeset and how narrow,
// flags, then glyphs
constexpr uint32_t kAfterFigure = 1;  // a figure ends the piece before it on the line
constexpr uint32_t kButtonName = 2;   // a button's name the game put into the text, a prompt for playing
constexpr uint32_t kReading = 4;      // a reading above a kanji, one small glyph
constexpr uint32_t kFirstGlyph = 5;

// Where a glyph's strokes reach across its 12 columns and down its 12 rows, as the font's image has them
struct Ink {
    float left = 0, right = 0, top = 0, bottom = 0;
};
// The strokes in any of the glyph's shades, or only its main color, since the fainter shades soften the strokes' ends
// and barely show on the game's dark windows
Ink measure_ink(int u, int v, int width, int height, int bits, bool main_color)
{
    int left = width, right = 0, top = height, bottom = 0;
    for (int column = 0; column < width; ++column) {
        for (int row = 0; row < height; ++row) {
            const uint16_t texels = game_display::uploaded_pixel(kFontX + (u + column) / 4, kFontY + ((v + row) & 255));
            const uint32_t shade = (texels >> (4 * ((u + column) % 4) + bits)) & 3;
            if (main_color ? shade == 1 : shade != 0) {
                left = std::min(left, column);
                right = std::max(right, column + 1);
                top = std::min(top, row);
                bottom = std::max(bottom, row + 1);
            }
        }
    }
    return left < right ? Ink{float(left), float(right), float(top), float(bottom)} : Ink{};
}

// The versions' fonts differ, so what was measured goes when the language changes
std::unordered_map<uint32_t, Ink>& measured_inks()
{
    static std::unordered_map<uint32_t, Ink> inks;
    static int english = -1;
    if (english != int(g_englishVersion)) {
        inks.clear();
        english = int(g_englishVersion);
    }
    return inks;
}

Ink game_ink(uint32_t code, bool main_color = false)
{
    const uint32_t prefix = code >> 8, character = code & 0xFF;
    if (g_englishVersion ? code >= std::size(kUsLetters) : prefix != 0 && (prefix < 0xF8 || prefix > 0xFA)) {
        return {0, 12, 0, 12};
    }
    auto& inks = measured_inks();
    const uint32_t key = code << 1 | (main_color ? 1 : 0);
    if (const auto known = inks.find(key); known != inks.end()) {
        return known->second;
    }
    // F8 and FA lie 124 rows up and F9 and FA in the upper 2 bits, as EmitMessageGlyph finds the glyph
    const int v = int(character / 20) * 12 - (prefix == 0xF8 || prefix == 0xFA ? 124 : 0);
    const Ink ink = measure_ink(int(character % 20) * 12, v, 12, 12, prefix >= 0xF9 ? 2 : 0, main_color);
    if (ink.right > ink.left) {
        inks[key] = ink;
    }
    return ink;
}

// A reading's small glyphs by their code less 0x50, the kana as numbered in the font, then 9 small kana, ゛, ゜, a space
constexpr uint32_t kReadingMarks = 0x37;

char16_t reading_letter(uint32_t index)
{
    return index < kReadingMarks ? japanese_letters::kLow[0x50 + index] : index == kReadingMarks ? u'゛' : u'゜';
}

Ink reading_ink(uint32_t index)
{
    auto& inks = measured_inks();
    const uint32_t key = 0x80000000u | index;
    if (const auto known = inks.find(key); known != inks.end()) {
        return known->second;
    }
    const int width = index >= kReadingMarks ? 3 : index >= 0x2E ? 4 : 6;  // as wide as the game draws it
    const Ink ink = measure_ink(int(index & 31) * 6, int(index >> 5) * 6 - 16, width, width == 3 ? 3 : 6, 0, false);
    if (ink.right > ink.left) {
        inks[key] = ink;
    }
    return ink;
}

game_text::Style letter_style()
{
    game_text::Style style;
    style.size = kSize;
    return style;
}

float letter_width(char16_t letter)
{
    return game_text::width(std::u16string_view(&letter, 1), letter_style());
}

// Room after a run of dots ("is...Do") before the next letter, since the font's dots sit closer than the game's
float gap_after(const uint32_t* codes, uint32_t count, uint32_t i)
{
    const char16_t m = meaning(codes[i] & 0xFFFF);
    const bool run_ends = m == u'…' || (m == u'.' && i > 0 && meaning(codes[i - 1] & 0xFFFF) == u'.');
    if (!run_ends || i + 1 >= count) {
        return 0;
    }
    const char16_t next = meaning(codes[i + 1] & 0xFFFF);
    return next != u'.' && next != u'…' && next != u' ' && is_letter(next) ? letter_width(u' ') / 2 : 0;
}

// How far a hyphen in a word is lowered onto the middle of the lowercase letters, where the font has it a pixel higher
float hyphen_drop()
{
    static float drop = -1;
    float hyphen_above = 0, hyphen_below = 0, x_above = 0, x_below = 0;
    if (drop < 0 && game_text::reach_up_and_down(u'-', letter_style(), hyphen_above, hyphen_below) &&
        game_text::reach_up_and_down(u'x', letter_style(), x_above, x_below)) {
        drop = std::max(0.0f, (hyphen_above - hyphen_below) / 2 - (x_above - x_below) / 2);
    }
    return std::max(drop, 0.0f);
}

Ink own_ink(char16_t letter)
{
    Ink ink;
    if (!game_text::reach_across(letter, letter_style(), ink.left, ink.right)) {
        ink = {0, letter_width(letter)};
    }
    return ink;
}

uint32_t japanese_code(char16_t letter)
{
    for (int place = 0; place < japanese_letters::kRows * japanese_letters::kColumns; ++place) {
        if (japanese_letters::kLow[place] == letter) {
            return place < MESSAGE_TWO_BYTE_FIRST ? uint32_t(place) : 0xF800u | uint32_t(place - 220);
        }
        if (japanese_letters::kHigh[place] == letter) {
            return place < 220 ? 0xF900u | uint32_t(place) : 0xFA00u | uint32_t(place - 220);
        }
    }
    return 0;
}

// The kana's and kanji's size and baseline, so that 回, which fills its cell's height, is as tall as the game's
// and sits on its strokes' middle. 0 until the font's image is in.
struct JapaneseFit {
    float size = 0, baseline = 0;
};

const JapaneseFit& japanese_fit()
{
    static JapaneseFit fit;
    static int english = -1;
    if (english != int(g_englishVersion)) {
        fit = {};
        english = int(g_englishVersion);
    }
    static const uint32_t code = japanese_code(u'回');
    float above = 0, below = 0;
    if (fit.size == 0 && code && game_text::reach_up_and_down(u'回', letter_style(), above, below) && above + below > 0) {
        const Ink game = game_ink(code, true);
        if (game.bottom > game.top) {
            fit.size = kSize * (game.bottom - game.top) / (above + below);
            fit.baseline = (game.top + game.bottom) / 2 + (above - below) / 2 * (fit.size / kSize);
        }
    }
    return fit;
}

// As EmitMessageGlyph works it out
uint32_t shade_color(uint32_t shade)
{
    return shade != 0 ? shade * 0x101010 : COLOR_NEUTRAL;
}

// As the glyph sprite's color scales the font's colors
uint32_t scaled(uint32_t color, uint32_t shade)
{
    const uint32_t scale = shade_color(shade) & 255;
    uint32_t out = 0;
    for (int at = 0; at < 24; at += 8) {
        out |= std::min<uint32_t>(255, ((color >> at) & 255) * scale / 128) << at;
    }
    return out;
}

// The palette's main color, which the glyphs' strokes are drawn in
uint32_t letter_color(uint32_t palette, uint32_t shade)
{
    const uint16_t clut = g_optionFontClut[palette];
    const uint16_t pixel = game_display::uploaded_pixel(int(clut & 0x3F) * 16 + 1, int(clut >> 6));
    uint32_t color = 0;
    for (int channel = 0; channel < 3; ++channel) {
        const uint32_t five = (pixel >> (5 * channel)) & 31;
        color |= (five << 3 | five >> 2) << (8 * channel);
    }
    return scaled(color, shade);
}

// Where a place laid out at `at` is drawn when what lies from `from` on is narrowed to `narrowed` of its width, leaving
// `at` exactly as it is at 1
float narrow(float at, float from, float narrowed)
{
    return at + (at - from) * (narrowed - 1);
}

void glyph_sprite(float x, float y, int u, int v, int width, int height, float narrowed, uint32_t clut, uint32_t color)
{
    if (narrowed == 1) {
        game_display::ui::sprite(x, y, u, v, width, height, clut, color);
    } else {
        game_display::ui::stretched_sprite(x, y, x + float(width) * narrowed, y + float(height), u, v, float(width),
                                           float(height), clut, color);
    }
}

// The font's own glyph, as the game draws it in the US version, or in the Japanese one
void draw_glyph(uint32_t code, float x, float top, int width, float narrowed, uint32_t palette, uint32_t shade)
{
    const bool english = g_englishVersion != 0;
    const uint32_t prefix = code >> 8, character = code & 0xFF;
    uint16_t clut = g_optionFontClut[palette | (prefix >= 0xF9 ? 8 : 0)];
    int v = int(character / 20) * 12;
    float y = top;
    if (prefix == 0 && english) {
        if (character >= 0x51 && character <= 0x54) {
            clut = g_messageSpecialCluts[character - 0x51];
        }
        if (character == 0x34 || character == 0x37 || character == 0x59 || character == 0x5B) {
            ++y;
        }
        if (character == 0x3D || character == 0x3E || character == 0x46) {
            y += 2;
        }
    } else if (prefix != 0) {
        if (!english && prefix == 0xF8 && character >= 0x15 && character <= 0x18) {
            clut = g_messageSpecialCluts[character - 0x15];
        }
        if (!(prefix & 1)) {
            v -= 124;
        }
    }
    game_display::ui::drawing_mode(kFontPage);
    glyph_sprite(x, y, int(character % 20) * 12, v & 255, width, 12, narrowed, clut, shade_color(shade));
}

// How high the middle of a button's image is above the baseline, halfway to the lowercase middle
float button_middle()
{
    float x_above = 0, x_below = 0;
    game_text::reach_up_and_down(u'x', letter_style(), x_above, x_below);
    return ((x_above - x_below) / 2 + game_text::cap_height(letter_style()) / 2) / 2;
}

// One of the PS1's buttons as a key or controller button, 11 columns wide as the game's symbol and as tall as the
// capitals; in a prompt for playing, the player's own control for what it does
void draw_button(input::Action action, bool playing, uint32_t code, float x, float top, int width, float narrowed,
                 uint32_t palette, uint32_t shade, uint32_t text_color)
{
    const control_images::Label label =
        playing ? control_images::player_button(action) : control_images::pad_button(action);
    game_text::Style style;
    style.size = kButtonSize;
    float left = 0, right = 0, above = 0, below = 0;
    if (!label.image || label.text.size() != 1 || !game_text::reach_across(label.text[0], style, left, right)) {
        draw_glyph(code, x, top, width, narrowed, palette, shade);
        return;
    }
    game_text::reach(label.text, style, above, below);
    const float tall = game_text::cap_height(letter_style());
    const float room_left = x, room_right = x + 11;
    float middle = top + kBaseline - button_middle();
    if (!g_englishVersion) {
        // The Japanese font's symbols sit higher in their cells
        const Ink game = game_ink(code);
        middle = game.bottom > game.top ? top + (game.top + game.bottom) / 2 : middle;
    }
    const float room_top = middle - tall / 2, room_bottom = room_top + tall;
    const float scale = std::min((room_right - room_left) / std::max(right - left, 0.01f),
                                 (room_bottom - room_top) / std::max(above + below, 0.01f));
    const float pen = narrow((room_left + room_right) / 2 - (left + right) / 2 * scale, x, narrowed);
    const float baseline = (room_top + room_bottom) / 2 + (above - below) / 2 * scale;
    const uint32_t color = label.color ? scaled(label.color, shade) : text_color;
    game_display::ui::text(pen, baseline, label.fill, kButtonSize * scale, narrowed,
                           scaled(control_images::kFillColor, shade));
    game_display::ui::text(pen, baseline, label.text, kButtonSize * scale, narrowed, color);
}

// The zenny mark is a Z with a bar across its middle, which the font doesn't have
void draw_zenny_bar(float x, float width, float baseline, uint32_t color)
{
    const float middle = baseline - game_text::cap_height(letter_style()) / 2, half = kSize * 0.045f;
    game_display::ui::shaded_rectangle(x + width * 0.12f, middle - half, x + width * 0.88f, middle + half,
                                       {color, color, color, color});
}

// Centered on the game's glyph across, on the kana's and kanji's baseline
void draw_japanese_letter(char16_t letter, uint32_t code, float x, float top, float narrowed, uint32_t color)
{
    const JapaneseFit& fit = japanese_fit();
    game_text::Style style;
    style.size = fit.size;
    Ink game = game_ink(code), own;
    if (game.right <= game.left) {
        game = {0, 12, 0, 12};
    }
    if (!game_text::reach_across(letter, style, own.left, own.right)) {
        own = {0, game_text::width(std::u16string_view(&letter, 1), style)};
    }
    const float at = narrow(x + (game.left + game.right) / 2 - (own.left + own.right) / 2, x, narrowed);
    game_display::ui::text(at, top + fit.baseline, std::u16string_view(&letter, 1), fit.size, narrowed, color);
}

void draw_reading(const uint32_t* packet, float dx, float dy)
{
    const uint32_t index = packet[kFirstGlyph] & 0xFFFF;
    const float x = float(int16_t(packet[kFirstGlyph] >> 16)) + dx, top = float(int16_t(packet[2] >> 16)) + dy;
    const uint32_t palette = (packet[1] >> 16) & 7, shade = (packet[1] >> 20) & 15;
    const char16_t letter = reading_letter(index);
    const JapaneseFit& fit = japanese_fit();
    game_text::Style style;
    style.size = fit.size / 2;
    Ink game = reading_ink(index), own;
    if (game.right <= game.left) {
        game = {0, 6, 0, 6};
    }
    if (!game_text::reach_across(letter, style, own.left, own.right)) {
        own = {0, game_text::width(std::u16string_view(&letter, 1), style)};
    }
    const float at = x + (game.left + game.right) / 2 - (own.left + own.right) / 2;
    float baseline = top + fit.baseline / 2, above = 0, below = 0;
    if (index >= kReadingMarks && game_text::reach_up_and_down(letter, style, above, below)) {
        baseline = top + (game.top + game.bottom) / 2 + (above - below) / 2;
    }
    game_display::ui::text(at, baseline, std::u16string_view(&letter, 1), style.size, 1, letter_color(palette, shade));
    game_display::ui::drawing_mode(kFontPage);
}

// The piece being built. A letter continues it while it comes next in the same text, line, colors and layer, with
// nothing else put into the frame's packets since.
struct Building {
    uint32_t* packet = nullptr;
    const uint32_t* end = nullptr;
    const uint32_t* table_place = nullptr;
    const uint8_t* next = nullptr;
    uint32_t key = 0;
    int y = 0;
    int next_x = 0;     // where the game's next glyph goes
    float own_end = 0;  // where the piece ends typeset
    uint32_t frame = 0;
};
Building g_building;
uint32_t g_frame = 0;
int g_alignment = 0;

// The framed message box whose text is being built, with no rows outside one
struct Window {
    int text_x = 0, left = 0, right = 0, rows = 0;
};
Window g_window;

// Whether the script centers this piece, which starts a line of the framed box, with spaces before it or with a
// one-row window just wide enough for it. A window's width goes in steps of 2 pixels, 12 in Japanese
// (MoveAndResizeBox), so the right margin is the left one or less than a step more.
bool centered_by_script(int x, const uint32_t* codes, uint32_t count)
{
    if (g_window.rows == 0 || x != (g_window.text_x & 0x3FF)) {
        return false;
    }
    if (meaning(codes[0]) == u' ') {
        return true;
    }
    if (g_window.rows != 1) {
        return false;
    }
    int end = g_window.text_x;
    for (uint32_t i = 0; i < count; ++i) {
        end += game_width(codes[i]);
    }
    const int left = g_window.text_x - g_window.left, right = g_window.right - end;
    return right >= left && right - left < (g_englishVersion ? 2 : 12);
}

// Fills a piece's packet after its tag, typeset from the game's start or from `follows` when it goes on from the piece
// before (below 0 when not). Returns where it ends.
float lay_out(uint32_t* packet, int x, int y, const uint32_t* codes, uint32_t count, uint32_t palette, uint32_t shade,
              bool after_figure, float follows, int alignment = 0)
{
    float letters = 0, others = 0, game_total = 0;
    for (uint32_t i = 0; i < count; ++i) {
        game_total += float(game_width(codes[i]));
        if (typeset(codes, count, i, after_figure)) {
            letters += letter_width(letter_of(meaning(codes[i]))) + gap_after(codes, count, i);
        } else {
            others += float(game_width(codes[i]));
        }
    }
    float start = float(x);
    if (follows >= 0) {
        start = follows;
    } else if (alignment == 2 || alignment == 3) {
        start += (game_total - letters * kSqueeze - others) * (alignment == 3 ? 0.5f : 1.0f);
    } else if (typeset(codes, count, 0, after_figure)) {
        start += game_ink(0x1B).left - own_ink(u'H').left * kSqueeze;
    }
    float squeeze = kSqueeze;
    // A piece ends no later than the game's own, so the text keeps the PS1's padding in its window
    const float room = float(x) + game_total - start - others;
    if (letters * squeeze > room && letters > 0) {
        squeeze = room / letters;
    }
    packet[1] = game_display::kMessageText | count | count << 8 | palette << 16 | shade << 20;
    packet[2] = uint32_t(uint16_t(x)) | uint32_t(uint16_t(y)) << 16;
    packet[3] = uint32_t(uint16_t(int16_t(std::lround(start * 16)))) |
                uint32_t(std::clamp(std::lround(squeeze * 4096), 1l, 0xFFFFl)) << 16;
    packet[4] = after_figure ? kAfterFigure : 0;
    int at = x;
    for (uint32_t i = 0; i < count; ++i) {
        packet[kFirstGlyph + i] = (codes[i] & 0xFFFF) | uint32_t(uint16_t(at)) << 16;
        at += game_width(codes[i]);
    }
    return start + letters * squeeze + others;
}

// A piece laid out at each frame, `dx` and `dy` further right and down than its packet says, with what lies from
// `origin` on narrowed to `narrowed` of its width
void draw_piece(const uint32_t* packet, uint32_t length, float dx, float dy, float origin = 0, float narrowed = 1)
{
    const uint32_t count = packet[1] & 0xFF, drawn = (packet[1] >> 8) & 0xFF;
    if (length < kFirstGlyph - 1 + count || drawn > count) {
        return;
    }
    if (packet[4] & kReading) {
        draw_reading(packet, dx, dy);
        return;
    }
    const uint32_t palette = (packet[1] >> 16) & 7, shade = (packet[1] >> 20) & 15;
    const bool after_figure = (packet[4] & kAfterFigure) != 0, button_name = (packet[4] & kButtonName) != 0;
    const float top = float(int16_t(packet[2] >> 16)) + dy, baseline = top + kBaseline;
    const float start = float(int16_t(packet[3])) / 16 + dx, squeeze = float(packet[3] >> 16) / 4096;
    const uint32_t* const codes = packet + kFirstGlyph;
    // Text the game spreads over a width has the game's spacing between glyphs, so each letter keeps its place
    bool spread = false;
    for (uint32_t i = 1; i < drawn; ++i) {
        spread = spread || int16_t(codes[i] >> 16) != int16_t(codes[i - 1] >> 16) + game_width(codes[i - 1] & 0xFFFF);
    }
    const uint32_t color = letter_color(palette, shade);
    static std::u16string line;  // end_line leaves it empty, its room kept for the next piece
    float line_x = 0, pen = start;
    auto place = [&](float at) { return narrow(at, origin, narrowed); };
    auto end_line = [&] {
        game_display::ui::text(place(line_x), baseline, line, kSize, squeeze * narrowed, color);
        line.clear();
    };
    for (uint32_t i = 0; i < drawn; ++i) {
        const uint32_t code = codes[i] & 0xFFFF;
        const char16_t m = meaning(code);
        const int width = game_width(code);
        const float x = spread ? float(int16_t(codes[i] >> 16)) + dx : pen;
        if (!spread && typeset(codes, count, i, after_figure)) {
            const char16_t letter = letter_of(m);
            const float own = letter_width(letter) * squeeze;
            if (m == u'-' || m == u'・') {
                // A hyphen in a word on the middle of the lowercase letters, the dot between buttons on their middle
                float above = 0, below = 0, at_baseline = baseline + hyphen_drop();
                if (m == u'・' && game_text::reach_up_and_down(letter, letter_style(), above, below)) {
                    at_baseline = baseline - button_middle() + (above - below) / 2;
                }
                end_line();
                game_display::ui::text(place(pen), at_baseline, std::u16string_view(&letter, 1), kSize,
                                       squeeze * narrowed, color);
                pen += own;
                continue;
            }
            if (line.empty()) {
                line_x = pen;
            }
            if (m == kZenny) {
                draw_zenny_bar(place(pen), own * narrowed, baseline, color);
            }
            line += letter;
            pen += own;
            if (const float gap = gap_after(codes, count, i)) {
                end_line();
                pen += gap * squeeze;
            }
            continue;
        }
        end_line();
        if (is_button(m)) {
            draw_button(input::Action(m - kButton), button_name, code, place(x), top, width, narrowed, palette, shade,
                        color);
        } else if (m == 0) {
            draw_glyph(code, place(x), top, width, narrowed, palette, shade);
        } else if (japanese_letter(m) && japanese_fit().size > 0) {
            draw_japanese_letter(m, code, place(x), top, narrowed, color);
        } else if (is_letter(m) && m != u' ') {
            // Centered on the game's strokes. Marks are centered up and down too, and a dash takes the game's
            // length in its main color, so a run keeps its gaps, and sits on the colon's middle.
            const char16_t letter = letter_of(m);
            const Ink game = game_ink(code, is_dash(m)), own = own_ink(letter);
            const Ink upright = is_dash(m) ? game_ink(0x13) : game;
            const float wide = is_dash(m) ? (game.right - game.left) / std::max(own.right - own.left, 0.01f) : 1.0f;
            const float at = place(x + (game.left + game.right) / 2 - (own.left + own.right) / 2 * wide);
            float above = 0, below = 0, at_baseline = baseline;
            if (m == u'-') {
                at_baseline = baseline + hyphen_drop();  // a run of hyphens in a sentence, as a hyphen in a word
            } else if (!is_digit(code) && !alphabetic(m) && upright.bottom > upright.top &&
                       game_text::reach_up_and_down(letter, letter_style(), above, below)) {
                at_baseline = top + (upright.top + upright.bottom) / 2 + (above - below) / 2;
            }
            if (m == kZenny) {
                draw_zenny_bar(at, letter_width(letter) * wide * narrowed, at_baseline, color);
            }
            game_display::ui::text(at, at_baseline, std::u16string_view(&letter, 1), kSize, wide * narrowed, color);
        }
        pen = x + float(width);
    }
    end_line();
    game_display::ui::drawing_mode(kFontPage);
}

uint32_t take_code(const uint8_t*& at)
{
    const uint32_t first = *at++;
    return first >= MESSAGE_DOUBLE_HEIGHT_END ? first << 8 | *at++ : first;
}

// Lays out a text from the game's tables as the game lays out its names, from where they start and without readings,
// and draws it when `drawn`, narrowed to `narrowed` of its width, and gives its width
float lay_out_line(float x, float y, const uint8_t* text, uint32_t palette, uint32_t shade, float narrowed, bool drawn)
{
    const bool sharp = sharp_letters();
    const float left = std::floor(x), top = std::floor(y), dx = x - left, dy = y - top;
    const uint32_t color = shade_color(shade);
    uint32_t codes[kMaxLetters];
    uint32_t count = 0;
    int pen = int(left), piece_x = pen;
    float follows = -1, end = left;
    bool after_figure = false;
    auto flush = [&] {
        if (count == 0) {
            return;
        }
        if (sharp) {
            uint32_t packet[kFirstGlyph + kMaxLetters];
            follows = lay_out(packet, piece_x, int(top), codes, count, palette, shade, after_figure, follows);
            if (drawn) {
                draw_piece(packet, kFirstGlyph - 1 + count, dx, dy, x, narrowed);
                game_display::ui::drawing_mode(kFontPage);
            }
            after_figure = is_figure(codes[count - 1] & 0xFFFF);
        } else if (drawn) {
            float at = float(piece_x) + dx;
            for (uint32_t i = 0; i < count; ++i) {
                draw_glyph(codes[i], narrow(at, x, narrowed), y, game_width(codes[i]), narrowed, palette, shade);
                at += float(game_width(codes[i]));
            }
        }
        end = std::max(end, sharp ? follows : float(pen));
        count = 0;
    };
    for (const uint8_t* at = text;;) {
        const bool reading = at[0] == MESSAGE_FURIGANA;
        at += reading ? 1 : 0;
        const uint8_t first = at[0];
        if (first == MESSAGE_COMMAND && at[1] == MSGCMD_MOVE_TEXT_X && !reading) {
            flush();
            follows = -1;
            pen += int8_t(at[2]);
            at += 3;
            continue;
        }
        if (first >= MESSAGE_COMMAND) {
            break;
        }
        if (first >= MESSAGE_TWO_BYTE_FIRST && first < MESSAGE_DOUBLE_HEIGHT_END) {
            // One of the large glyphs, 24 pixels square
            flush();
            follows = -1;
            const uint32_t tile = at[1], row = tile >= 100 ? (tile - 100) / 10 : tile / 10;
            if (drawn) {
                game_display::ui::drawing_mode(game_display::kDrawingMode |
                                               g_messageGlyphPages[first - MESSAGE_TWO_BYTE_FIRST]);
                glyph_sprite(narrow(float(pen) + dx, x, narrowed), y, int(tile % 10) * 24, int(row * 24) & 255, 24, 24,
                             narrowed, g_optionFontClut[palette | (tile >= 100 ? 8 : 0)], color);
                game_display::ui::drawing_mode(kFontPage);
            }
            pen += 24;
            end = std::max(end, float(pen));
            at += 2;
        } else {
            const uint32_t code = take_code(at);
            if (count == 0) {
                piece_x = pen;
            }
            codes[count++] = code;
            pen += game_width(code);
            if (count == kMaxLetters) {
                flush();
            }
        }
        if (reading) {
            at += 2 + at[0];
        }
    }
    flush();
    return end - left;
}

}  // namespace

namespace message_text {

void new_frame()
{
    ++g_frame;
}

void use_sharp_letters(bool on)
{
    g_sharp_letters = on;
}

void begin_window(int text_x, int left, int right, int rows)
{
    g_window = {text_x, left, right, rows};
}

void end_window()
{
    g_window = {};
}

void draw(const uint32_t* packet, uint32_t length)
{
    draw_piece(packet, length, 0, 0);
}
void draw_line(float x, float y, const uint8_t* text, uint32_t palette, uint32_t shade, float room)
{
    const float width = room > 0 ? lay_out_line(x, y, text, palette, shade, 1, false) : 0;
    lay_out_line(x, y, text, palette, shade, width > room ? room / width : 1, true);
}

std::u16string words(const uint8_t* text)
{
    std::u16string words;
    for (const uint8_t* at = text;;) {
        const bool reading = *at == MESSAGE_FURIGANA;
        at += reading ? 1 : 0;
        if (*at >= MESSAGE_COMMAND) {
            return words;
        }
        const char16_t letter = meaning(take_code(at));
        words += letter == kGap ? u' ' : letter;
        at += reading ? 2 + *at : 0;
    }
}

std::string describe(const uint32_t* packet, uint32_t length)
{
    const uint32_t count = packet[1] & 0xFF, drawn = (packet[1] >> 8) & 0xFF;
    const bool reading = (packet[4] & kReading) != 0;
    std::string text;
    for (uint32_t i = 0; i < count && kFirstGlyph - 1 + i < length; ++i) {
        const uint32_t code = packet[kFirstGlyph + i] & 0xFFFF;
        const char16_t m = reading ? reading_letter(code) : meaning(code);
        if (m == kGap) {
            text += ' ';
        } else if (m == kZenny) {
            text += "(zenny)";
        } else if (is_button(m)) {
            text += "(" + std::string(input::action_name(input::Action(m - kButton))) + ")";
        } else if (m >= 0x20 && m < 0x7F) {
            text += char(m);
        } else if (m >= 0x80 && m < 0x800) {
            text += char(0xC0 | m >> 6);
            text += char(0x80 | (m & 0x3F));
        } else if (m >= 0x800) {
            text += char(0xE0 | m >> 12);
            text += char(0x80 | ((m >> 6) & 0x3F));
            text += char(0x80 | (m & 0x3F));
        } else {
            text += '?';
        }
        if (i + 1 == drawn && drawn < count) {
            text += '|';
        }
    }
    char head[200];
    std::snprintf(head, sizeof(head),
                  "a piece of the game's text in sharp letters, the game's at (%d, %d), typeset from x %.2f %.3f as "
                  "wide as the font, palette %u, shade %u, %u of %u letters: ",
                  int16_t(packet[2]), int16_t(packet[2] >> 16), float(int16_t(packet[3])) / 16,
                  float(packet[3] >> 16) / 4096, (packet[1] >> 16) & 7, (packet[1] >> 20) & 15, drawn, count);
    return head + ("\"" + text + "\"");
}

}  // namespace message_text

extern "C" int AddMessageLetter(uint32_t glyph, const uint8_t* text, int advance, uint8_t layer)
{
    if (!sharp_letters()) {
        return 0;
    }
    const int x = int(glyph & 0x3FF), y = int((glyph >> 10) & 0x1FF);
    const uint32_t palette = (glyph >> 19) & 7, shade = (glyph >> 23) & 15;
    const uint32_t key = uint32_t(y) | palette << 9 | shade << 12;
    uint32_t* const table_place = menu_look::layer(layer);
    const bool prefixed = text[0] >= MESSAGE_DOUBLE_HEIGHT_END;
    const uint32_t code = prefixed ? uint32_t(text[0]) << 8 | text[1] : text[0];
    Building& piece = g_building;
    const bool same_frame = piece.packet && piece.frame == g_frame && piece.end == g_nextPacket && piece.table_place == table_place;
    if (same_frame && piece.key == key && piece.next == text && x >= piece.next_x) {
        const uint32_t count = piece.packet[1] & 0xFF, drawn = (piece.packet[1] >> 8) & 0xFF;
        if (drawn < count && (piece.packet[kFirstGlyph + drawn] & 0xFFFF) == code) {
            piece.packet[kFirstGlyph + drawn] = code | uint32_t(x) << 16;
            piece.packet[1] += 1u << 8;
            piece.next = text + (prefixed ? 2 : 1);
            piece.next_x = x + advance;
            return 1;
        }
    }
    // A new piece, its letters up to the text's next command, line break or large glyph
    uint32_t codes[kMaxLetters];
    uint32_t count = 0;
    for (const uint8_t* at = text; count < kMaxLetters;) {
        if (at[0] < MESSAGE_TWO_BYTE_FIRST) {
            codes[count++] = at[0];
            ++at;
        } else if (at[0] >= MESSAGE_DOUBLE_HEIGHT_END && at[0] < MESSAGE_COMMAND) {
            codes[count++] = uint32_t(at[0]) << 8 | at[1];
            at += 2;
        } else {
            break;
        }
    }
    const uint32_t before_count = piece.packet ? piece.packet[1] & 0xFF : 0;
    const bool follows = same_frame && piece.y == y && piece.next_x == x && before_count > 0 &&
                         ((piece.packet[1] >> 8) & 0xFF) == before_count;
    const bool after_figure = follows && is_figure(piece.packet[kFirstGlyph + before_count - 1] & 0xFFFF);
    const uint32_t words = kFirstGlyph - 1 + count;
    uint32_t* const packet = g_nextPacket;
    g_nextPacket += 1 + words;
    setlen(packet, words);
    const float own_end =
        lay_out(packet, x, y, codes, count, palette, shade, after_figure, follows ? piece.own_end : -1,
                g_alignment == 0 && !follows && centered_by_script(x, codes, count) ? 3 : g_alignment);
    packet[1] = (packet[1] & ~0xFF00u) | 1u << 8;
    packet[4] |= is_button_name(text) ? kButtonName : 0;
    for (uint32_t i = 1; i < count; ++i) {
        packet[kFirstGlyph + i] = codes[i];
    }
    addPrim(table_place, packet);
    piece = {packet, g_nextPacket, table_place, text + (prefixed ? 2 : 1), key, y, x + advance, own_end, g_frame};
    return 1;
}

extern "C" int AddMessageReading(uint32_t glyph, uint32_t index, uint8_t layer)
{
    if (g_englishVersion || !sharp_letters() || japanese_fit().size == 0) {
        return 0;
    }
    const int x = int(glyph & 0x3FF), y = int((glyph >> 10) & 0x1FF);
    const uint32_t palette = (glyph >> 19) & 7, shade = (glyph >> 23) & 15;
    uint32_t* const table_place = menu_look::layer(layer);
    uint32_t* const packet = g_nextPacket;
    g_nextPacket += 1 + kFirstGlyph;
    setlen(packet, kFirstGlyph);
    packet[1] = game_display::kMessageText | 1 | 1 << 8 | palette << 16 | shade << 20;
    packet[2] = uint32_t(uint16_t(x)) | uint32_t(uint16_t(y)) << 16;
    packet[3] = uint32_t(uint16_t(x * 16)) | 4096u << 16;
    packet[4] = kReading;
    packet[kFirstGlyph] = index | uint32_t(uint16_t(x)) << 16;
    addPrim(table_place, packet);
    return 1;
}

extern "C" void SetMessageTextAlignment(int alignment)
{
    g_alignment = alignment;
}

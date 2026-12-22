#pragma once
// The options page's look and lists, shared by its screens.
#include "game_platform/text/game_text.h"

#include <cstdint>
#include <initializer_list>
#include <string>
#include <string_view>

struct SubScreenMenu;

namespace menu_look {

constexpr uint32_t rgb(int red, int green, int blue)
{
    return uint32_t(red) | uint32_t(green) << 8 | uint32_t(blue) << 16;
}

// The colors of the game's options page, from its images' palettes
constexpr uint32_t kBox = rgb(82, 90, 115), kBoxText = rgb(246, 246, 238);
constexpr uint32_t kLabel = rgb(49, 131, 74), kLabelText = rgb(246, 246, 238);
constexpr uint32_t kLit = rgb(123, 82, 98), kLitText = rgb(246, 222, 222);
constexpr uint32_t kDim = rgb(65, 106, 98), kDimText = rgb(172, 180, 188);
constexpr uint32_t kHelpText = rgb(230, 222, 213);
constexpr uint32_t kChosenDark = rgb(84, 33, 50), kChosenLight = rgb(146, 58, 84);
constexpr uint32_t kChosenTextDark = rgb(99, 99, 99), kChosenTextLight = rgb(214, 200, 204);

// The words in the font's bold, a little thicker; the help in its regular weight
constexpr float kWordSize = 8.0f, kHelpSize = 8.5f, kThicker = 0.015f;
constexpr int kBoxHeight = 16;
constexpr int kArrowWidth = 12;  // the room each arrow takes at the ends of a value's box

// A layer of the frame's ordering table, 0 to 7, each drawn in front of the higher ones
uint32_t* layer(int number);
uint32_t position(int x, int y);
// The screen's area in video memory for the draw buffer being drawn, as the drawing area packets take it
struct ScreenArea {
    int16_t x, y, width, height;
};
const ScreenArea& screen_area();

// Packets drawn in the order they are added, linked into a layer together
class Group {
public:
    void add(std::initializer_list<uint32_t> words);
    void sprite(int x, int y, int u, int v, int width, int height, uint32_t palette);
    void box(int x, int y, int width, int height, uint32_t color);
    // In video memory, as screen_area() gives it
    void drawing_area(int x, int y, int width, int height);
    void link(int layer);

private:
    uint32_t* first_ = nullptr;
    uint32_t* last_ = nullptr;
};

// A list's rows cut off at its window while they slide by `slide`, with the text added to layer 3 until link()
class CutOffRows : public Group {
public:
    CutOffRows(int left, int top, int width, int height, int slide);
    void link();

private:
    int left_, top_, width_, height_, slide_;
};

// The chosen box goes from dark to light and back with the game's highlight, over 48 game frames (PulseHighlightColor)
uint32_t pulsed(uint32_t dark, uint32_t light);
game_text::Style word_style(uint32_t color);
float text_width(std::u16string_view text);
// A box with its word in the middle; the chosen one pulses
void boxed_word(Group& boxes, int x, int y, int width, uint32_t box, std::u16string_view text, uint32_t color,
                bool chosen = false);
// The arrows at the ends of a value's box, only on the sides the value can still move to
void value_arrows(int left, int right, int y, bool chosen, bool lower, bool higher);
// The bar a row lies on, from `left` to `right`, with an end piece on each side and its middle stretched
void row_bar(Group& group, int left, int right, int y);
void options_title(Group& shapes);
bool inside(float x, float y, int left, int top, int width, int height);

// The help, typed out a letter each game frame as in the game and wrapped to fit its lines
class TypedHelp {
public:
    // Typed out again from the start when it changes
    void show(std::u16string help);
    void clear();
    void draw(int x, int top, int width, int lines, int step);

private:
    std::u16string text_;
    size_t typed_ = 0;
};

// A list's cursor, its rows sliding after it as in the game (MoveListCursor), and its scroll bar
struct MenuList {
    int top, step, shown;  // the first row's y, the rows' spacing and how many fit in the window
    int scroll_x, scroll_top, scroll_height;
    int row = 0;
    int first = 0;        // the first row in view once the rows stop sliding
    int first_shown = 0;  // where the rows lie, in thirds of a row
    int moved = 0;        // the thirds of a row they moved since the frame before
    // The scroll bar's arrow the cursor moved toward, up below 0, lit for a game frame or 2 when the rows scroll
    // (MoveItemCursor)
    int arrow = 0;

    void reset();
    // `way` is 1 for down and -1 for up, or 0 to take it from where the row lies
    void choose(int to, int way);
    // Counts down the arrow, once a game frame before the cursor moves
    void run();
    // Moves the rows a step toward `first` and gives how much lower they lay in the frame before, in 16ths of a pixel
    int slide(bool drawn_before);
    int y(int r) const;
    // The rows in view, one more while the list lies between two rows
    int first_in_view() const;
    int end_in_view(int rows) const;
    // Drawn only when the rows don't all fit
    void draw_scroll_bar(Group& shapes, int rows) const;
};

namespace list_screen {

// Rows sliding out of the list are cut off at its edges
constexpr int kListLeft = 16, kListWidth = 288, kListHeight = 110;
constexpr int kRowLeft = 30, kRowRight = 288;
constexpr int kBarLeft = 28, kBarRight = 280;

MenuList list(int top);
// The windows, the title and the scroll bar
void draw(SubScreenMenu* menu, Group& shapes, const MenuList& list, int rows);
void draw_help(TypedHelp& help);

}  // namespace list_screen

// What the controller does in the game's menus this game frame, with the rows and values it moves by
struct MenuPad {
    uint32_t confirm, cancel, pressed;
    int down, across;
};
// A held direction moves again once the cursor stops sliding (MoveMenuCursor), a held `number` on every game frame
MenuPad menu_pad(int& sliding, bool number);

}  // namespace menu_look

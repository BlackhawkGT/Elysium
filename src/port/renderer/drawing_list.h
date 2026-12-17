#pragma once
// The shapes the renderer draws and the calls around them, kept in a list in their order so that a frame's drawing
// goes to the drawing thread whole. Places are in PS1 pixels of the 1024 x 512 area where the game keeps its frames
// and textures.
#include "renderer/game_textures.h"
#include "renderer/ps1_frame.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace renderer {

constexpr int kFrameWidth = PS1_FRAME_WIDTH, kFrameHeight = PS1_FRAME_HEIGHT;

using Rect = PixelRect;

// kDepthTest draws where nothing nearer is or where it lies a little behind (the drawing order decides there),
// kDepthAlways draws everywhere, kDepthTestOnly keeps no depth.
enum DepthTest : uint8_t { kNoDepthTest, kDepthTest, kDepthAlways, kDepthTestOnly };

// Shadows drawn onto surfaces neither land on the shapes of an owner with this bit nor stop at them
constexpr uint8_t kTakesNoShadow = 0x40;

// The table place of what lies outside the 3D ordering table, the largest the 16-bit places image holds
constexpr uint32_t kNoTablePlace = 0xFFFF;

// The structs a list holds have no gaps between their members, so lists of the same calls hold the same bytes
struct DepthSettings {
    DepthTest test = kNoDepthTest;
    uint8_t decal = 0;  // a decal shows this many units further behind, as the PS1's drawing order puts it later
    uint8_t owner = 0;  // whose model the shape is part of (1-127), where its shadow (kDepthTestOnly) doesn't draw
    bool once = false;  // a see-through shape draws over a pixel once until something solid covers it
    bool fog = false;   // the smooth fog moves each pixel toward the fog's color by a step that grows with distance
    bool whole_pixels = false;  // the corners are the game's whole pixels, with one distance for the whole shape
    // A see-through shape shows where the solid shape there came earlier in the drawing order, as on the PS1. With
    // a depth test it also shows where it lies in front.
    bool drawing_order = false;
    // A rectangle drawn as a four-cornered shape, whose texture coordinates end past its last texels
    bool rectangle = false;
    // A sprite drawn narrowed across to `narrow_to` parts of `narrow_of` toward `narrow_toward`, in half PS1 pixels
    uint8_t narrow_to = 0, narrow_of = 0;
    // A see-through shape with four corners drawn onto the solid surfaces under it (with kDepthTestOnly), through
    // the box numbered `surface` among List::surfaces'. `left_out` is the triangle the PS1 leaves out, 1 the first
    // and 2 the second, or 0.
    bool on_surface = false;
    uint8_t left_out = 0;
    int32_t narrow_toward = 0;
    uint32_t surface = 0;
    // For each of its two triangles, the plane it shares with others of its model or map piece (0 for none), so
    // they all take one depth and the last one drawn shows
    uint16_t shared_plane[2] = {};
};
static_assert(sizeof(DepthSettings) == 24);

struct Corner {
    float x = 0, y = 0;
    float distance = 1;  // from the camera, for the depth test and for textures in perspective
    uint32_t color = 0;  // red, green and blue in the low 3 bytes
    float u = 0, v = 0;  // in texels of the texture page
};
static_assert(sizeof(Corner) == 24);

// A polygon of 3 or 4 corners, whose second triangle is the last 3; a line a PS1 pixel thick through 2 to 4
// corners; or a sprite, a rectangle `width` x `height` from its one corner with a texel to each PS1 pixel
enum class ShapeKind : uint8_t { kPolygon, kLine, kSprite };
// Whether the corners' colors shade the texture or its colors show as they are
enum class Texture : uint8_t { kNone, kShaded, kAsItIs };

struct Shape {
    ShapeKind kind = ShapeKind::kPolygon;
    uint8_t corner_count = 3;
    // 0 for an opaque shape, else how a see-through one goes with what lies under it, the average (1), added (2),
    // taken away (3) or a quarter of it added (4)
    uint8_t blend = 0;
    Texture texture = Texture::kNone;
    // The texture page as the PS1 numbers it (its place in 64-pixel columns and 256-pixel rows in the low 5 bits, its
    // color depth in bits 7 and 8), and the palette's place (x / 16 | y << 6)
    uint16_t page = 0, palette = 0;
    uint16_t width = 0, height = 0;
    DepthSettings depth;
    Corner corners[4];
};
static_assert(offsetof(Shape, corners) == 36 && sizeof(Shape) == 132);

// The box in the 3D that a shape drawn onto the surfaces under it falls through, from a rectangle straight down by
// its reach. Each point lands on the first solid surface under it, and its color there is the steps left from the
// surface to the reach's end, at most 128.
struct Surface {
    float middle[2];
    float corner[3], across[3], down[3];
    float reach[3];
    float lengths[2];  // the rectangle's sides' lengths, in reaches
    // The reach in units of height, above and below where the color's steps start to count
    float above, below;
    float step;  // the units in a step of its color
    uint32_t caster;  // whose shadow it is, which it never lands on (0 for none)
};
static_assert(sizeof(Surface) == 80);

// A line of letters from a font, drawn at the frame's resolution
struct TextLine {
    float x = 0, y = 0;  // where its baseline starts
    float size = 0;      // in PS1 pixels
    float squeeze = 1;   // how wide the letters are against the font's
    float thicker = 0;   // how much thicker the strokes are, in parts of the size
    float border = 0;    // the border's width, in parts of the size, 0 for none
    uint32_t color = 0;  // red in the low byte
    uint32_t border_color = 0;
    int32_t weight = 0;  // 0 regular, 1 bold
};
static_assert(sizeof(TextLine) == 36);

// The most corners each outline of a band has
constexpr size_t kBandCorners = 8;

// How many strips of texture the game scrolls at once
constexpr int kScrolledStrips = 2;

// Steps of a row, which a scrolled strip's window lies on
constexpr int kStripRowSteps = 64;

// A strip of texture the game scrolls by copying a window of a longer strip over it once a game frame. Shapes read
// the longer strip at the window's place instead, so the texture moves smoothly between frames.
struct ScrolledStrip {
    Rect place;          // where the window is copied to; no strip when it is empty
    int32_t from_x = 0;  // the longer strip's column
    int32_t window = 0;  // the window's top row in the longer strip, in 64ths of a row
    // The first row of a longer strip whose rows go round, -1 for one that goes on downward
    int32_t round_first_row = -1;
};
static_assert(sizeof(ScrolledStrip) == 28);

class List {
public:
    // The frame the game draws next for the screen. `per_x` and `per_y` are how many of its PS1 pixels lie across
    // and down one PS1 pixel of a 320 x 240 frame, so a larger frame is drawn at the screen's resolution too. Shapes
    // outside every frame aren't drawn.
    void frame(Rect area, int per_x, int per_y)
    {
        add(Call::kFrame, {area.x, area.y, area.width, area.height, per_x, per_y});
    }
    // What is drawn after this shows only inside `area`, less a part of a PS1 pixel (in 256ths) at its left and
    // right, so a narrowed area ends where narrowed shapes do
    void area(Rect area, int trim_left = 0, int trim_right = 0)
    {
        add(Call::kArea, {area.x, area.y, area.width, area.height, trim_left, trim_right});
    }
    // What is drawn after this sets the mask bit of its pixels
    void mask(bool set) { add(Call::kMask, {set}); }
    // Fills the part of each frame and copy inside `area` with a color (red in the low byte), whatever the drawing
    // area
    void clear(Rect area, uint32_t color) { add(Call::kClear, {area.x, area.y, area.width, area.height, color}); }
    // Copies what lies in an area to the same size at (x, y)
    void copy(Rect from, int x, int y) { add(Call::kCopy, {from.x, from.y, from.width, from.height, x, y}); }
    // Only the corners it has are kept
    void shape(const Shape& shape)
    {
        const size_t corners = shape.corner_count < 4 ? shape.corner_count : 4;
        const size_t bytes = offsetof(Shape, corners) + corners * sizeof(Corner);
        std::memcpy(room(Call::kShape, bytes / 4), &shape, bytes);
    }
    // Starts a frame's 3D in an area, with no depths, owners or places yet. With `keeps_places` set, or keep_places
    // given what this returns, its solid shapes keep their places in the 3D ordering table for the sky behind the 3D
    // and the shapes drawn by the game's order.
    size_t begin_3d(Rect area, bool keeps_places = false)
    {
        const size_t at = words_.size();
        add(Call::kBegin3d, {area.x, area.y, area.width, area.height, keeps_places});
        return at;
    }
    void keep_places(size_t begin_3d) { words_[begin_3d + 5] = 1; }
    // The solid 3D ends and its see-through part starts
    void see_through_part() { add(Call::kSeeThroughPart, {}); }
    // While on, what is drawn shows only where the solid 3D so far doesn't (the sky)
    void behind_3d(bool behind) { add(Call::kBehind3d, {behind}); }
    // The place in the 3D ordering table of what is drawn next, for see-through shapes to go by
    void table_place(uint32_t place) { add(Call::kTablePlace, {place}); }
    // The boxes that the 3D's shapes drawn onto surfaces fall through, given before the solid shapes they land on
    void surfaces(std::span<const Surface> surfaces)
    {
        std::memcpy(room(Call::kSurfaces, surfaces.size_bytes() / 4), surfaces.data(), surfaces.size_bytes());
    }
    // The screen ripple. It draws the frame again line by line, each taken from the line a sine wave points to, and
    // tints it (128 leaves a color as it is). The amount multiplies the sine in 4096ths or, without `by_factor`,
    // shifts it. `position` is the wave's place in 128ths of a line, below 16384.
    void ripple(Rect frame, uint32_t tint, int amount, bool by_factor, int position)
    {
        add(Call::kRipple, {frame.x, frame.y, frame.width, frame.height, tint, amount, by_factor, position});
    }
    void text(const TextLine& line, std::u16string_view characters);
    // The band of one color between two closed outlines of as many corners each (x and y of each in turn, 3 to
    // kBandCorners of them). Each pixel on its edges takes the share of it the band covers.
    void band(std::span<const float> inner, std::span<const float> outer, uint32_t color);
    // One of the kScrolledStrips strips, for what is drawn after this
    void scrolled_strip(int number, const ScrolledStrip& strip);
    // Loads colors of 8 bits a channel as a texture for what is drawn after this, red in the low byte and the mask
    // bit as 255 in the top one
    void load_colors(Rect area, std::span<const uint32_t> colors);

    // Where the next call starts among the list's words, for erase and append
    size_t size() const { return words_.size(); }
    bool empty() const { return words_.empty(); }
    void erase(size_t from = 0) { words_.resize(from); }
    void append(const List& other, size_t from = 0)
    {
        words_.insert(words_.end(), other.words_.begin() + std::ptrdiff_t(from), other.words_.end());
    }
    bool operator==(const List& other) const { return words_ == other.words_; }
    void swap(List& other) { words_.swap(other.words_); }
    // A hash of the calls
    uint64_t fingerprint() const;
    // The calls, a line each
    std::string describe() const;

    enum class Call : uint8_t {
        kFrame,
        kArea,
        kMask,
        kClear,
        kCopy,
        kShape,
        kBegin3d,
        kSeeThroughPart,
        kBehind3d,
        kTablePlace,
        kSurfaces,
        kRipple,
        kText,
        kBand,
        kScrolledStrip,
        kLoadColors
    };
    // Goes through the calls in their order. A call's numbers are read as they were given, from the first on.
    class Reader {
    public:
        explicit Reader(const List& list) : at_(list.words_.data()), end_(at_ + list.words_.size()) {}
        bool done() const { return at_ >= end_; }
        Call call() const { return Call(*at_ & 0xFF); }
        void next() { at_ += 1 + (*at_ >> 8); }
        uint32_t word(size_t i) const { return at_[1 + i]; }
        int number(size_t i) const { return int(int32_t(at_[1 + i])); }
        Rect rect(size_t first) const
        {
            return {number(first), number(first + 1), number(first + 2), number(first + 3)};
        }
        // A struct the call holds from its word `first` on
        template <class T>
        T read(size_t first = 0) const
        {
            T value;
            std::memcpy(static_cast<void*>(&value), at_ + 1 + first, sizeof(T));
            return value;
        }
        // The call's words from word `first` on
        std::span<const uint32_t> rest(size_t first) const { return {at_ + 1 + first, (*at_ >> 8) - first}; }
        Shape shape() const
        {
            Shape shape;
            std::memcpy(static_cast<void*>(&shape), at_ + 1, size_t(*at_ >> 8) * 4);
            return shape;
        }

    private:
        const uint32_t* at_;
        const uint32_t* end_;
    };

private:
    void add(Call call, std::initializer_list<int64_t> numbers)
    {
        words_.push_back(uint32_t(call) | uint32_t(numbers.size()) << 8);
        for (const int64_t number : numbers) {
            words_.push_back(uint32_t(number));
        }
    }
    // A call of so many words after its first, zeroed, for the caller to fill
    uint32_t* room(Call call, size_t words)
    {
        const size_t at = words_.size();
        words_.resize(at + 1 + words);
        words_[at] = uint32_t(call) | uint32_t(words) << 8;
        return words_.data() + at + 1;
    }

    std::vector<uint32_t> words_;
};

}  // namespace renderer

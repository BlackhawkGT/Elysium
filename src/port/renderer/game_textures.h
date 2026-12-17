#pragma once
// The game's textures, each at the place the game gave it, the latest on top. They are the loaded textures and
// palettes, and the drawn textures, which are what the game drew (its frames, and the copies it makes of them to
// draw them again). A shape names its texture and its palette by their places among them.
#include <algorithm>
#include <cstdint>
#include <memory>
#include <vector>

// A rectangle of PS1 pixels
struct PixelRect {
    int x = 0, y = 0, width = 0, height = 0;
    bool empty() const { return width <= 0 || height <= 0; }
    bool operator==(const PixelRect&) const = default;
    bool holds(const PixelRect& other) const
    {
        return other.x >= x && other.y >= y && other.x + other.width <= x + width &&
               other.y + other.height <= y + height;
    }
};

inline PixelRect intersect(const PixelRect& a, const PixelRect& b)
{
    const int x0 = std::max(a.x, b.x), y0 = std::max(a.y, b.y);
    const int x1 = std::min(a.x + a.width, b.x + b.width), y1 = std::min(a.y + a.height, b.y + b.height);
    return {x0, y0, std::max(0, x1 - x0), std::max(0, y1 - y0)};
}

class GameTextures {
public:
    // A texture's pixels, 8 bits a channel with the mask bit in alpha. The threads' lists share them, so they never
    // change.
    using Colors = std::shared_ptr<const std::vector<uint32_t>>;

    // Puts a loaded texture on top and drops what it covers. Returns the part where a color changed.
    PixelRect load(const PixelRect& area, Colors colors);
    // Copies the loaded colors at `from` to the same size at `to`, into the loaded textures there when they cover it
    // all, else as a loaded texture of its own. Returns the part where a color changed.
    PixelRect copy(const PixelRect& from, const PixelRect& to);
    // An area's loaded colors, 0 where no loaded texture lies
    void read(const PixelRect& area, uint32_t* colors) const;
    uint32_t color(int x, int y) const;

    // Puts a drawn texture on top in an area, naming the render target that holds its pixels by its number. The
    // loaded textures under it keep their colors. Returns an area around it where that target's drawn textures lie
    // on top all over.
    PixelRect drawn(const PixelRect& area, int target);
    // Drops a render target's drawn textures
    void forget_drawn(int target);
    // Gives a render target's drawn textures to another number
    void renumber_drawn(int target, int to);
    bool has_drawn(int target) const;
    // Whether a drawn texture of a render target lies on top anywhere
    bool drawn_shows(int target);
    // Whether any drawn texture lies on top in an area, and the smallest part of the area that holds all of them
    // there
    bool drawn_on_top(const PixelRect& area, PixelRect* where = nullptr);
    // Goes up whenever where drawn textures lie on top may have changed
    uint32_t drawn_changes() const { return drawn_changes_; }
    // What lies on top, a drawn texture's render target or one of these
    enum : int { kNothing = -1, kLoaded = -2 };
    // The latest thing that reaches into an area
    int on_top(const PixelRect& area) const;
    void on_top(const PixelRect& area, std::vector<int>& each) const;

private:
    struct Texture {
        PixelRect area;
        Colors colors;  // none for a drawn texture
        int target = kNothing;
    };
    // The smallest part of an area that holds every pixel `colors` would change
    PixelRect changed_by(const PixelRect& area, const uint32_t* colors);
    void add(const PixelRect& area, Colors colors, int target = kNothing);

    std::vector<Texture> textures_;  // the latest last
    uint32_t drawn_changes_ = 0;
    std::vector<uint32_t> before_;
    std::vector<int> on_top_;
};

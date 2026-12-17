#pragma once
// The PS1 graphics chip's commands and their settings, and where a packet's words lie by its command
#include <stdint.h>

#ifdef __cplusplus
#include <algorithm>
#include <cstddef>

namespace ps1_gpu {
#endif

static const uint32_t kClearTextureCache = 0x01, kFillRectangle = 0x02, kCopyRectangle = 0x80;
// The first command of each kind of shape, so the polygons run from kPolygon up to kLine
static const uint32_t kPolygon = 0x20, kLine = 0x40, kRectangle = 0x60;
static const uint32_t kSetDrawingMode = 0xE1, kSetTextureWindow = 0xE2, kSetAreaTopLeft = 0xE3,
                      kSetAreaBottomRight = 0xE4, kSetDrawingOffset = 0xE5, kSetMaskBit = 0xE6;
// A shape command's flags, where a polygon and a line read some bits their own way
static const uint32_t kRawTexture = 0x01, kSeeThrough = 0x02, kTextured = 0x04, kShaded = 0x10;
static const uint32_t kFourCorners = 0x08, kPolyline = 0x08, kFourCornerPolyline = 0x04;

// How a see-through shape blends with what lies under it, in a drawing mode or a polygon's texture page
static const uint32_t kHalfBlend = 0 << 5, kAddBlend = 1 << 5, kSubtractBlend = 2 << 5, kQuarterBlend = 3 << 5;
static const uint32_t kBlendBits = 3 << 5;
// A texture page's colors
static const uint32_t k4BitColors = 0 << 7, k8BitColors = 1 << 7, k15BitColors = 2 << 7;
// Dithering, and drawing into the area the frame is shown from, in a drawing mode
static const uint32_t kDither = 0x200, kDrawOnDisplay = 0x400;

#ifdef __cplusplus
// The texels a texture page holds across and down
constexpr int kTexturePageSize = 256;

// A texture page by its place, in steps of 64 pixels across and 256 down
constexpr uint32_t texture_page(int x, int y)
{
    return uint32_t(x / 64) | uint32_t(y / 256) << 4;
}

// The video memory's size in the PS1 library's state at 0x800786C0, 1024 by 512 on every retail console
constexpr int kVideoMemoryWidth = 1024, kVideoMemoryHeight = 512;

// 0x800622D8 and 0x80062370, one corner of the drawing area, held inside the video memory
constexpr uint32_t area_corner_word(uint32_t command, int x, int y)
{
    const uint32_t column = uint32_t(std::clamp(x, 0, kVideoMemoryWidth - 1));
    const uint32_t row = uint32_t(std::clamp(y, 0, kVideoMemoryHeight - 1));
    return command << 24 | row << 10 | column;
}

constexpr int area_corner_x(uint32_t word)
{
    return int(word & 0x3FF);
}

constexpr int area_corner_y(uint32_t word)
{
    return int((word >> 10) & 0x1FF);
}

constexpr bool is_shape(uint32_t code)
{
    return code >= kPolygon && code < kCopyRectangle;
}

// A textured rectangle whose packet gives its size
constexpr bool is_sized_sprite(uint32_t code)
{
    return (code & ~(kSeeThrough | kRawTexture)) == (kRectangle | kTextured);
}

// A rectangle's width and height, or 0 when its packet gives them
constexpr int rectangle_side(uint32_t code)
{
    constexpr int kSides[] = {0, 1, 8, 16};
    return kSides[(code >> 3) & 3];
}

// `length` counts the words after the link, and the corners lie `stride` words apart
struct PacketLayout {
    size_t length = 0, corners = 1, stride = 1;
    bool polyline = false;
};

inline PacketLayout layout_of(uint32_t code)
{
    PacketLayout layout;
    if (code < kLine) {
        const bool textured = code & kTextured, shaded = code & kShaded;
        layout.corners = (code & kFourCorners) ? 4 : 3;
        layout.stride = 1 + textured + shaded;
        layout.length = 1 + layout.corners * (1 + textured) + (shaded ? layout.corners - 1 : 0);
    } else if (code < kRectangle) {
        const bool shaded = code & kShaded;
        layout.polyline = code & kPolyline;
        layout.corners = layout.polyline ? ((code & kFourCornerPolyline) ? 4 : 3) : 2;
        layout.stride = shaded ? 2 : 1;
        layout.length = 1 + layout.corners * layout.stride - (shaded ? 1 : 0) + (layout.polyline ? 1 : 0);
    } else {
        layout.length = 2 + ((code & kTextured) ? 1 : 0) + (rectangle_side(code) == 0 ? 1 : 0);
    }
    return layout;
}

}  // namespace ps1_gpu
#endif

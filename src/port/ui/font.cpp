#include "ui/font.h"

#include "platform/built_in_files.h"

#define STB_TRUETYPE_IMPLEMENTATION
#include <stb_truetype.h>

#include <algorithm>
#include <cmath>
#include <limits>

namespace ui {

static std::span<const uint8_t> font_file(std::string_view name)
{
    return built_in_files::find("fonts/" + std::string(name));
}

bool Font::load(std::string_view name, float pixel_height, std::string& error)
{
    const std::span<const uint8_t> bytes = font_file(name);
    stbtt_fontinfo info;
    if (bytes.empty() || !stbtt_InitFont(&info, bytes.data(), stbtt_GetFontOffsetForIndex(bytes.data(), 0))) {
        error = "Could not read the font " + std::string(name);
        return false;
    }
    const float scale = stbtt_ScaleForPixelHeight(&info, pixel_height);
    int ascent = 0, descent = 0, gap = 0;
    stbtt_GetFontVMetrics(&info, &ascent, &descent, &gap);
    ascent_ = float(ascent) * scale;
    line_height_ = float(ascent - descent + gap) * scale;

    // Two samples per pixel across make the letters' edges sharper at small sizes
    const int count = kLast - kFirst + 1;
    std::vector<stbtt_packedchar> packed(static_cast<size_t>(count));
    for (int size = 256; size <= 4096; size *= 2) {
        atlas_.assign(size_t(size) * size_t(size), 0);
        stbtt_pack_context context;
        if (!stbtt_PackBegin(&context, atlas_.data(), size, size, 0, 1, nullptr)) {
            break;
        }
        stbtt_PackSetOversampling(&context, 2, 1);
        const bool fits = stbtt_PackFontRange(&context, bytes.data(), 0, pixel_height, kFirst, count, packed.data());
        stbtt_PackEnd(&context);
        if (fits) {
            atlas_width_ = atlas_height_ = size;
            glyphs_.resize(size_t(count));
            for (int i = 0; i < count; ++i) {
                const stbtt_packedchar& p = packed[size_t(i)];
                glyphs_[size_t(i)] = {float(p.x0), float(p.y0), float(p.x1), float(p.y1),
                                      p.xoff, p.yoff, p.xoff2, p.yoff2, p.xadvance};
            }
            return true;
        }
    }
    error = "The letters don't fit into an image of 4096 x 4096 pixels at this size";
    return false;
}

const Glyph* Font::glyph(char c) const
{
    if (c < kFirst || c > kLast || glyphs_.empty()) {
        return nullptr;
    }
    return &glyphs_[size_t(c - kFirst)];
}

float Font::measure(std::string_view text) const
{
    float width = 0;
    for (char c : text) {
        if (const Glyph* g = glyph(c)) {
            width += g->advance;
        }
    }
    return width;
}

LetterFont::LetterFont() = default;
LetterFont::~LetterFont() = default;

bool LetterFont::load(std::string_view name, std::string& error)
{
    bytes_ = font_file(name);
    info_ = std::make_unique<stbtt_fontinfo>();
    if (bytes_.empty() || !stbtt_InitFont(info_.get(), bytes_.data(), stbtt_GetFontOffsetForIndex(bytes_.data(), 0))) {
        info_.reset();
        error = "Could not read the font " + std::string(name);
        return false;
    }
    return true;
}

namespace {

constexpr float kFar = 1e20f;

// The lower envelope of parabolas (Felzenszwalb and Huttenlocher) for each sample's distance to the nearest one
void distances_along(const float* from, float* to, int count, float step, std::vector<int>& lowest,
                     std::vector<float>& bounds)
{
    const float squared = step * step;
    lowest[0] = 0;
    bounds[0] = -std::numeric_limits<float>::infinity();
    bounds[1] = std::numeric_limits<float>::infinity();
    int k = 0;
    for (int q = 1; q < count; ++q) {
        float crossing = 0;
        for (;;) {
            const int r = lowest[size_t(k)];
            crossing = ((from[q] + squared * float(q) * float(q)) - (from[r] + squared * float(r) * float(r))) /
                       (2 * squared * float(q - r));
            if (crossing > bounds[size_t(k)]) {
                break;
            }
            --k;
        }
        ++k;
        lowest[size_t(k)] = q;
        bounds[size_t(k)] = crossing;
        bounds[size_t(k) + 1] = std::numeric_limits<float>::infinity();
    }
    k = 0;
    for (int p = 0; p < count; ++p) {
        while (bounds[size_t(k) + 1] < float(p)) {
            ++k;
        }
        const int r = lowest[size_t(k)];
        to[p] = squared * float(p - r) * float(p - r) + from[r];
    }
}

// Squared distances over an image, down its columns, then along its rows, whose pixels are `across` as wide as tall
void distances_over(std::vector<float>& grid, int width, int height, float across)
{
    const size_t longest = size_t(std::max(width, height));
    std::vector<float> from(longest), to(longest), bounds(longest + 1);
    std::vector<int> lowest(longest);
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            from[size_t(y)] = grid[size_t(y) * size_t(width) + size_t(x)];
        }
        distances_along(from.data(), to.data(), height, 1, lowest, bounds);
        for (int y = 0; y < height; ++y) {
            grid[size_t(y) * size_t(width) + size_t(x)] = to[size_t(y)];
        }
    }
    for (int y = 0; y < height; ++y) {
        float* row = grid.data() + size_t(y) * size_t(width);
        distances_along(row, to.data(), width, across, lowest, bounds);
        std::copy(to.begin(), to.begin() + width, row);
    }
}

}  // namespace

bool LetterFont::make(uint32_t character, float size, float stretch, float range, Letter& letter) const
{
    const int glyph = info_ ? stbtt_FindGlyphIndex(info_.get(), int(character)) : 0;
    if (glyph == 0) {
        return false;
    }
    const float scale_y = stbtt_ScaleForMappingEmToPixels(info_.get(), size);
    const float scale_x = scale_y * stretch;
    int advance = 0, bearing = 0, x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    stbtt_GetGlyphHMetrics(info_.get(), glyph, &advance, &bearing);
    stbtt_GetGlyphBitmapBox(info_.get(), glyph, scale_x, scale_y, &x0, &y0, &x1, &y1);
    letter.advance = float(advance) * scale_x;
    letter.distances.clear();
    letter.width = letter.height = 0;
    if (x1 <= x0 || y1 <= y0) {
        return true;
    }
    // Drawn with room around it for the distances outside it
    const int room_x = int(std::ceil(range * stretch)) + 1, room_y = int(std::ceil(range)) + 1;
    const int width = x1 - x0 + 2 * room_x, height = y1 - y0 + 2 * room_y;
    std::vector<uint8_t> coverage(size_t(width) * size_t(height), 0);
    stbtt_MakeGlyphBitmap(info_.get(), coverage.data() + size_t(room_y) * size_t(width) + size_t(room_x), x1 - x0,
                          y1 - y0, width, scale_x, scale_y, glyph);
    // How far each pixel lies outside and inside the outline (Mapbox's TinySDF)
    std::vector<float> outside(coverage.size()), inside(coverage.size());
    for (size_t i = 0; i < coverage.size(); ++i) {
        const float covered = float(coverage[i]) / 255.0f, edge = 0.5f - covered;
        outside[i] = coverage[i] == 255 ? 0 : coverage[i] == 0 ? kFar : edge > 0 ? edge * edge : 0;
        inside[i] = coverage[i] == 0 ? 0 : coverage[i] == 255 ? kFar : edge < 0 ? edge * edge : 0;
    }
    distances_over(outside, width, height, 1 / stretch);
    distances_over(inside, width, height, 1 / stretch);
    letter.distances.resize(coverage.size());
    for (size_t i = 0; i < coverage.size(); ++i) {
        const float distance = std::sqrt(inside[i]) - std::sqrt(outside[i]);
        letter.distances[i] = uint8_t(std::clamp(std::lround(128.0f + distance / range * 127.0f), 0l, 255l));
    }
    letter.width = width;
    letter.height = height;
    letter.left = float(x0 - room_x);
    letter.top = float(y0 - room_y);
    return true;
}

float LetterFont::advance(std::u16string_view characters, float size) const
{
    if (!info_) {
        return 0;
    }
    const float scale = stbtt_ScaleForMappingEmToPixels(info_.get(), size);
    float total = 0;
    for (const char16_t character : characters) {
        int advance = 0, bearing = 0;
        stbtt_GetCodepointHMetrics(info_.get(), character, &advance, &bearing);
        total += float(advance) * scale;
    }
    return total;
}

bool LetterFont::reach(uint32_t character, float size, float& above, float& below) const
{
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    if (!info_ || !stbtt_GetCodepointBox(info_.get(), int(character), &x0, &y0, &x1, &y1)) {
        return false;
    }
    const float scale = stbtt_ScaleForMappingEmToPixels(info_.get(), size);
    above = float(y1) * scale;
    below = float(-y0) * scale;
    return true;
}

bool LetterFont::reach_across(uint32_t character, float size, float& left, float& right) const
{
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    if (!info_ || !stbtt_GetCodepointBox(info_.get(), int(character), &x0, &y0, &x1, &y1)) {
        return false;
    }
    const float scale = stbtt_ScaleForMappingEmToPixels(info_.get(), size);
    left = float(x0) * scale;
    right = float(x1) * scale;
    return true;
}

float LetterFont::cap_height(float size) const
{
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    if (!info_ || !stbtt_GetCodepointBox(info_.get(), 'H', &x0, &y0, &x1, &y1)) {
        return size * 0.7f;
    }
    return float(y1) * stbtt_ScaleForMappingEmToPixels(info_.get(), size);
}

}  // namespace ui

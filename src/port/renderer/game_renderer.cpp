#include "renderer/game_renderer.h"

#include "renderer/drawing_thread.h"
#include "renderer/pipeline_parts.h"
#include "renderer/shader_shared.h"

#include "renderer/shaders.h"

#include <SDL3/SDL_log.h>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <numeric>

namespace {

using namespace shader_shared;

// The game places its frames, textures and palettes in 1024 x 512 PS1 pixels
constexpr int kPlacesWidth = 1024, kPlacesHeight = 512;
constexpr GameRenderer::Rect kPlaces{0, 0, kPlacesWidth, kPlacesHeight};
using renderer::kFrameHeight;
using renderer::kFrameWidth;
// The vertex shader keeps a sprite's corners within 32 bits up to this scale
constexpr int kLargestScale = 32;
constexpr size_t kVertexBufferBytes = 8u << 20;
constexpr uint32_t kTexturePages = (kPlacesWidth / kPageColumnWidth) * (kPlacesHeight / kTexturePageSize);
// Room for the texel numbers of every texture page
constexpr size_t kStagingBytes = size_t(kTexturePages) * kTexturePageSize * kTexturePageSize;
constexpr VkImageUsageFlags kCopied = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
constexpr VkImageUsageFlags kTargetUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | kCopied;
constexpr VkImageUsageFlags kDepthsUsage =
    VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
constexpr VkImageUsageFlags kPlacesUsage =
    VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;

// After the blends' pipelines, one that draws only depths and one for letters and bands, which cover their edge
// pixels in part
constexpr int kDepthOnly = kAddQuarter + 1;
constexpr int kCoverage = kDepthOnly + 1;
// The kinds of drawing with pipelines of their own, as pipelines_for picks them
enum DrawingKind {
    kCommon,  // the rest, and the solid 3D when its places aren't kept
    kSolidKeepingPlaces,
    kInDrawingOrder,
    kBehind3D,
    kOntoSurface,
    kInPlaneKeepingPlaces,
    kInPlane,
    kDrawingKinds
};
// The red, green and blue bytes of a color
constexpr uint32_t kColorMask = 0xFFFFFF;
constexpr uint32_t kMeasuresWithLimits = 0x80000000;
// The largest atlas of letters
constexpr int kLettersSize = 4096;
// The most triangles in a batch drawn in two passes, so that looking for overlaps in it stays cheap
constexpr size_t kTwoPassTriangles = 64;
// The stencil's bits for whose model shows at each pixel, and whether a shape drawn once per pixel has drawn there
constexpr uint32_t kOwnerBits = 0x7F;
constexpr uint32_t kDrawnOnce = 0x80;
// The kinds of colors a texture's texels can hold
constexpr uint32_t kSolidColors = 1;
constexpr uint32_t kSeeThroughColors = 2;
constexpr uint32_t kClearColors = 4;
// What tells a texture with a palette from another in a corner's texture, its page, color depth and palette place
constexpr uint32_t kLayerTexture = 0x7FFF019F;
// The most steps a float division tells a sprite's texel of for certain, by the 2.5 ULP that GLSL allows it
// https://registry.khronos.org/OpenGL/specs/gl/GLSLangSpec.4.60.html#range-and-precision
constexpr int kToldByFloats = 838860;
constexpr size_t kSurfaceWords = sizeof(renderer::Surface) / sizeof(uint32_t);
constexpr size_t kSharedPlaneWords = 5;
constexpr size_t kSharedPlaneBytes = kSharedPlaneWords * sizeof(uint32_t);
// The PS1 skips a triangle this wide or this tall or more
constexpr int kSkippedWidth = 1024, kSkippedHeight = 512;
// A texture word's page as a number, from its place
constexpr uint32_t kTexturePageBits = kPageColumnBits | 1u << kPageRowShift;
constexpr uint32_t kDepth15BitPage = kDepth15Bit << kDepthShift;
constexpr uint32_t color_depth(uint32_t texture)
{
    return (texture >> kDepthShift) & kDepthBits;
}
// The palette's place in a texture word's high half, in steps of 16 pixels across and single lines down
constexpr uint32_t kPaletteShift = 16, kPaletteColumnBits = 0x3F, kPaletteRowShift = 22, kPaletteRowBits = 0x1FF;
constexpr int kPaletteColumnWidth = 16;
// The page and palette, below the layer in a vertex's texture word
constexpr uint32_t kPageAndPalette = 0xFFFF;
// The pipelines' blends follow the opaque one in the order of the PS1's semi-transparency modes
constexpr int blend_of(int mode)
{
    return kAverage + mode;
}
// The rectangle of a drawn shape takes in the pixels its edges only touch
constexpr int kEdgePixels = 2;
// The staging buffer's copies start at a multiple of this many bytes
constexpr size_t kStagingAlignment = 4;
// A text line's size is in 16ths of a pixel and its stretch in 256ths of the font's width
constexpr int kSizeSteps = 16;
constexpr float kStretchSteps = 256.0f;
// A letter's key holds its stretch, size, weight and character from the lowest bits up
constexpr int kStretchBits = 16, kSizeKeyBits = 23;
constexpr int kLargestStretch = (1 << kStretchBits) - 1;
constexpr uint64_t kLargestSizeKey = (uint64_t(1) << kSizeKeyBits) - 1;
constexpr int kSizeKeyShift = kStretchBits;
constexpr int kWeightShift = kSizeKeyShift + kSizeKeyBits;
constexpr int kCharacterShift = kWeightShift + 1;
constexpr int kWeightMask = 1;
// A text line gives its characters 16 bits each, two to a word
constexpr uint32_t kCharacterBits = 16, kCharacterMask = 0xFFFF;
// The middle of a texel, where a pixel of a letter at its own size samples
constexpr float kTexelMiddle = 0.5f;
// Beyond any coordinate, to start looking for a line's smallest and largest
constexpr float kBeyondFrame = 1e30f;
// Distances start at 1, as the vertex shader keeps them
constexpr float kNearestDistance = 1.0f;
// The words of a shape's measures for drawing it onto a surface, which its box's triangles follow with 9 words each,
// and the most triangles drawing the box takes, 6 sides of up to 5 corners each once they are cut off in front of the
// camera
constexpr size_t kSurfaceMeasureWords = 28;
constexpr size_t kSurfaceTriangleWords = 9;
constexpr size_t kSurfaceBoxTriangles = 18;

// A point as its place on the screen times its distance, and its distance, so what is straight in the 3D stays
// straight
struct Point {
    float x, y, z;
};

Point along(Point from, Point by, float amount)
{
    return {from.x + by.x * amount, from.y + by.y * amount, from.z + by.z * amount};
}

Point cross(Point a, Point b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

float dot(Point a, Point b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// The part of a triangle (x, y and depth of each corner) within the unit square of x and y; its corner count
size_t within_unit_square(const float* triangle, std::array<Point, 7>& piece)
{
    size_t count = 3;
    for (size_t k = 0; k < 3; ++k) {
        piece[k] = {triangle[3 * k], triangle[3 * k + 1], triangle[3 * k + 2]};
    }
    for (int side = 0; side < 4 && count != 0; ++side) {
        auto inside = [side](const Point& point) {
            const float at = side < 2 ? point.x : point.y;
            return side % 2 == 0 ? at : 1 - at;
        };
        std::array<Point, 7> cut;
        size_t kept = 0;
        for (size_t k = 0; k < count; ++k) {
            const Point from = piece[k], to = piece[(k + 1) % count];
            const float here = inside(from), there = inside(to);
            if (here >= 0) {
                cut[kept++] = from;
            }
            if ((here >= 0) != (there >= 0)) {
                cut[kept++] = along(from, along(to, from, -1), here / (here - there));
            }
        }
        std::copy_n(cut.begin(), kept, piece.begin());
        count = kept;
    }
    return count;
}

struct DrawSettings {
    uint32_t texel_filter;
    uint32_t scale;        // a 320 x 240 frame's pixels per PS1 pixel, across | down << 16
    uint32_t read_offset;  // the corner of the render target a 15-bit shape reads, in PS1 pixels (x | y << 16)
    uint32_t set_mask;
    uint32_t decal_steps;  // a decal's corners count as nearer by its step for the depth test
    uint32_t blend;          // the batch's blend, since the smooth fog fades shapes that add or take away light
    uint32_t fog_map_shift;  // the map's scale, for the smooth fog
    uint32_t drawing_order;  // kNoDrawingOrder and the others
    uint32_t fog_levels[4];  // a uvec4 in the shaders, so it must start at a multiple of 16 bytes
    uint32_t fog_color;
    uint32_t fog_strengths_low;  // steps 0-3, a byte each
    uint32_t fog_strengths_high; // steps 4-7
    uint32_t fog_game_limit;
    uint32_t fog_far_limit;
    uint32_t full_resolution_texels;  // 1 when 15-bit textures are read at the read target's own resolution
    uint32_t run_table;               // where the table of the run the shader follows back starts, in words
    uint32_t texture_scrolls[3 * renderer::kScrolledStrips];
    uint32_t strip_layers[renderer::kScrolledStrips];
    // The corner of the render target drawn into, in PS1 pixels (x | y << 16), and its pixels per PS1 pixel as a
    // fraction in lowest terms (pixels | PS1 pixels << 16)
    uint32_t target_offset;
    uint32_t target_scale_x, target_scale_y;
    uint32_t read_scale_x, read_scale_y;  // the same for the render target a 15-bit shape reads
};
static_assert(sizeof(DrawSettings) <= 128, "the smallest room for push constants a graphics card may have");

float least_of(float first, float second, float third)
{
    return std::min(first, std::min(second, third));
}
float most_of(float first, float second, float third)
{
    return std::max(first, std::max(second, third));
}
uint32_t first_texel(float start)
{
    return uint32_t(std::clamp(int(std::floor(start)), 0, 0xFFFE));
}
uint32_t last_texel(float end)
{
    return uint32_t(std::clamp(int(std::ceil(end)) - 1, 0, 0xFFFE));
}
// The tables of runs the shader follows back, one per recording. A run takes at most this many triangles, listed in
// at most kRunCells cells of 8 x 8 PS1 pixels, so its table always fits.
constexpr size_t kRunTableBytes = 4u << 20;
constexpr size_t kRunTriangles = 2048;
constexpr size_t kRunCells = kRunTableBytes / 4 - kRunHeaderWords -
                             (kPlacesWidth >> kRunCellShift) * (kPlacesHeight >> kRunCellShift) -
                               1 - kRunTriangles * kRunTriangleWords;

bool leaves_depths(int depth_test, int blend, bool drawing_order)
{
    return (depth_test == GameRenderer::kDepthTest || depth_test == GameRenderer::kDepthAlways) && blend == kOpaque &&
           !drawing_order;
}

// Whether two triangles (x, y of each corner) cover any pixel in common; touching along an edge doesn't count
bool triangles_overlap(const float* a, const float* b)
{
    const float* triangles[2] = {a, b};
    for (const float* t : triangles) {
        if ((t[2] - t[0]) * (t[5] - t[1]) - (t[4] - t[0]) * (t[3] - t[1]) == 0) {
            return false;  // no area, no pixels
        }
    }
    // Neighbors in a mesh share an edge. They overlap only where the mesh folds over, with both on the same side of
    // it.
    int shared_a[2] = {}, shared_b[2] = {}, shared = 0;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (a[2 * i] == b[2 * j] && a[2 * i + 1] == b[2 * j + 1] && shared < 2) {
                shared_a[shared] = i;
                shared_b[shared++] = j;
            }
        }
    }
    if (shared == 2) {
        const float* const p = a + 2 * shared_a[0];
        const float* const q = a + 2 * shared_a[1];
        auto side = [&](const float* r) { return (q[0] - p[0]) * (r[1] - p[1]) - (q[1] - p[1]) * (r[0] - p[0]); };
        const float side_a = side(a + 2 * (3 - shared_a[0] - shared_a[1]));
        const float side_b = side(b + 2 * (3 - shared_b[0] - shared_b[1]));
        return side_a != 0 && side_b != 0 && (side_a > 0) == (side_b > 0);
    }
    for (const float* t : triangles) {
        for (int edge = 0; edge < 3; ++edge) {
            const int next = (edge + 1) % 3;
            const float across_x = -(t[2 * next + 1] - t[2 * edge + 1]), across_y = t[2 * next] - t[2 * edge];
            float low[2] = {1e30f, 1e30f}, high[2] = {-1e30f, -1e30f};
            for (int side = 0; side < 2; ++side) {
                for (int k = 0; k < 3; ++k) {
                    const float along = triangles[side][2 * k] * across_x + triangles[side][2 * k + 1] * across_y;
                    low[side] = std::min(low[side], along);
                    high[side] = std::max(high[side], along);
                }
            }
            if (high[0] <= low[1] || high[1] <= low[0]) {
                return false;
            }
        }
    }
    return true;
}

uint32_t to_rgba8(uint16_t pixel)
{
    auto widen = [](uint32_t five) { return (five << 3) | (five >> 2); };
    return widen(pixel & 31) | (widen((pixel >> 5) & 31) << 8) | (widen((pixel >> 10) & 31) << 16) |
           ((pixel & 0x8000) ? 0xFF000000u : 0u);
}

uint16_t from_rgba8(uint32_t color)
{
    return uint16_t(((color & 0xFF) >> 3) | (((color >> 8) & 0xFF) >> 3) << 5 | (((color >> 16) & 0xFF) >> 3) << 10 |
                    ((color >> 24) > 127 ? 0x8000 : 0));
}

// The corner of a texture word's page, in PS1 pixels
int page_x(uint32_t texture)
{
    return int(texture & kPageColumnBits) * kPageColumnWidth;
}

int page_y(uint32_t texture)
{
    return int((texture >> kPageRowShift) & 1) * kTexturePageSize;
}

// Where a texture's page lies, 256 texels each way at its color depth
GameRenderer::Rect page_area(uint32_t texture)
{
    const uint32_t depth = color_depth(texture);
    return {page_x(texture), page_y(texture), depth == kDepth4Bit ? 64 : depth == kDepth8Bit ? 128 : 256,
            kTexturePageSize};
}

// A palette starts at a multiple of 16 pixels
GameRenderer::Rect palette_area(uint32_t texture)
{
    return {int((texture >> kPaletteShift) & kPaletteColumnBits) * kPaletteColumnWidth,
            int((texture >> kPaletteRowShift) & kPaletteRowBits), color_depth(texture) == kDepth4Bit ? 16 : 256, 1};
}

// A page's layer of texel numbers, the pages at 4 bits a texel and then at 8, and the texture word of one
uint32_t numbers_layer(uint32_t texture)
{
    return (texture & kTexturePageBits) + color_depth(texture) * kTexturePages;
}

uint32_t numbers_texture(uint32_t layer)
{
    return layer % kTexturePages | (layer / kTexturePages) << kDepthShift;
}

// Whether an area that may go on from the left edge of the game's places past their right one touches another
bool reaches(const GameRenderer::Rect& around, const GameRenderer::Rect& area)
{
    return !intersect(around, area).empty() ||
           !intersect({around.x - kPlacesWidth, around.y, around.width, around.height}, area).empty();
}

// The colors of the part of a loaded area that lies inside the game's places, each made from a pixel by `color`.
// `area` becomes that part.
template <typename Pixel, typename Color>
GameTextures::Colors colors_inside(GameRenderer::Rect& area, const Pixel* pixels, Color color)
{
    const GameRenderer::Rect whole = area;
    area = intersect(whole, kPlaces);
    auto colors = std::make_shared<std::vector<uint32_t>>(size_t(area.width) * size_t(area.height));
    uint32_t* out = colors->data();
    for (int y = 0; y < area.height; ++y) {
        const Pixel* const row = pixels + size_t(area.y - whole.y + y) * size_t(whole.width) + (area.x - whole.x);
        out = std::transform(row, row + area.width, out, color);
    }
    return colors;
}

// A scale as asked for, up to the largest frame the graphics card takes
int allowed_scale(const VulkanDevice& device, int scale, int frame_size)
{
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(device.physical_device(), &properties);
    return std::clamp(scale, 1, std::clamp(int(properties.limits.maxImageDimension2D) / frame_size, 1, kLargestScale));
}

}  // namespace

// ---- Setting up ------------------------------------------------------------------------------------------------

namespace {

// The fragment shaders from kDrawFragment on have a plain form too
enum DrawingShader {
    kDrawVertex,
    kRunVertex,
    kRunFragment,
    kWaveFragment,
    kTextureLayer,
    kDrawFragment,
    kSolidFragment,
    kOrderFragment,
    kBehindFragment,
    kSurfaceFragment,
    kDepthsFragment,
    kPlaneFragment,
    kPlaneDepthsFragment,
    kPlanePlacesFragment,
    kDrawingShaders
};

// Each kind of drawing's fragment shader, when it draws more than depths
constexpr int kKindFragments[kDrawingKinds] = {kDrawFragment, kSolidFragment, kOrderFragment, kBehindFragment,
                                               kSurfaceFragment, kPlanePlacesFragment, kPlaneFragment};

constexpr VkDynamicState kBatchStates[] = {VK_DYNAMIC_STATE_VIEWPORT,
                                           VK_DYNAMIC_STATE_SCISSOR,
                                           VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE,
                                           VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE,
                                           VK_DYNAMIC_STATE_DEPTH_COMPARE_OP,
                                           VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE,
                                           VK_DYNAMIC_STATE_STENCIL_OP,
                                           VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK,
                                           VK_DYNAMIC_STATE_STENCIL_WRITE_MASK,
                                           VK_DYNAMIC_STATE_STENCIL_REFERENCE};

// `plain` picks the form for batches with none of the rarer shapes
std::span<const uint32_t> drawing_shader(int shader, bool plain, bool float_depths)
{
    switch (shader) {
    case kDrawVertex:
        return shaders::game_draw_vertex();
    case kRunVertex:
        return shaders::game_draw_vertex_run();
    case kRunFragment:
        return shaders::game_draw_fragment_run();
    case kWaveFragment:
        return shaders::game_draw_fragment_wave();
    case kTextureLayer:
        return shaders::texture_layer();
    case kDrawFragment:
        return shaders::game_draw_fragment(plain);
    case kSolidFragment:
        return shaders::game_draw_fragment_solid(plain);
    case kOrderFragment:
        return float_depths ? shaders::game_draw_fragment_order(plain)
                            : shaders::game_draw_fragment_order_by_card(plain);
    case kBehindFragment:
        return shaders::game_draw_fragment_behind(plain);
    case kSurfaceFragment:
        return shaders::game_draw_fragment_surface(plain);
    case kDepthsFragment:
        return shaders::game_draw_fragment_depths(plain);
    case kPlaneFragment:
        return shaders::game_draw_fragment_plane(plain);
    case kPlaneDepthsFragment:
        return shaders::game_draw_fragment_plane_depths(plain);
    case kPlanePlacesFragment:
        return shaders::game_draw_fragment_plane_places(plain);
    }
    return {};
}

// How a blend, depths only or letters draw into the frame and, with 2 targets, the places beside it
struct Blending {
    Blending(int blend, uint32_t targets);
    Blending(const Blending&) = delete;
    Blending& operator=(const Blending&) = delete;

    VkPipelineColorBlendAttachmentState attachments[2]{};
    VkPipelineColorBlendStateCreateInfo info{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
};

Blending::Blending(int blend, uint32_t targets)
{
    // The PS1's semi-transparency, with B what is there and F the new color, averages (B/2 + F/2), adds (B + F),
    // subtracts (B - F) or adds a quarter (B + F/4). The mask bit (alpha) is replaced.
    VkPipelineColorBlendAttachmentState& color = attachments[0];
    if (blend != kDepthOnly) {
        color.colorWriteMask = kEveryChannel;
    }
    color.blendEnable = blend != kOpaque && blend != kDepthOnly;
    color.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    color.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    color.alphaBlendOp = VK_BLEND_OP_ADD;
    color.colorBlendOp = blend == kSubtract ? VK_BLEND_OP_REVERSE_SUBTRACT : VK_BLEND_OP_ADD;
    color.srcColorBlendFactor =
        (blend == kAverage || blend == kAddQuarter) ? VK_BLEND_FACTOR_CONSTANT_COLOR : VK_BLEND_FACTOR_ONE;
    color.dstColorBlendFactor = blend == kAverage ? VK_BLEND_FACTOR_CONSTANT_COLOR : VK_BLEND_FACTOR_ONE;
    if (blend == kCoverage) {
        // A letter's color goes over what is there by how much of each pixel it covers; the mask bit stays. The
        // shader hands in the color times its share.
        color.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
        color.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        color.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    }
    attachments[1].colorWriteMask = blend == kOpaque ? VK_COLOR_COMPONENT_R_BIT : 0;
    info.attachmentCount = targets;
    info.pAttachments = attachments;
    // A half as 128 / 255 and a quarter as 64 / 255, which 8 bits hold exactly,
    // so no card makes its own of 0.5 and 0.25
    std::fill_n(info.blendConstants, 4, (blend == kAddQuarter ? 64.0f : 128.0f) / 255.0f);
}

// What the drawing pipelines share. Its create infos point at each other, so it stays where it was made.
struct DrawingPipelines {
    DrawingPipelines(VulkanDevice& device, const VkPipelineVertexInputStateCreateInfo& corners,
                     VkPipelineLayout layout, bool float_depths, bool cut_colors, VkFormat depth_format,
                     bool has_stencil);
    ~DrawingPipelines();
    DrawingPipelines(const DrawingPipelines&) = delete;
    DrawingPipelines& operator=(const DrawingPipelines&) = delete;

    bool make_batch_pipelines(VkPipeline (&pipelines)[16][7]);
    bool make_wave_pipeline(VkPipeline& pipeline);
    bool make_run_pipelines(VkPipeline (&pipelines)[2]);
    // The compute pipeline that makes texture layers
    bool make_layer_pipeline(VkPipelineLayout layout, VkPipeline& pipeline) const;

    bool make_shader(std::span<const uint32_t> code, VkShaderModule& module) const;
    // The frame, then with `places` the places beside it
    PassFormats pass(bool depths, bool places) const;
    bool make(VkGraphicsPipelineCreateInfo from, const Blending& blending, const PassFormats& formats,
              VkPipeline& pipeline);

    VulkanDevice& device;
    const VkFormat depth_format;
    const bool has_stencil;
    VkShaderModule modules[kDrawingShaders] = {}, plain_modules[kDrawingShaders] = {};
    bool loaded = true;
    // Whether colors are cut off is a constant of the fragment shaders, so no pixel tests it
    const uint32_t cut_colors;
    const VkSpecializationMapEntry cut_entry{0, 0, sizeof(cut_colors)};
    const VkSpecializationInfo cut{1, &cut_entry, sizeof(cut_colors), &cut_colors};
    VkPipelineShaderStageCreateInfo stages[2]{};
    const PlainPipelineState plain;
    // The depth test is set per batch, with nearer as a larger depth (1 / distance)
    VkPipelineDepthStencilStateCreateInfo depth{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineDynamicStateCreateInfo dynamic{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    VkPipelineRenderingCreateInfo rendering{};
    VkGraphicsPipelineCreateInfo info{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
};

DrawingPipelines::DrawingPipelines(VulkanDevice& device, const VkPipelineVertexInputStateCreateInfo& corners,
                                   VkPipelineLayout layout, bool float_depths, bool cut_colors, VkFormat depth_format,
                                   bool has_stencil)
    : device(device), depth_format(depth_format), has_stencil(has_stencil), cut_colors(cut_colors ? 1 : 0)
{
    for (int shader = 0; shader < kDrawingShaders && loaded; ++shader) {
        loaded = make_shader(drawing_shader(shader, false, float_depths), modules[shader]) &&
                 (shader < kDrawFragment ||
                  make_shader(drawing_shader(shader, true, float_depths), plain_modules[shader]));
    }
    fill_shader_stages(modules, stages);
    stages[1].pSpecializationInfo = &cut;
    depth.depthCompareOp = VK_COMPARE_OP_GREATER_OR_EQUAL;
    dynamic.dynamicStateCount = uint32_t(std::size(kBatchStates));
    dynamic.pDynamicStates = kBatchStates;
    plain.connect(info, stages);
    info.pVertexInputState = &corners;
    info.pDepthStencilState = &depth;
    info.pDynamicState = &dynamic;
    info.layout = layout;
}

DrawingPipelines::~DrawingPipelines()
{
    for (int shader = 0; shader < kDrawingShaders; ++shader) {
        vkDestroyShaderModule(device.device(), modules[shader], nullptr);
        vkDestroyShaderModule(device.device(), plain_modules[shader], nullptr);
    }
}

bool DrawingPipelines::make_batch_pipelines(VkPipeline (&pipelines)[16][7])
{
    for (int set = 0; set < int(std::size(pipelines)); ++set) {
        // The last two sets are the common kind's again, for a pass without depths
        const bool depths = set < 2 * kDrawingKinds;
        const int kind = depths ? set % kDrawingKinds : kCommon;
        const VkShaderModule* const fragments =
            (depths ? set < kDrawingKinds : set == 2 * kDrawingKinds) ? modules : plain_modules;
        const bool in_plane = kind == kInPlane || kind == kInPlaneKeepingPlaces;
        const PassFormats formats = pass(depths, kind == kSolidKeepingPlaces || kind == kInPlaneKeepingPlaces);
        // A shape drawn onto a surface comes with the place of its measures, as a run's triangles come with their
        // numbers, and is only blended. One in a shared plane comes with its plane's place.
        stages[0].module = modules[kind == kOntoSurface || in_plane ? kRunVertex : kDrawVertex];
        for (int blend = kOpaque; blend <= (kind == kOntoSurface ? kAddQuarter : kCoverage); ++blend) {
            if ((in_plane && blend != kOpaque && blend != kDepthOnly) || (!depths && blend == kDepthOnly)) {
                continue;
            }
            const int fragment = blend != kDepthOnly ? kKindFragments[kind]
                                 : in_plane          ? kPlaneDepthsFragment
                                                     : kDepthsFragment;
            stages[1].module = fragments[fragment];
            if (!make(info, Blending(blend, formats.color_count), formats, pipelines[set][blend])) {
                return false;
            }
        }
    }
    return true;
}

bool DrawingPipelines::make_wave_pipeline(VkPipeline& pipeline)
{
    stages[0].module = modules[kDrawVertex];
    stages[1].module = modules[kWaveFragment];
    VkGraphicsPipelineCreateInfo wave = info;
    wave.pDepthStencilState = nullptr;
    wave.pDynamicState = &plain.dynamic;
    return make(wave, Blending(kOpaque, 1), pass(false, false), pipeline);
}

bool DrawingPipelines::make_run_pipelines(VkPipeline (&pipelines)[2])
{
    stages[0].module = modules[kRunVertex];
    stages[1].module = modules[kRunFragment];
    const Blending opaque(kOpaque, 1);
    return make(info, opaque, pass(true, false), pipelines[0]) && make(info, opaque, pass(false, false), pipelines[1]);
}

bool DrawingPipelines::make_shader(std::span<const uint32_t> code, VkShaderModule& module) const
{
    return make_shader_modules(device.device(), std::span(&code, 1), &module);
}

PassFormats DrawingPipelines::pass(bool depths, bool places) const
{
    PassFormats formats{places ? 2u : 1u, {VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R16_UINT}};
    if (depths) {
        formats.depth = depth_format;
        formats.stencil = has_stencil;
    }
    return formats;
}

bool DrawingPipelines::make_layer_pipeline(VkPipelineLayout layout, VkPipeline& pipeline) const
{
    VkComputePipelineCreateInfo layer{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
    layer.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    layer.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    layer.stage.module = modules[kTextureLayer];
    layer.stage.pName = "main";
    layer.layout = layout;
    return vkCreateComputePipelines(device.device(), device.pipeline_cache(), 1, &layer, nullptr, &pipeline) ==
           VK_SUCCESS;
}

bool DrawingPipelines::make(VkGraphicsPipelineCreateInfo from, const Blending& blending, const PassFormats& formats,
                            VkPipeline& pipeline)
{
    from.pColorBlendState = &blending.info;
    device.set_pipeline_pass(from, formats, rendering);
    return vkCreateGraphicsPipelines(device.device(), device.pipeline_cache(), 1, &from, nullptr, &pipeline) ==
           VK_SUCCESS;
}

}  // namespace

bool GameRenderer::make_pipelines(std::string& error)
{
    if (run_pipelines_[0]) {
        return true;
    }
    if (!make_show_pipeline(*device_, read_set_layout_, shaders::show_fragment_copy(), VK_FORMAT_R8G8B8A8_UNORM,
                            shrink_layout_, shrink_pipeline_, error)) {
        return false;
    }
    const VkVertexInputBindingDescription binding{0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX};
    const VkVertexInputAttributeDescription attributes[] = {
        {0, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, x)},
        {1, 0, VK_FORMAT_R8G8B8A8_UNORM, offsetof(Vertex, color)},
        {2, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, u)},
        {3, 0, VK_FORMAT_R32_UINT, offsetof(Vertex, texture)},
        {4, 0, VK_FORMAT_R32_UINT, offsetof(Vertex, flags)},
        {5, 0, VK_FORMAT_R32_SFLOAT, offsetof(Vertex, depth)},
        {6, 0, VK_FORMAT_R32_SFLOAT, offsetof(Vertex, distance)},
        {7, 0, VK_FORMAT_R32_UINT, offsetof(Vertex, table_place)},
        {9, 0, VK_FORMAT_R32_UINT, offsetof(Vertex, texture_measures)},
        {8, 0, VK_FORMAT_R32_UINT, offsetof(Vertex, run_triangle)},
        {10, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(Vertex, least_u)},
    };
    VkPipelineVertexInputStateCreateInfo corners{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    corners.vertexBindingDescriptionCount = 1;
    corners.pVertexBindingDescriptions = &binding;
    corners.vertexAttributeDescriptionCount = uint32_t(std::size(attributes));
    corners.pVertexAttributeDescriptions = attributes;
    DrawingPipelines drawing(*device_, corners, pipeline_layout_, float_depths(), cut_colors_, depth_format_,
                             has_stencil_);
    if (!drawing.loaded) {
        error = "Could not load the drawing shaders";
        return false;
    }
    // The run pipelines last, since the first of them says all are made
    if (!drawing.make_layer_pipeline(layer_layout_, layer_pipeline_) || !drawing.make_batch_pipelines(pipelines_) ||
        !drawing.make_wave_pipeline(wave_pipeline_) || !drawing.make_run_pipelines(run_pipelines_)) {
        error = "Could not create the drawing pipelines";
        return false;
    }
    return true;
}

bool GameRenderer::init(VulkanDevice& device, int scale_x, int scale_y, std::string& error)
{
    device_ = &device;
    scale_x_ = allowed_scale(device, scale_x, kFrameWidth);
    scale_y_ = allowed_scale(device, scale_y, kFrameHeight);
    find_most_pixels();
    return make_device_objects(error);
}

bool GameRenderer::make_target_images(OwnTarget* targets, Image& depth, Image& places, int scale_x, int scale_y,
                                      std::string& error)
{
    uint32_t most_width = uint32_t(kFrameWidth * scale_x), most_height = uint32_t(kFrameHeight * scale_y);
    bool made = true;
    for (int k = 0; k < kTargets; ++k) {
        OwnTarget& own = targets[k];
        if (own.live || k < kFrames) {
            const uint32_t width = own.live ? uint32_t(own.scale_x.edge(int64_t(own.area.width) * 256)) : most_width;
            const uint32_t height = own.live ? uint32_t(own.scale_y.edge(int64_t(own.area.height) * 256)) : most_height;
            made = made && make_image(*device_, own.image, width, height, kTargetUsage, error);
            if (k < kFrames) {
                most_width = std::max(most_width, width);
                most_height = std::max(most_height, height);
            }
        }
    }
    made = made && make_image(*device_, depth, most_width, most_height, kDepthsUsage, error, depth_format_) &&
           make_image(*device_, places, most_width, most_height, kPlacesUsage, error, VK_FORMAT_R16_UINT);
    if (!made) {
        for (int k = 0; k < kTargets; ++k) {
            drop_image(*device_, targets[k].image);
        }
        drop_image(*device_, depth);
        drop_image(*device_, places);
    }
    return made;
}

bool GameRenderer::make_device_objects(std::string& error)
{
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(device_->physical_device(), &properties);
    choose_depth_format();
    if (!make_buffers_and_images(properties, error) || !make_descriptor_sets(error) || !make_pipeline_layouts(error) ||
        !make_commands(error) || !make_timing_pools(properties, error)) {
        return false;
    }
    start_images();
    return true;
}

// Depths as floats where the card has them (1 / distance keeps its precision far away), else the next best, with a
// stencil if there is one. Shaders read them too.
void GameRenderer::choose_depth_format()
{
    for (VkFormat format : {VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT,
                            VK_FORMAT_X8_D24_UNORM_PACK32, VK_FORMAT_D16_UNORM}) {
        VkFormatProperties format_properties{};
        vkGetPhysicalDeviceFormatProperties(device_->physical_device(), format, &format_properties);
        const VkFormatFeatureFlags needed =
            VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT;
        if ((format_properties.optimalTilingFeatures & needed) == needed) {
            depth_format_ = format;
            has_stencil_ = has_stencil(format);
            return;
        }
    }
}

bool GameRenderer::make_buffers_and_images(const VkPhysicalDeviceProperties& properties, std::string& error)
{
    constexpr VkBufferUsageFlags kStagingUsage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    constexpr VkImageUsageFlags kUploadedUsage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    const VulkanDevice& device = *device_;
    letters_size_ = std::min(kLettersSize, int(properties.limits.maxImageDimension2D));
    return make_target_images(targets_, frame_depth_, frame_places_, scale_x_, scale_y_, error) &&
           make_buffer(device, staging_, kStagingBytes, kStagingUsage, error) &&
           make_buffer(device, vertices_, kVertexBufferBytes, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, error) &&
           make_buffer(device, spare_.staging, kStagingBytes, kStagingUsage, error) &&
           make_buffer(device, spare_.vertices, kVertexBufferBytes, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, error) &&
           make_buffer(device, tables_, kRunTableBytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, error, true) &&
           make_buffer(device, spare_.tables, kRunTableBytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, error, true) &&
           make_image(device, numbers_image_, 256, 256, kUploadedUsage, error, VK_FORMAT_R8_UINT,
                      uint32_t(std::size(numbers_))) &&
           // Whole numbers, which a shader writes and reads exactly
           make_image(device, layers_image_, 256, 256, kUploadedUsage | VK_IMAGE_USAGE_STORAGE_BIT, error,
                      VK_FORMAT_R8G8B8A8_UINT, kLayers) &&
           make_image(device, letters_, uint32_t(letters_size_), uint32_t(letters_size_), kUploadedUsage, error,
                      VK_FORMAT_R8_UNORM);
}

// The drawing's set holds the places and the depths the solid 3D left, the tables, the letter atlas and the texture
// layers. Each recording has one, and a set for making layers, with the pages' numbers, the layers and its tables.
// Each render target a 15-bit shape can read has a set of its own beside them.
bool GameRenderer::make_descriptor_sets(std::string& error)
{
    VkDevice vk = device_->device();
    const VkDescriptorSetLayoutBinding bindings[] = {
        {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
        {2, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
        {3, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
        {4, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
        {5, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr},
    };
    const VkDescriptorSetLayoutBinding layer_bindings[] = {
        {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
        {1, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
        {2, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
    };
    constexpr uint32_t kReadSets = kTargets + 1;
    const VkDescriptorPoolSize pool_sizes[] = {{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 10 + kReadSets},
                                               {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 4},
                                               {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 2}};
    // Shaders read texels one at a time, so no sampler smooths them
    if (!make_sampler(vk, VK_FILTER_NEAREST, VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, sampler_, error) ||
        !make_set_layout(vk, bindings, set_layout_, error) ||
        !make_set_layout(vk, layer_bindings, layer_set_layout_, error) ||
        !make_set_layout(vk, {&kImageBinding, 1}, read_set_layout_, error) ||
        !make_descriptor_pool(vk, pool_sizes, 4 + kReadSets, 0, descriptor_pool_, error)) {
        return false;
    }
    VkDescriptorSetLayout layouts[4 + kReadSets] = {set_layout_, set_layout_, layer_set_layout_, layer_set_layout_};
    std::fill(layouts + 4, std::end(layouts), read_set_layout_);
    VkDescriptorSet sets[4 + kReadSets] = {};
    if (!allocate_descriptor_sets(vk, descriptor_pool_, layouts, sets, error)) {
        return false;
    }
    descriptor_set_ = sets[0];
    spare_.descriptor_set = sets[1];
    layer_set_ = sets[2];
    spare_.layer_set = sets[3];
    for (int k = 0; k < kTargets; ++k) {
        targets_[k].read_set = sets[4 + k];
    }
    read_copy_set_ = sets[4 + kTargets];
    const VkDescriptorImageInfo letters{sampler_, letters_.view, VK_IMAGE_LAYOUT_GENERAL};
    const VkDescriptorImageInfo layers{sampler_, layers_image_.view, VK_IMAGE_LAYOUT_GENERAL};
    const VkDescriptorImageInfo numbers{sampler_, numbers_image_.view, VK_IMAGE_LAYOUT_GENERAL};
    const VkDescriptorImageInfo layers_written{VK_NULL_HANDLE, layers_image_.view, VK_IMAGE_LAYOUT_GENERAL};
    for (int set = 0; set < 4; ++set) {
        const VkDescriptorBufferInfo tables{(set % 2 == 1 ? spare_.tables : tables_).buffer, 0, VK_WHOLE_SIZE};
        struct Written {
            uint32_t binding;
            VkDescriptorType type;
            const VkDescriptorImageInfo* image;
        };
        const Written drawing[] = {{2, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, nullptr},
                                   {3, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, &letters},
                                   {5, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, &layers}};
        const Written making[] = {{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, &numbers},
                                  {1, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, &layers_written},
                                  {2, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, nullptr}};
        const std::span<const Written> written = set < 2 ? std::span<const Written>(drawing) : making;
        VkWriteDescriptorSet writes[3]{};
        for (size_t i = 0; i < written.size(); ++i) {
            writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            writes[i].dstSet = sets[set];
            writes[i].dstBinding = written[i].binding;
            writes[i].descriptorCount = 1;
            writes[i].descriptorType = written[i].type;
            writes[i].pImageInfo = written[i].image;
            writes[i].pBufferInfo = &tables;
        }
        vkUpdateDescriptorSets(vk, uint32_t(written.size()), writes, 0, nullptr);
    }
    write_depth_textures();
    for (const OwnTarget& own : targets_) {
        if (own.image.image) {
            write_read_set(own.read_set, own.image);
        }
    }
    return true;
}

bool GameRenderer::make_pipeline_layouts(std::string& error)
{
    VkDevice vk = device_->device();
    const VkDescriptorSetLayout drawing_layouts[] = {set_layout_, read_set_layout_};
    const VkPushConstantRange drawing_push{VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                                           sizeof(DrawSettings)};
    // The numbers' layer, the layer made and where its palette starts in the tables
    const VkPushConstantRange layer_push{VK_SHADER_STAGE_COMPUTE_BIT, 0, 3 * sizeof(uint32_t)};
    return make_pipeline_layout(vk, drawing_layouts, drawing_push, pipeline_layout_, error) &&
           make_pipeline_layout(vk, {&layer_set_layout_, 1}, layer_push, layer_layout_, error);
}

bool GameRenderer::make_commands(std::string& error)
{
    VkDevice vk = device_->device();
    if (!make_command_pool(vk, device_->queue_family(), command_pool_, error)) {
        return false;
    }
    for (VkCommandBuffer* each : {&commands_, &spare_.commands, &layer_commands_, &spare_.layer_commands}) {
        if (!make_command_buffer(vk, command_pool_, *each, error)) {
            return false;
        }
    }
    return make_fence(vk, 0, fence_, error) && make_fence(vk, 0, spare_.fence, error);
}

bool GameRenderer::make_timing_pools(const VkPhysicalDeviceProperties& properties, std::string& error)
{
    const VulkanDevice& device = *device_;
    uint32_t families = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device.physical_device(), &families, nullptr);
    std::vector<VkQueueFamilyProperties> family(families);
    vkGetPhysicalDeviceQueueFamilyProperties(device.physical_device(), &families, family.data());
    if (device.queue_family() >= families || family[device.queue_family()].timestampValidBits == 0) {
        return true;
    }
    if (!make_timestamp_pool(device.device(), kTimingMarks, timing_pool_, error) ||
        !make_timestamp_pool(device.device(), kTimingMarks, spare_.timing_pool, error)) {
        return false;
    }
    timestamp_period_ = properties.limits.timestampPeriod;
    return true;
}

void GameRenderer::start_images()
{
    begin_commands();
    for (const OwnTarget& own : targets_) {
        if (own.image.image) {
            start_image(own.image);
        }
    }
    for (Image* image : {&letters_, &numbers_image_, &layers_image_}) {
        start_image(*image);
    }
    start_image(frame_depth_, true);
    start_image(frame_places_, false, true);
    full_barrier();
    finish();
}

bool GameRenderer::size_image(Image& image, uint32_t width, uint32_t height, VkImageUsageFlags usage, VkFormat format,
                              VkDescriptorSet read_set)
{
    if (image.width == width && image.height == height) {
        return true;
    }
    Image made;
    std::string error;
    if (!make_image(*device_, made, width, height, usage, error, format)) {
        return false;
    }
    if (image.image) {
        wait_idle();  // the old image may still be in use
        drop_image(*device_, image);
    }
    image = made;
    if (read_set) {
        write_read_set(read_set, image);
    }
    begin_commands();
    start_image(image, format == depth_format_, format == VK_FORMAT_R16_UINT);
    full_barrier();
    return true;
}

void GameRenderer::start_image(const Image& image, bool depths, bool places)
{
    // The images stay in the general layout; color ones start black
    const bool depth = depths;
    VkImageMemoryBarrier2 barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    barrier.srcStageMask = VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT;
    barrier.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    barrier.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
    barrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    barrier.newLayout = VK_IMAGE_LAYOUT_GENERAL;
    barrier.srcQueueFamilyIndex = barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image.image;
    barrier.subresourceRange = {image_aspects(depth_format_, depth), 0, 1, 0, VK_REMAINING_ARRAY_LAYERS};
    device_->barrier(commands_, barrier);
    if (depth) {
        const VkClearDepthStencilValue far{0.0f, 0};
        vkCmdClearDepthStencilImage(commands_, image.image, VK_IMAGE_LAYOUT_GENERAL, &far, 1,
                                    &barrier.subresourceRange);
        return;
    }
    VkClearColorValue black{};
    if (places) {
        black.uint32[0] = renderer::kNoTablePlace;
    }
    vkCmdClearColorImage(commands_, image.image, VK_IMAGE_LAYOUT_GENERAL, &black, 1, &barrier.subresourceRange);
}

bool GameRenderer::set_scale(int scale_x, int scale_y, std::string& error)
{
    if (elsewhere()) {
        bool changed = false;
        thread_->post([&] { changed = set_scale(scale_x, scale_y, error); });
        thread_->wait();
        return changed;
    }
    scale_x = allowed_scale(*device_, scale_x, kFrameWidth);
    scale_y = allowed_scale(*device_, scale_y, kFrameHeight);
    if (scale_x == scale_x_ && scale_y == scale_y_) {
        return true;
    }
    wait_idle();
    // The new images are made before the old ones go, so that a card without room for them keeps drawing as before
    OwnTarget remade[kTargets];
    Image depth, places;
    for (int k = 0; k < kTargets; ++k) {
        OwnTarget& now = remade[k];
        const OwnTarget& old = targets_[k];
        now.area = old.area;
        now.live = old.live;
        now.overlaid = old.overlaid;
        now.used = old.used;
        now.read_set = old.read_set;
        now.scale_x = {old.scale_x.pixels / scale_x_ * scale_x, old.scale_x.per};
        now.scale_y = {old.scale_y.pixels / scale_y_ * scale_y, old.scale_y.per};
    }
    if (!make_target_images(remade, depth, places, scale_x, scale_y, error)) {
        return false;
    }
    begin_commands();
    for (const OwnTarget& now : remade) {
        if (now.image.image) {
            start_image(now.image);
        }
    }
    start_image(depth, true);
    start_image(places, false, true);
    full_barrier();
    // Each pixel of a frame or a copy comes over as it is, so nothing drawn is blurred
    for (int k = 0; k < kTargets; ++k) {
        if (targets_[k].live) {
            const Image& from = targets_[k].image;
            const Image& to = remade[k].image;
            VkImageBlit whole{};
            whole.srcSubresource = whole.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            whole.srcOffsets[1] = {int32_t(from.width), int32_t(from.height), 1};
            whole.dstOffsets[1] = {int32_t(to.width), int32_t(to.height), 1};
            vkCmdBlitImage(commands_, from.image, VK_IMAGE_LAYOUT_GENERAL, to.image, VK_IMAGE_LAYOUT_GENERAL, 1, &whole,
                           VK_FILTER_NEAREST);
        }
    }
    full_barrier();
    wait_idle();
    for (int k = 0; k < kTargets; ++k) {
        drop_image(*device_, targets_[k].image);
        targets_[k] = remade[k];
        if (targets_[k].image.image) {
            write_read_set(targets_[k].read_set, targets_[k].image);
        }
    }
    for (Image* image : {&frame_depth_, &frame_places_, &kept_, &read_copy_}) {
        drop_image(*device_, *image);
    }
    frame_depth_ = depth;
    frame_places_ = places;
    scale_x_ = scale_x;
    scale_y_ = scale_y;
    find_most_pixels();
    write_depth_textures();
    forget_copies_and_letters();
    return true;
}

void GameRenderer::forget_copies_and_letters()
{
    depths_read_only_ = false;
    kept_area_ = {};
    read_copy_of_ = -1;
    read_copy_fresh_ = false;
    read_ = 0;
    frame_read_run_ = false;
    run_triangles_.clear();
    follows_run_ = false;
    clear_run();
    start_letters_over();
}

void GameRenderer::drop_device_objects()
{
    VkDevice vk = device_->device();
    vkDeviceWaitIdle(vk);
    destroy_pipelines();
    vkDestroyPipelineLayout(vk, pipeline_layout_, nullptr);
    vkDestroyPipelineLayout(vk, layer_layout_, nullptr);
    vkDestroyDescriptorPool(vk, descriptor_pool_, nullptr);
    vkDestroyDescriptorSetLayout(vk, set_layout_, nullptr);
    vkDestroyDescriptorSetLayout(vk, read_set_layout_, nullptr);
    vkDestroyDescriptorSetLayout(vk, layer_set_layout_, nullptr);
    vkDestroySampler(vk, sampler_, nullptr);
    vkDestroyFence(vk, fence_, nullptr);
    vkDestroyFence(vk, spare_.fence, nullptr);
    vkDestroyQueryPool(vk, timing_pool_, nullptr);
    vkDestroyQueryPool(vk, spare_.timing_pool, nullptr);
    vkDestroyCommandPool(vk, command_pool_, nullptr);
    for (Image* image :
         {&kept_, &read_copy_, &letters_, &frame_depth_, &frame_places_, &numbers_image_, &layers_image_}) {
        drop_image(*device_, *image);
    }
    for (OwnTarget& own : targets_) {
        drop_image(*device_, own.image);
        own.read_set = VK_NULL_HANDLE;
    }
    for (MappedBuffer* buffer :
         {&staging_, &vertices_, &tables_, &spare_.staging, &spare_.vertices, &spare_.tables}) {
        drop_buffer(*device_, *buffer);
    }
    pipeline_layout_ = layer_layout_ = VK_NULL_HANDLE;
    descriptor_pool_ = VK_NULL_HANDLE;
    set_layout_ = read_set_layout_ = layer_set_layout_ = VK_NULL_HANDLE;
    descriptor_set_ = layer_set_ = read_copy_set_ = VK_NULL_HANDLE;
    sampler_ = VK_NULL_HANDLE;
    fence_ = VK_NULL_HANDLE;
    timing_pool_ = VK_NULL_HANDLE;
    timestamp_period_ = 0;
    command_pool_ = VK_NULL_HANDLE;
    commands_ = layer_commands_ = VK_NULL_HANDLE;
    spare_ = {};
    recording_ = sent_ = false;
}

void GameRenderer::shutdown()
{
    if (!device_) {
        return;
    }
    drop_device_objects();
    textures_ = {};
    game_thread_textures_ = {};
    layers_.assign(kLayers, {});
    layer_of_.clear();
    std::fill(std::begin(numbers_), std::end(numbers_), PageNumbers{});
    drawn_cover_ = {};
    drawn_layers_.clear();
    for (OwnTarget& own : targets_) {
        own = {};
    }
    forget_copies_and_letters();
    carried_.clear();
    device_ = nullptr;
}

void GameRenderer::carry_pixels(const Image& image, std::vector<uint8_t>& pixels, bool onto_card)
{
    const size_t size = size_t(image.width) * image.height * 4;
    MappedBuffer buffer;
    std::string error;
    if (!make_buffer(*device_, buffer, size,
                     onto_card ? VK_BUFFER_USAGE_TRANSFER_SRC_BIT : VK_BUFFER_USAGE_TRANSFER_DST_BIT, error)) {
        SDL_Log("What the game drew isn't carried over: %s", error.c_str());
        return;
    }
    pixels.resize(size);
    VkBufferImageCopy whole{};
    whole.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    whole.imageExtent = {image.width, image.height, 1};
    begin_commands();
    full_barrier();
    if (onto_card) {
        std::memcpy(buffer.mapped, pixels.data(), size);
        vkCmdCopyBufferToImage(commands_, buffer.buffer, image.image, VK_IMAGE_LAYOUT_GENERAL, 1, &whole);
    } else {
        vkCmdCopyImageToBuffer(commands_, image.image, VK_IMAGE_LAYOUT_GENERAL, buffer.buffer, 1, &whole);
    }
    full_barrier();
    wait_idle();
    if (!onto_card) {
        std::memcpy(pixels.data(), buffer.mapped, size);
    }
    drop_buffer(*device_, buffer);
}

void GameRenderer::leave_device()
{
    wait_idle();
    carried_.clear();
    const auto carry = [&](Image& image) {
        carried_.push_back({&image, image.width, image.height});
        // A lost device gives nothing back
        if (!device_->lost()) {
            carry_pixels(image, carried_.back().pixels, false);
        }
    };
    for (OwnTarget& own : targets_) {
        if (own.live) {
            carry(own.image);
        }
    }
    if (!kept_area_.empty()) {
        carry(kept_);
    }
    carried_pipelines_ = run_pipelines_[0] != VK_NULL_HANDLE;
    drop_device_objects();
}

bool GameRenderer::enter_device(std::string& error)
{
    if (!make_device_objects(error) || (carried_pipelines_ && !make_pipelines(error))) {
        return false;
    }
    const Rect kept_area = kept_area_;
    forget_copies_and_letters();
    for (Carried& carried : carried_) {
        Image& image = *carried.image;
        if (&image == &kept_ && size_image(kept_, carried.width, carried.height, kCopied)) {
            kept_area_ = kept_area;
        }
        if (image.width == carried.width && image.height == carried.height && !carried.pixels.empty()) {
            carry_pixels(image, carried.pixels, true);
        }
    }
    carried_ = {};
    // The layers and the pages' numbers are made again from the loaded textures as shapes ask for them
    for (Layer& layer : layers_) {
        layer.stale = true;
    }
    for (PageNumbers& numbers : numbers_) {
        numbers.stale = true;
    }
    return true;
}

// ---- Recording and sending work --------------------------------------------------------------------------------

void GameRenderer::begin_commands()
{
    if (recording_) {
        return;
    }
    wait_for_sent();
    // The layers' commands go to the card first, so making a layer ends no drawing pass
    for (const VkCommandBuffer commands : {layer_commands_, commands_}) {
        begin_recording(commands);
    }
    recording_ = true;
    ++recordings_;
    layers_recorded_ = false;
    scissor_changed_ = true;
    state_known_ = false;
    // Every shape's corners are in the one buffer, so a draw only says where its own start
    const VkDeviceSize start = 0;
    vkCmdBindVertexBuffers(commands_, 0, 1, &vertices_.buffer, &start);
    timing_recorded_ = timing_;
    if (timing_recorded_) {
        vkCmdResetQueryPool(layer_commands_, timing_pool_, 0, kTimingMarks);
        device_->write_timestamp(layer_commands_, timing_pool_, kTimingMarks - 2);
        // The first kind of work counts from here, so what a pass clears as it starts is timed too
        device_->write_timestamp(commands_, timing_pool_, 0);
        timing_kinds_.clear();
    }
    // After whatever was sent before, which the card may still be working on
    full_barrier(layer_commands_);
    full_barrier();
}

void GameRenderer::mark_time(TimedKind kind)
{
    if (!timing_recorded_) {
        return;
    }
    ++times_.count[kind];
    if (timing_kinds_.empty()) {
        timing_kinds_.push_back(uint8_t(kind));
    } else if (timing_kinds_.back() != kind && timing_kinds_.size() + 3 < kTimingMarks) {
        device_->write_timestamp(commands_, timing_pool_, uint32_t(timing_kinds_.size()));
        timing_kinds_.push_back(uint8_t(kind));
    }
}

void GameRenderer::read_times()
{
    uint64_t layers[2];
    if (timing_recorded_ && layers_timed_ &&
        vkGetQueryPoolResults(device_->device(), timing_pool_, kTimingMarks - 2, 2, sizeof(layers), layers,
                              sizeof(uint64_t), VK_QUERY_RESULT_64_BIT) == VK_SUCCESS) {
        times_.milliseconds[kTimedLayers] += double(layers[1] - layers[0]) * timestamp_period_ / 1e6;
    }
    if (timing_recorded_ && !timing_kinds_.empty()) {
        const uint32_t count = uint32_t(timing_kinds_.size()) + 1;
        std::vector<uint64_t> ticks(count);
        if (vkGetQueryPoolResults(device_->device(), timing_pool_, 0, count, count * sizeof(uint64_t), ticks.data(),
                                  sizeof(uint64_t), VK_QUERY_RESULT_64_BIT) == VK_SUCCESS) {
            for (uint32_t i = 0; i + 1 < count; ++i) {
                times_.milliseconds[timing_kinds_[i]] += double(ticks[i + 1] - ticks[i]) * timestamp_period_ / 1e6;
            }
        }
    }
    timing_kinds_.clear();
    timing_recorded_ = false;
    layers_timed_ = false;
}

GameRenderer::CardTimes GameRenderer::take_times()
{
    std::lock_guard lock(finished_times_mutex_);
    const CardTimes taken = finished_times_;
    finished_times_ = {};
    return taken;
}

void GameRenderer::add_window_time(uint64_t ticks)
{
    std::lock_guard lock(finished_times_mutex_);
    finished_times_.milliseconds[kTimedWindow] += double(ticks) * timestamp_period_ / 1e6;
    ++finished_times_.count[kTimedWindow];
}

void GameRenderer::set_timing(bool on)
{
    if (elsewhere()) {
        thread_->post([this, on] { set_timing(on); });
        return;
    }
    timing_ = on && can_time();
}

void GameRenderer::set_letter_source(LetterSource source)
{
    if (elsewhere()) {
        thread_->post([this, source = std::move(source)]() mutable { letter_source_ = std::move(source); });
        return;
    }
    letter_source_ = std::move(source);
}

void GameRenderer::set_flat_textures(bool flat)
{
    if (elsewhere()) {
        thread_->post([this, flat] { flat_textures_ = flat; });
        return;
    }
    flat_textures_ = flat;
}

void GameRenderer::set_cut_colors(bool cut)
{
    if (elsewhere()) {
        thread_->post([this, cut] { set_cut_colors(cut); });
        return;
    }
    if (cut == cut_colors_) {
        return;
    }
    cut_colors_ = cut;
    if (!run_pipelines_[0]) {
        return;
    }
    // The pipelines are made again with the new constant, once the card is done with the old ones
    end_drawing();
    wait_idle();
    destroy_pipelines();
    std::string error;
    if (!make_pipelines(error)) {
        SDL_Log("%s", error.c_str());
    }
}

void GameRenderer::destroy_pipelines()
{
    VkDevice vk = device_->device();
    for (auto& set : pipelines_) {
        for (VkPipeline& p : set) {
            vkDestroyPipeline(vk, p, nullptr);
            p = VK_NULL_HANDLE;
        }
    }
    for (VkPipeline* each :
         {&run_pipelines_[0], &run_pipelines_[1], &wave_pipeline_, &shrink_pipeline_, &layer_pipeline_}) {
        vkDestroyPipeline(vk, *each, nullptr);
        *each = VK_NULL_HANDLE;
    }
    vkDestroyPipelineLayout(vk, shrink_layout_, nullptr);
    shrink_layout_ = VK_NULL_HANDLE;
}

template <typename Value>
void GameRenderer::set_display(Value& wanted, Value& shown, Value value)
{
    wanted = value;
    if (elsewhere()) {
        thread_->post([&shown, value] { shown = value; });
    } else {
        shown = value;
    }
}

void GameRenderer::set_display_area(Rect area)
{
    set_display(display_, shown_, area);
}

void GameRenderer::set_display_aspect(float aspect)
{
    set_display(display_aspect_, shown_aspect_, aspect);
}

void GameRenderer::set_narrowing(int of)
{
    if (elsewhere()) {
        thread_->post([this, of] { set_narrowing(of); });
        return;
    }
    narrowing_of_ = std::max(of, 1);
}

void GameRenderer::set_display_enabled(bool enabled)
{
    set_display(display_enabled_, shown_enabled_, enabled);
}

void GameRenderer::full_barrier()
{
    full_barrier(commands_);
}

void GameRenderer::full_barrier(VkCommandBuffer commands)
{
    // Everything before finishes before anything after starts. Simple, and cheap enough for the PS1's workload.
    VkMemoryBarrier2 barrier{VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    barrier.srcStageMask = barrier.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    barrier.srcAccessMask = barrier.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
    device_->barrier(commands, barrier);
}

// ---- The frames and the copies -----------------------------------------------------------------------------------

int GameRenderer::Scale::edge(int64_t at) const
{
    const int64_t scaled = at * pixels, whole = int64_t(256) * per;
    return int(scaled >= 0 ? (scaled + whole - 1) / whole : -(-scaled / whole));
}

GameRenderer::Scale GameRenderer::Scale::lowest() const
{
    const int common = std::gcd(pixels, per);
    return {pixels / common, per / common};
}

float GameRenderer::Scale::on_grid(float place, int frame_pixels) const
{
    const Scale scale = lowest();
    const float steps = float(16 * scale.pixels) * (scale.per == 2 ? 0.5f : 1.0f);
    return std::floor(place * steps + 0.5f) * float(per * frame_pixels / pixels) / 16;
}

int GameRenderer::RenderTarget::edge_x(int x, int fraction) const
{
    return scale_x.edge(int64_t(x - area.x) * 256 + fraction);
}

int GameRenderer::RenderTarget::edge_y(int y, int fraction) const
{
    return scale_y.edge(int64_t(y - area.y) * 256 + fraction);
}

VkViewport GameRenderer::RenderTarget::viewport() const
{
    // The first powers of two that hold all of the game's places from the render target's corner on, with the places
    // in their middle, so the card's arithmetic takes nothing off a corner without perspective
    const int places_x = kPlacesWidth * scale_x.pixels / scale_x.per;
    const int places_y = kPlacesHeight * scale_y.pixels / scale_y.per;
    const int width = int(std::bit_ceil(uint32_t(places_x))), height = int(std::bit_ceil(uint32_t(places_y)));
    return {float((places_x - width) / 2), float((places_y - height) / 2), float(width), float(height), 0, 1};
}

void GameRenderer::clear_area(const Image& image, VkRect2D rect, const VkClearColorValue& color)
{
    if (rect.extent.width == 0 || rect.extent.height == 0) {
        return;
    }
    DrawingPass pass{rect};
    pass.colors[0] = pass_image(image);
    pass.colors[0].load = VK_ATTACHMENT_LOAD_OP_CLEAR;
    pass.colors[0].clear.color = color;
    device_->begin_pass(commands_, pass);
    device_->end_pass(commands_);
}

GameRenderer::RenderTarget GameRenderer::render_target(int number) const
{
    const OwnTarget& own = targets_[number];
    return {own.image.image, own.area,        own.scale_x,      own.scale_y,    own.image.view,
            own.read_set,    own.image.width, own.image.height, own.image.usage};
}

VkRect2D GameRenderer::to_pixels(int target, Rect area) const
{
    const RenderTarget in = render_target(target);
    const int left = in.edge_x(area.x);
    const int top = in.edge_y(area.y);
    const int right = in.edge_x(area.x + area.width);
    const int bottom = in.edge_y(area.y + area.height);
    return {{std::max(left, 0), std::max(top, 0)},
            {uint32_t(std::max(right - std::max(left, 0), 0)), uint32_t(std::max(bottom - std::max(top, 0), 0))}};
}

void GameRenderer::record_transfers(const RenderTarget& from, const RenderTarget& to, std::span<const Transfer> parts)
{
    const bool same_scale = !(from.scale_x < to.scale_x) && !(to.scale_x < from.scale_x) &&
                            !(from.scale_y < to.scale_y) && !(to.scale_y < from.scale_y);
    std::vector<VkImageCopy>& copies = transfer_copies_;
    std::vector<VkImageBlit>& blits = transfer_blits_;
    copies.clear();
    blits.clear();
    for (const Transfer& part : parts) {
        const int from_left = from.edge_x(part.from.x);
        const int from_top = from.edge_y(part.from.y);
        const int from_right = from.edge_x(part.from.x + part.from.width);
        const int from_bottom = from.edge_y(part.from.y + part.from.height);
        const int to_left = to.edge_x(part.to.x);
        const int to_top = to.edge_y(part.to.y);
        const int to_right = to.edge_x(part.to.x + part.to.width);
        const int to_bottom = to.edge_y(part.to.y + part.to.height);
        if (from_right <= from_left || from_bottom <= from_top || to_right <= to_left || to_bottom <= to_top) {
            continue;
        }
        if (same_scale) {
            VkImageCopy copy{};
            copy.srcSubresource = copy.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            copy.srcOffset = {from_left, from_top, 0};
            copy.dstOffset = {to_left, to_top, 0};
            copy.extent = {uint32_t(std::min(from_right - from_left, to_right - to_left)),
                           uint32_t(std::min(from_bottom - from_top, to_bottom - to_top)), 1};
            copies.push_back(copy);
        } else {
            VkImageBlit blit{};
            blit.srcSubresource = blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            blit.srcOffsets[0] = {from_left, from_top, 0};
            blit.srcOffsets[1] = {from_right, from_bottom, 1};
            blit.dstOffsets[0] = {to_left, to_top, 0};
            blit.dstOffsets[1] = {to_right, to_bottom, 1};
            blits.push_back(blit);
        }
    }
    if (!copies.empty()) {
        vkCmdCopyImage(commands_, from.image, VK_IMAGE_LAYOUT_GENERAL, to.image, VK_IMAGE_LAYOUT_GENERAL,
                       uint32_t(copies.size()), copies.data());
    }
    if (blits.empty()) {
        return;
    }
    // Enlarged, each pixel keeps its edges, as on the screen it was drawn for
    if (!(to.scale_x < from.scale_x) && !(to.scale_y < from.scale_y)) {
        vkCmdBlitImage(commands_, from.image, VK_IMAGE_LAYOUT_GENERAL, to.image, VK_IMAGE_LAYOUT_GENERAL,
                       uint32_t(blits.size()), blits.data(), VK_FILTER_NEAREST);
        return;
    }
    // Shrunk, a shader blends the pixels, since each card blends between pixels in its own way
    for (const VkImageBlit& blit : blits) {
        const VkRect2D taken{{blit.srcOffsets[0].x, blit.srcOffsets[0].y},
                             {uint32_t(blit.srcOffsets[1].x - blit.srcOffsets[0].x),
                              uint32_t(blit.srcOffsets[1].y - blit.srcOffsets[0].y)}};
        const VkRect2D put{{blit.dstOffsets[0].x, blit.dstOffsets[0].y},
                           {uint32_t(blit.dstOffsets[1].x - blit.dstOffsets[0].x),
                            uint32_t(blit.dstOffsets[1].y - blit.dstOffsets[0].y)}};
        DrawingPass pass{put};
        pass.colors[0] = {to.view, VK_FORMAT_R8G8B8A8_UNORM, to.image_width, to.image_height, to.usage};
        device_->begin_pass(commands_, pass);
        const VkViewport viewport{float(put.offset.x), float(put.offset.y), float(put.extent.width),
                                  float(put.extent.height), 0, 1};
        vkCmdSetViewport(commands_, 0, 1, &viewport);
        vkCmdSetScissor(commands_, 0, 1, &put);
        vkCmdBindPipeline(commands_, VK_PIPELINE_BIND_POINT_GRAPHICS, shrink_pipeline_);
        state_known_ = false;
        vkCmdBindDescriptorSets(commands_, VK_PIPELINE_BIND_POINT_GRAPHICS, shrink_layout_, 0, 1, &from.read_set, 0,
                                nullptr);
        const ShowSettings settings(put, taken);
        vkCmdPushConstants(commands_, shrink_layout_, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(settings), &settings);
        vkCmdDraw(commands_, 3, 1, 0, 0);
        device_->end_pass(commands_);
    }
}

void GameRenderer::use_frame(Rect area, int per_x, int per_y)
{
    if (area.empty() || !kPlaces.holds(area)) {
        return;
    }
    const Scale scale_x{scale_x_, std::max(per_x, 1)}, scale_y{scale_y_, std::max(per_y, 1)};
    drop_hidden_copies();
    // A new frame's passes have no depths until its 3D begins
    has_depths_ = solid_part_;
    ++targets_used_;
    for (int k = 0; k < kFrames; ++k) {
        const OwnTarget& frame = targets_[k];
        if (frame.live && !frame.overlaid && frame.area == area && frame.scale_x.per == scale_x.per &&
            frame.scale_y.per == scale_y.per) {
            targets_[k].used = targets_used_;
            find_drawn_frame();
            return;
        }
    }
    end_drawing();
    const int k = spare_target(0, kFrames);
    OwnTarget& frame = targets_[k];
    // On the PS1 the frames and the textures share one memory, so what an earlier frame left outside the new one
    // stays there until something is loaded over it. It goes on as a copy.
    if (frame.live && textures_.has_drawn(k) && !area.holds(frame.area)) {
        const int left = spare_target(kFrames, kTargets);
        OwnTarget& kept = targets_[left];
        wait_idle();  // both images may still be in use
        textures_.forget_drawn(left);
        std::swap(frame.image, kept.image);
        kept.area = frame.area;
        kept.scale_x = frame.scale_x;
        kept.scale_y = frame.scale_y;
        kept.live = true;
        kept.used = frame.used;
        write_read_set(kept.read_set, kept.image);
        if (frame.image.image) {
            write_read_set(frame.read_set, frame.image);
        }
        textures_.renumber_drawn(k, left);
        frame.live = false;
        find_most_pixels();
        if (read_copy_of_ == k) {
            read_copy_of_ = -1;
        }
    }
    // And what the game drew in the frame's area before stays in it. The frame whose image this one takes goes
    // through the read copy.
    textures_.on_top(area, on_top_);
    bool shown[kTargets] = {};
    for (const int top : on_top_) {
        if (top >= 0) {
            shown[top] = true;
        }
    }
    RenderTarget own_before = render_target(k);
    if (shown[k]) {
        copy_frame_to_read(k);
        own_before = own_before.with(read_copy_, read_copy_set_);
        shown[k] = read_copy_of_ == k;
    }
    read_copy_fresh_ = false;
    const uint32_t width = uint32_t(scale_x.edge(int64_t(area.width) * 256));
    const uint32_t height = uint32_t(scale_y.edge(int64_t(area.height) * 256));
    const uint32_t most_width = std::max(width, frame_depth_.width), most_height = std::max(height, frame_depth_.height);
    const VkImage depths_before = frame_depth_.image;
    if (!size_image(frame.image, width, height, kTargetUsage, VK_FORMAT_R8G8B8A8_UNORM, frame.read_set) ||
        !size_image(frame_depth_, most_width, most_height, kDepthsUsage, depth_format_) ||
        !size_image(frame_places_, most_width, most_height, kPlacesUsage, VK_FORMAT_R16_UINT)) {
        return;
    }
    if (frame_depth_.image != depths_before) {
        write_depth_textures();
        depths_read_only_ = false;
    }
    textures_.forget_drawn(k);
    frame.area = area;
    frame.scale_x = scale_x;
    frame.scale_y = scale_y;
    frame.live = true;
    frame.used = targets_used_;
    find_most_pixels();
    begin_commands();
    full_barrier();
    mark_time(kTimedCopies);
    clear_area(frame.image, {{0, 0}, {width, height}}, {});
    full_barrier();
    for (int from = 0; from < kTargets; ++from) {
        if (shown[from]) {
            const RenderTarget before = from == k ? own_before : render_target(from);
            const Rect part = intersect(before.area, area);
            const Transfer carried{part, part};
            record_transfers(before, render_target(k), {&carried, 1});
        }
    }
    full_barrier();
    drawn_over_frames(area, k);
    find_drawn_frame();
}

void GameRenderer::find_most_pixels()
{
    most_pixels_x_ = scale_x_;
    most_pixels_y_ = scale_y_;
    for (int k = 0; k < kFrames; ++k) {
        if (targets_[k].live) {
            most_pixels_x_ = std::max(most_pixels_x_, targets_[k].scale_x.lowest().pixels);
            most_pixels_y_ = std::max(most_pixels_y_, targets_[k].scale_y.lowest().pixels);
        }
    }
}

void GameRenderer::drawn_over_frames(Rect area, int target)
{
    textures_.drawn(area, target);
    targets_[target].overlaid = false;
    for (int k = 0; k < kFrames; ++k) {
        if (k != target && !intersect(targets_[k].area, area).empty()) {
            targets_[k].overlaid = true;
        }
    }
}

void GameRenderer::drop_hidden_copies()
{
    if (drawn_swept_ == textures_.drawn_changes()) {
        return;
    }
    for (int k = kFrames; k < kTargets; ++k) {
        if (targets_[k].live && !textures_.drawn_shows(k)) {
            end_drawing();
            wait_idle();  // its image may still be in use
            textures_.forget_drawn(k);
            drop_image(*device_, targets_[k].image);
            targets_[k].live = false;
            if (read_ == k) {
                read_ = 0;
            }
        }
    }
    drawn_swept_ = textures_.drawn_changes();
}

int GameRenderer::spare_target(int first, int end) const
{
    int spare = first;
    for (int other = first + 1; other < end; ++other) {
        const bool shows = targets_[spare].live && textures_.has_drawn(spare);
        const bool other_shows = targets_[other].live && textures_.has_drawn(other);
        if (shows && (!other_shows || targets_[other].used < targets_[spare].used)) {
            spare = other;
        }
    }
    return spare;
}

int GameRenderer::frame_for(Rect area) const
{
    int found = -1;
    bool found_holds = false;
    for (int k = 0; k < kFrames; ++k) {
        if (!targets_[k].live || intersect(targets_[k].area, area).empty()) {
            continue;
        }
        const bool holds = targets_[k].area.holds(area);
        if (found < 0 || (holds && !found_holds) ||
            (holds == found_holds && targets_[k].used > targets_[found].used)) {
            found = k;
            found_holds = holds;
        }
    }
    return found;
}

void GameRenderer::find_drawn_frame()
{
    const Rect drawing = intersect(drawing_area(), kPlaces);
    // An empty drawing area still lies in the frame its corner does, for a clear that ignores it
    const Rect corner{std::clamp(area_left_, 0, kPlacesWidth - 1), std::clamp(area_top_, 0, kPlacesHeight - 1), 1, 1};
    drawn_frame_ = frame_for(drawing.empty() ? corner : drawing);
    drawn_cover_ = {};
}

void GameRenderer::close_pass()
{
    if (drawing_) {
        device_->end_pass(commands_);
        drawing_ = false;
    }
}

void GameRenderer::write_depth_textures()
{
    const VkDescriptorImageInfo images[2] = {{sampler_, frame_places_.view, VK_IMAGE_LAYOUT_GENERAL},
                                             {sampler_, frame_depth_.depths, depths_read_layout()}};
    for (VkDescriptorSet set : {descriptor_set_, spare_.descriptor_set}) {
        write_set_image(device_->device(), set, 1, images[0]);
        write_set_image(device_->device(), set, 4, images[1]);
    }
}

void GameRenderer::write_read_set(VkDescriptorSet set, const Image& image)
{
    write_set_image(device_->device(), set, 0, {sampler_, image.view, VK_IMAGE_LAYOUT_GENERAL});
}

GameRenderer::ShownFrame GameRenderer::shown_frame() const
{
    const Rect shown = intersect(shown_, kPlaces);
    const int frame = frame_for(shown);
    if (frame < 0) {
        return {targets_[0].image.image, targets_[0].image.view};
    }
    const VkRect2D pixels = to_pixels(frame, shown);
    return {targets_[frame].image.image, targets_[frame].image.view, pixels.offset.x, pixels.offset.y,
            int(pixels.extent.width), int(pixels.extent.height)};
}

void GameRenderer::begin_drawing()
{
    begin_commands();
    const Rect drawing = intersect(drawing_area(), kPlaces);
    const Rect corner{std::clamp(area_left_, 0, kPlacesWidth - 1), std::clamp(area_top_, 0, kPlacesHeight - 1), 1, 1};
    const int target = drawn_frame_;
    const bool has_places = (solid_part_ && keeps_places_) || places_from_start_;
    if (drawing_ && (target != target_ || reading_depths_ != pass_reads_depths_ || has_depths_ != pass_has_depths_ ||
                     has_places != pass_has_places_)) {
        close_pass();
    }
    if (target < 0) {
        return;
    }
    const Rect bounds = targets_[target].area;
    Rect area = intersect(drawing, bounds);
    const Rect coming = target == coming_3d_frame_ ? intersect(coming_3d_, bounds) : Rect{};
    for (const Rect& more : {pass_extra_, coming}) {
        if (more.width > 0 && more.height > 0) {
            const int left = std::min(area.x, more.x), top = std::min(area.y, more.y);
            const int right = std::max(area.x + area.width, more.x + more.width);
            const int bottom = std::max(area.y + area.height, more.y + more.height);
            area = intersect({left, top, right - left, bottom - top}, bounds);
        }
    }
    if (pass_clears_3d_.width > 0) {
        area = intersect(pass_clears_3d_, bounds);
    }
    if (area.width <= 0 || area.height <= 0) {
        area = intersect(corner, bounds);
        if (area.width <= 0) {
            area = {bounds.x, bounds.y, 1, 1};
        }
    }
    // A drawing area reaching past the pass starts a new one
    if (drawing_ && (area.x < pass_area_.x || area.y < pass_area_.y ||
                     area.x + area.width > pass_area_.x + pass_area_.width ||
                     area.y + area.height > pass_area_.y + pass_area_.height)) {
        close_pass();
    }
    const RenderTarget into = render_target(target);
    if (!drawing_) {
        if (target != target_) {
            full_barrier();  // its shapes may read the frame drawn into before
        }
        target_ = target;
        pass_area_ = area;
        pass_reads_depths_ = reading_depths_;
        pass_has_depths_ = has_depths_;
        const VkImageLayout depth_layout = reading_depths_ ? depths_read_layout() : VK_IMAGE_LAYOUT_GENERAL;
        if (has_depths_ && depths_read_only_ != reading_depths_) {
            VkImageMemoryBarrier2 barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
            barrier.srcStageMask = barrier.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
            barrier.srcAccessMask = barrier.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
            barrier.oldLayout = depths_read_only_ ? depths_read_layout() : VK_IMAGE_LAYOUT_GENERAL;
            barrier.newLayout = depth_layout;
            barrier.srcQueueFamilyIndex = barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.image = frame_depth_.image;
            barrier.subresourceRange = {image_aspects(depth_format_, true), 0, 1, 0, 1};
            device_->barrier(commands_, barrier);
            depths_read_only_ = reading_depths_;
        }
        DrawingPass pass{to_pixels(target, pass_area_), has_places ? 2u : 1u};
        pass.colors[0] = pass_image(targets_[target].image);
        pass.colors[1] = pass_image(frame_places_);
        pass.has_depth = has_depths_;
        pass.depth = pass_image(frame_depth_);
        pass.depth.layout = depth_layout;
        // Depths that are only read aren't stored again; the stencil's marks still change
        if (reading_depths_) {
            pass.depth.store = VK_ATTACHMENT_STORE_OP_NONE;
        }
        // A pass that covers just the coming 3D clears for it
        const bool clears_coming = !coming.empty() && area == coming && has_depths_ && !reading_depths_;
        if (pass_clears_3d_.width > 0 || clears_coming) {
            // Every pixel far, with no solid shape's place
            pass.depth.load = pass.colors[1].load = VK_ATTACHMENT_LOAD_OP_CLEAR;
            pass.depth.clear.depthStencil = {0.0f, 0};
            pass.colors[1].clear.color.uint32[0] = renderer::kNoTablePlace;
        }
        if (clears_coming) {
            coming_3d_ = {};
            coming_3d_cleared_ = true;
        }
        if (pass_clear_ && area == pass_extra_) {
            pass.colors[0].load = VK_ATTACHMENT_LOAD_OP_CLEAR;
            pass.colors[0].clear.color = *pass_clear_;
            pass_clear_ = nullptr;
        }
        pass_has_places_ = has_places;
        device_->begin_pass(commands_, pass);
        // Positions stay in PS1 pixels as the game places its frames, laid onto the frame drawn into
        const VkViewport viewport = into.viewport();
        vkCmdSetViewport(commands_, 0, 1, &viewport);
        vkCmdBindDescriptorSets(commands_, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_layout_, 0, 1, &descriptor_set_, 0,
                                nullptr);
        bound_read_ = -1;
        drawing_ = true;
        scissor_changed_ = true;
    }
    if (scissor_changed_) {
        // Only the drawing area may be drawn into. Its edges fall where a shape's would, so a pixel is drawn when
        // its corner lies inside.
        const Image& image = targets_[target].image;
        const int x0 = std::max(0, into.edge_x(area_left_, area_trim_left_));
        const int x1 = std::min(into.edge_x(area_right_ + 1, -area_trim_right_), int(image.width));
        const int y0 = std::max(0, into.edge_y(area_top_));
        const int y1 = std::min(into.edge_y(area_bottom_ + 1), int(image.height));
        const VkRect2D scissor{{x0, y0}, {uint32_t(std::max(0, x1 - x0)), uint32_t(std::max(0, y1 - y0))}};
        vkCmdSetScissor(commands_, 0, 1, &scissor);
        scissor_changed_ = false;
    }
}

void GameRenderer::cover(Rect area)
{
    pass_extra_ = area;
    begin_drawing();
    pass_extra_ = {};
}

void GameRenderer::end_drawing()
{
    draw_batch();
    close_pass();
}

void GameRenderer::draw_batch()
{
    if (batch_vertex_count_ == 0) {
        return;
    }
    // A frame's passes have no depths until its 3D begins or a shape needs them
    if (batch_.depth_test != kNoDepthTest || batch_.once || batch_.behind_3d || batch_.on_surface) {
        has_depths_ = true;
    }
    // A pass either leaves depths or lets shapes read them
    if (leaves_depths(batch_.depth_test, batch_.blend, batch_.drawing_order)) {
        reading_depths_ = false;
    } else if (batch_.on_surface || tests_own_depths(batch_)) {
        reading_depths_ = true;
    }
    begin_drawing();
    if (!drawing_) {
        batch_vertex_count_ = 0;  // no frame to draw into
        batch_plain_ = true;
        batch_has_decal_ = false;
        batch_bounds_.clear();
        batch_triangles_.clear();
        return;
    }
    if (batch_.follows_run) {
        write_run_table();
    }
    draw_batch_pass(batch_);
    if (two_passes_) {
        draw_batch_pass(second_pass_);
    }
    vertices_used_ += batch_vertex_count_ * sizeof(Vertex);
    batch_vertex_count_ = 0;
    batch_plain_ = true;
    batch_has_decal_ = false;
    batch_bounds_.clear();
    batch_triangles_.clear();
}

void GameRenderer::draw_batch_pass(const Batch& batch)
{
    // See-through shapes leave no depth of their own, or overlapping ones would hide each other and flicker
    const bool keeps_depth = leaves_depths(batch.depth_test, batch.blend, batch.drawing_order);
    // A decal, solid or see-through, also shows where it lies less than its step behind what is drawn, as the PS1
    // draws it that much later
    const bool tolerant = batch.depth_test == kDepthTest || batch.depth_test == kDepthTestOnly;
    // Only a batch with a decal draws its depths apart, so the depth kept is never a decal's nearer one
    const bool depths_first = keeps_depth && tolerant && batch_has_decal_;
    bind_read(read_);
    mark_time(solid_part_                                                  ? kTimed3dSolid
              : batch.depth_test != kNoDepthTest || batch.drawing_order ? kTimed3dSeeThrough
                                                                           : kTimed2d);
    const DrawState colors = colors_state(batch, keeps_depth, depths_first, batch_plain_);
    const uint32_t first = uint32_t(vertices_used_ / sizeof(Vertex)), count = uint32_t(batch_vertex_count_);
    if (depths_first) {
        // The depths go first, then the colors. Each pixel then shows the last of the batch's shapes at the nearest
        // depth drawn there, or a decal within its step of it, as drawing them one at a time would.
        DrawState depths = colors;
        depths.pipeline = pipelines_for(batch, batch_plain_)[kDepthOnly];
        depths.writes_depth = true;
        depths.tests_stencil = false;
        set_state(depths);
        push_settings(batch, false);
        vkCmdDraw(commands_, count, 1, first, 0);
    }
    set_state(colors);
    push_settings(batch, tolerant);
    vkCmdDraw(commands_, count, 1, first, 0);
    // The shadow of a caster that can be stood on also lands on the other such casters marked above it
    if (has_stencil_ && batch.on_surface && batch.owner != 0 && batch.owner < renderer::kTakesNoShadow) {
        uint64_t drawn = 0;
        for (size_t i = 0; i < surface_count_; ++i) {
            const uint32_t caster = surface_boxes_[i].surface.caster;
            if (caster > batch.owner && caster < renderer::kTakesNoShadow && !(drawn >> caster & 1)) {
                drawn |= uint64_t(1) << caster;
                DrawState onto = colors;
                onto.stencil_compare = VK_COMPARE_OP_EQUAL;
                onto.stencil_reference = caster;
                set_state(onto);
                vkCmdDraw(commands_, count, 1, first, 0);
            }
        }
    }
}

VkPipeline* GameRenderer::pipelines_for(const Batch& batch, bool plain)
{
    const int kind = batch.in_plane        ? (keeps_places_ ? kInPlaneKeepingPlaces : kInPlane)
                     : solid_part_         ? (keeps_places_ ? kSolidKeepingPlaces : kCommon)
                     : batch.on_surface    ? kOntoSurface
                     : batch.behind_3d     ? kBehind3D
                     : batch.drawing_order ? kInDrawingOrder
                                           : kCommon;
    return pipelines_[pass_has_depths_ ? kind + (plain ? kDrawingKinds : 0) : 2 * kDrawingKinds + (plain ? 1 : 0)];
}

bool GameRenderer::use_longer_strips(uint32_t texture)
{
    const Rect page = page_area(texture);
    bool any = false;
    for (int strip = 0; strip < renderer::kScrolledStrips; ++strip) {
        const uint32_t place = texture_scrolls_[3 * strip], size = texture_scrolls_[3 * strip + 1];
        const uint32_t source = texture_scrolls_[3 * strip + 2];
        const Rect window{int(place & 1023), int(place >> 16), int(size & 1023), int(size >> 10 & 1023)};
        if (intersect(window, page).empty()) {
            continue;
        }
        any = true;
        // The rows of the longer strip the window can show. One whose rows go round keeps to its own, another
        // starts up to a row further down for the part of a row the frame adds.
        const bool round = (size >> 31) != 0;
        const Rect longer{int(source & 1023), round ? int((size >> 20) & 511) : int(source >> 16) / 64, window.width,
                          round ? window.height : window.height + 1};
        uint32_t lies = 0;
        if (!page.holds(longer)) {
            const uint32_t other =
                uint32_t(longer.x / kPageColumnWidth) | uint32_t(longer.y / kTexturePageSize) << kPageRowShift;
            const uint32_t other_texture = (texture & kLayerTexture & ~kTexturePageBits) | other;
            if (page_area(other_texture).holds(longer)) {
                lies = kStripOnOtherPage | other << kStripPageShift | texture_layer(other_texture);
            } else {
                static bool reported = false;
                if (!reported) {
                    reported = true;
                    SDL_Log("A scrolled strip of texture at (%d, %d) comes from more than one texture page, so it "
                            "moves only with the game's frames",
                            window.x, window.y);
                }
                lies = kStripOnTwoPages;
            }
        }
        if (lies != strip_layers_[strip]) {
            draw_batch();  // where the longer strips lie is part of a batch's settings
            strip_layers_[strip] = lies;
        }
    }
    return any;
}

GameRenderer::DrawState GameRenderer::colors_state(const Batch& batch, bool keeps_depth, bool depths_first,
                                                   bool plain)
{
    // The stencil keeps whose model shows at each pixel, and whether a shape drawn once per pixel has drawn there.
    // A shadow doesn't draw where its own caster shows, and one drawn onto a surface only where the owner takes
    // shadows, which for a caster that can be stood on means where the marks lie below its own.
    const bool marks_owner = has_stencil_ && keeps_depth;
    const bool spares_owners = has_stencil_ && batch.on_surface;
    const bool spares_owner = has_stencil_ && batch.depth_test == kDepthTestOnly && batch.owner != 0;
    const bool once = has_stencil_ && batch.once && !marks_owner && !spares_owner && !spares_owners;
    const bool stood_on = spares_owners && batch.owner != 0 && batch.owner < renderer::kTakesNoShadow;
    return {batch.follows_run ? run_pipelines_[pass_has_depths_ ? 0 : 1] : pipelines_for(batch, plain)[batch.blend],
            (batch.depth_test != kNoDepthTest && !tests_own_depths(batch)) || batch.behind_3d,
            // A shape drawn onto a surface is drawn as the far sides of the box around it, which matter only where
            // something solid lies in front of them
            batch.on_surface                                       ? VK_COMPARE_OP_LESS_OR_EQUAL
            : batch.depth_test == kDepthAlways && !batch.behind_3d ? VK_COMPARE_OP_ALWAYS
                                                                   : VK_COMPARE_OP_GREATER_OR_EQUAL,
            keeps_depth && !depths_first,
            marks_owner || spares_owner || spares_owners || once,
            marks_owner     ? VK_COMPARE_OP_ALWAYS
            : stood_on      ? VK_COMPARE_OP_GREATER
            : spares_owners ? VK_COMPARE_OP_EQUAL
                            : VK_COMPARE_OP_NOT_EQUAL,
            once ? kDrawnOnce : spares_owners && !stood_on ? renderer::kTakesNoShadow : kOwnerBits,
            marks_owner ? kOwnerBits | kDrawnOnce : once ? kDrawnOnce : 0u,
            once ? kDrawnOnce : spares_owners && !stood_on ? 0 : batch.owner};
}

void GameRenderer::set_state(const DrawState& state)
{
    const DrawState* const before = state_known_ ? &state_set_ : nullptr;
    if (!before || state.pipeline != before->pipeline) {
        vkCmdBindPipeline(commands_, VK_PIPELINE_BIND_POINT_GRAPHICS, state.pipeline);
    }
    if (!before || state.tests_depth != before->tests_depth) {
        vkCmdSetDepthTestEnable(commands_, state.tests_depth);
    }
    if (!before || state.depth_compare != before->depth_compare) {
        vkCmdSetDepthCompareOp(commands_, state.depth_compare);
    }
    if (!before || state.writes_depth != before->writes_depth) {
        vkCmdSetDepthWriteEnable(commands_, state.writes_depth);
    }
    if (!before || state.tests_stencil != before->tests_stencil) {
        vkCmdSetStencilTestEnable(commands_, state.tests_stencil);
    }
    if (!before || state.stencil_compare != before->stencil_compare) {
        vkCmdSetStencilOp(commands_, VK_STENCIL_FACE_FRONT_AND_BACK, VK_STENCIL_OP_KEEP, VK_STENCIL_OP_REPLACE,
                          VK_STENCIL_OP_KEEP, state.stencil_compare);
    }
    if (!before || state.stencil_compare_mask != before->stencil_compare_mask) {
        vkCmdSetStencilCompareMask(commands_, VK_STENCIL_FACE_FRONT_AND_BACK, state.stencil_compare_mask);
    }
    if (!before || state.stencil_write_mask != before->stencil_write_mask) {
        vkCmdSetStencilWriteMask(commands_, VK_STENCIL_FACE_FRONT_AND_BACK, state.stencil_write_mask);
    }
    if (!before || state.stencil_reference != before->stencil_reference) {
        vkCmdSetStencilReference(commands_, VK_STENCIL_FACE_FRONT_AND_BACK, state.stencil_reference);
    }
    state_set_ = state;
    state_known_ = true;
}

void GameRenderer::read_from(int target)
{
    if (target != read_) {
        draw_batch();  // the render target read is part of a batch's settings
        read_ = target;
    }
}

void GameRenderer::bind_read(int target)
{
    // A batch without 15-bit shapes reads none, and the frame drawn into can't be given to read
    const int bound = target == target_ ? target_ ^ 1 : target;
    if (bound != bound_read_) {
        vkCmdBindDescriptorSets(commands_, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_layout_, 1, 1,
                                bound == kReadCopy ? &read_copy_set_ : &targets_[bound].read_set, 0, nullptr);
        bound_read_ = bound;
    }
}

void GameRenderer::push_settings(const Batch& batch, bool decal_steps)
{
    uint32_t words[32];
    fill_settings(batch, decal_steps, words);
    vkCmdPushConstants(commands_, pipeline_layout_, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                       sizeof(DrawSettings), words);
}

void GameRenderer::fill_settings(const Batch& batch, bool decal_steps, uint32_t* words) const
{
    auto fraction = [](Scale scale) {
        const Scale lowest = scale.lowest();
        return uint32_t(lowest.pixels) | uint32_t(lowest.per) << 16;
    };
    auto corner = [](const Rect& area) { return uint32_t(area.x) | uint32_t(area.y) << 16; };
    const OwnTarget& target = targets_[target_];
    const OwnTarget& read = targets_[read_ == kReadCopy ? read_copy_of_ : read_];
    DrawSettings settings{batch.texel_filter,
                          uint32_t(scale_x_) | uint32_t(scale_y_) << 16,
                          corner(read.area),
                          set_mask_ ? 1u : 0u,
                          decal_steps ? 1u : 0u,
                          uint32_t(batch.blend),
                          fog_map_shift_,
                          batch.behind_3d                                             ? kSkyBehind3D
                          : !batch.drawing_order || batch.depth_test == kDepthAlways ? kNoDrawingOrder
                          : batch.depth_test == kNoDepthTest                          ? kDrawingOrder
                                                                                      : kDrawingOrderAndDepth,
                          {fog_levels_[0], fog_levels_[1], fog_levels_[2], fog_levels_[3]},
                          fog_color_,
                          fog_strengths_[0],
                          fog_strengths_[1],
                          fog_game_limit_,
                          fog_far_limit_,
                          flat_textures_ ? 0u : 1u,
                          run_table_,
                          {},
                          {},
                          corner(target.area),
                          fraction(target.scale_x),
                          fraction(target.scale_y),
                          fraction(read.scale_x),
                          fraction(read.scale_y)};
    std::copy_n(texture_scrolls_, std::size(texture_scrolls_), settings.texture_scrolls);
    std::copy_n(strip_layers_, std::size(strip_layers_), settings.strip_layers);
    std::memcpy(words, &settings, sizeof(settings));
}

void GameRenderer::finish()
{
    end_drawing();
    if (!recording_) {
        return;
    }
    if (timing_recorded_ && !timing_kinds_.empty()) {
        device_->write_timestamp(commands_, timing_pool_, uint32_t(timing_kinds_.size()));
    }
    layers_timed_ = timing_recorded_ && layers_recorded_;
    if (timing_recorded_) {
        device_->write_timestamp(layer_commands_, timing_pool_, kTimingMarks - 1);
    }
    const VkCommandBuffer in_order[2] = {layer_commands_, commands_};
    for (const VkCommandBuffer commands : in_order) {
        vkEndCommandBuffer(commands);
    }
    device_->submit(in_order, fence_);
    recording_ = false;
    sent_ = true;
    swap_recordings();
    // The set to record into next was sent before the one just sent, so this rarely waits
    wait_for_sent();
    vertices_used_ = 0;
    staging_used_ = 0;
    tables_used_ = 0;
    last_measures_place_ = UINT32_MAX;
    for (SharedPlane& plane : shared_planes_) {
        plane.place = 0;
    }
    std::lock_guard lock(finished_times_mutex_);
    for (int kind = 0; kind < kTimedKinds; ++kind) {
        finished_times_.milliseconds[kind] += times_.milliseconds[kind];
        finished_times_.count[kind] += times_.count[kind];
    }
    times_ = {};
}

void GameRenderer::swap_recordings()
{
    std::swap(commands_, spare_.commands);
    std::swap(layer_commands_, spare_.layer_commands);
    std::swap(layers_timed_, spare_.layers_timed);
    std::swap(fence_, spare_.fence);
    std::swap(staging_, spare_.staging);
    std::swap(vertices_, spare_.vertices);
    std::swap(tables_, spare_.tables);
    std::swap(descriptor_set_, spare_.descriptor_set);
    std::swap(layer_set_, spare_.layer_set);
    std::swap(timing_pool_, spare_.timing_pool);
    std::swap(timing_kinds_, spare_.timing_kinds);
    std::swap(timing_recorded_, spare_.timing_recorded);
    std::swap(sent_, spare_.sent);
}

void GameRenderer::wait_for_sent()
{
    if (sent_) {
        device_->wait_for(fence_);
        vkResetFences(device_->device(), 1, &fence_);
        read_times();
        sent_ = false;
    }
}

void GameRenderer::finish_and_wait()
{
    finish();
    swap_recordings();
    wait_for_sent();
}

void GameRenderer::wait_idle()
{
    finish();
    wait_for_sent();
    swap_recordings();
    wait_for_sent();
    swap_recordings();
}

// ---- The loaded textures and the texture layers ----------------------------------------------------------------

uint16_t GameRenderer::uploaded_pixel(int x, int y) const
{
    return from_rgba8(game_thread_textures_.color(x & (kPlacesWidth - 1), y & (kPlacesHeight - 1)));
}

void GameRenderer::read_area(Rect area, uint32_t* colors, bool with_drawn)
{
    auto read = [&](const Rect& piece, uint32_t* into) {
        if (with_drawn) {
            read_on_top(piece, into);
        } else {
            textures_.read(piece, into);
        }
    };
    const int inside = std::min(area.width, kPlacesWidth - area.x);
    if (inside == area.width) {
        read(area, colors);
        return;
    }
    std::vector<uint32_t> part(size_t(area.width) * size_t(area.height));
    for (const Rect& piece : {Rect{area.x, area.y, inside, area.height}, Rect{0, area.y, area.width - inside, area.height}}) {
        read(piece, part.data());
        for (int y = 0; y < area.height; ++y) {
            std::copy_n(part.data() + size_t(y) * size_t(piece.width), piece.width,
                        colors + size_t(y) * size_t(area.width) + (piece.x == 0 ? inside : 0));
        }
    }
}

void GameRenderer::drew_into(int target, const Rect& drawn)
{
    if (target == read_copy_of_) {
        read_copy_fresh_ = false;
    }
    // A drawing area can reach past its frame, the drawing can't
    const Rect area = intersect(drawn, targets_[target].area);
    for (const uint32_t index : drawn_layers_) {
        Layer& layer = layers_[index];
        layer.stale |= reaches(page_area(layer.texture), area) || reaches(palette_area(layer.texture), area);
    }
    if (!area.empty() && !(target == drawn_frame_ && drawn_cover_.holds(area))) {
        const Rect cover = textures_.drawn(area, target);
        if (target == drawn_frame_) {
            drawn_cover_ = cover;
        }
    }
}

void GameRenderer::loaded(const Rect& area, const Rect& changed)
{
    // The frame drawn into may no longer lie on top there
    if (!intersect(area, drawn_cover_).empty()) {
        drawn_cover_ = {};
    }
    if (changed.empty()) {
        return;
    }
    for (uint32_t page = 0; page < std::size(numbers_); ++page) {
        numbers_[page].stale |= reaches(page_area(numbers_texture(page)), changed);
    }
    for (Layer& layer : layers_) {
        const bool with_palette = color_depth(layer.texture) < kDepth15Bit;
        layer.stale |= reaches(page_area(layer.texture), changed) ||
                       (with_palette && reaches(palette_area(layer.texture), changed));
    }
}

uint32_t GameRenderer::find_layer(uint32_t texture)
{
    const uint32_t key = texture & kLayerTexture;
    uint8_t& recent = recent_layers_[(key * 0x9E3779B1u) >> 24];
    if (layers_[recent].texture != key) {
        const auto known = layer_of_.find(key);
        recent = uint8_t(known != layer_of_.end() ? known->second : new_layer(key));
    }
    return recent;
}

bool GameRenderer::reads_drawn(uint32_t texture, const Vertex& a, const Vertex& b, const Vertex& c)
{
    Layer& layer = layers_[find_layer(texture)];
    if (layer.drawn_seen != textures_.drawn_changes()) {
        layer.drawn_seen = textures_.drawn_changes();
        layer.palette_under_drawn = textures_.drawn_on_top(intersect(palette_area(texture), kPlaces));
        textures_.drawn_on_top(intersect(page_area(texture), kPlaces), &layer.under_drawn);
    }
    return layer.palette_under_drawn ||
           (!layer.under_drawn.empty() &&
            textures_.drawn_on_top(intersect(texels_read(texture, a, b, c), layer.under_drawn)));
}

uint32_t GameRenderer::texture_layer(uint32_t texture, bool from_drawn)
{
    const uint32_t key = texture & kLayerTexture;
    uint32_t index = find_layer(texture);
    if (layers_[index].from_drawn && layers_[index].drawn_made != textures_.drawn_changes()) {
        layers_[index].stale = true;
    }
    if (from_drawn && (layers_[index].stale || !layers_[index].from_drawn)) {
        layers_[index].stale = true;
        finish();  // its colors come from what is drawn up to here
    }
    // A layer is made before all of the recording's drawing, so one its earlier shapes read keeps its colors and
    // the texture's new colors take another
    if (layers_[index].stale && layers_[index].drawn == recordings_ && recording_) {
        forget_drawn_layer(index);
        layers_[index].texture = ~0u;
        index = new_layer(key);
        recent_layers_[(key * 0x9E3779B1u) >> 24] = uint8_t(index);
    }
    if (layers_[index].stale) {
        make_layer(index, from_drawn);
    }
    Layer& layer = layers_[index];
    layer.used = ++layer_asks_;
    layer.drawn = recordings_;
    return index;
}

uint32_t GameRenderer::new_layer(uint32_t key)
{
    // A layer never used, or the one asked for longest ago that this recording's shapes don't read
    auto free = [&](const Layer& layer) { return !(layer.drawn == recordings_ && recording_); };
    auto longest_ago = layers_.end();
    for (auto layer = layers_.begin(); layer != layers_.end(); ++layer) {
        if (free(*layer) && (longest_ago == layers_.end() || layer->used < longest_ago->used)) {
            longest_ago = layer;
        }
    }
    if (longest_ago == layers_.end()) {
        finish();  // every layer is read by what is recorded, which is sent first
        return new_layer(key);
    }
    const uint32_t index = uint32_t(longest_ago - layers_.begin());
    if (const auto known = layer_of_.find(longest_ago->texture); known != layer_of_.end() && known->second == index) {
        layer_of_.erase(known);
    }
    forget_drawn_layer(index);
    *longest_ago = {};
    longest_ago->texture = key;
    layer_of_[key] = index;
    return index;
}

void GameRenderer::forget_drawn_layer(uint32_t index)
{
    if (layers_[index].from_drawn) {
        layers_[index].from_drawn = false;
        drawn_layers_.erase(std::find(drawn_layers_.begin(), drawn_layers_.end(), index));
    }
}

void GameRenderer::make_layer(uint32_t index, bool from_drawn)
{
    Layer& layer = layers_[index];
    const uint32_t depth = color_depth(layer.texture), page = numbers_layer(layer.texture);
    const int colors = depth == kDepth4Bit ? 16 : 256, texels_a_pixel = depth == kDepth4Bit ? 4 : 2;
    constexpr size_t kPageTexels = size_t(kTexturePageSize) * kTexturePageSize;
    // Begins a layer's commands, after sending the recording when the staging buffer or the tables lack room
    auto begin = [&](size_t staged, size_t tabled) {
        if (staging_used_ + staged > staging_.size || tables_used_ + tabled > tables_.size) {
            finish();
        }
        begin_commands();
        if (timing_recorded_) {
            ++times_.count[kTimedLayers];
        }
        layers_recorded_ = true;
    };
    // Copies the page just staged into one layer of an image
    auto send_page = [&](VkImage image, uint32_t into, size_t size) {
        VkBufferImageCopy region{};
        region.bufferOffset = staging_used_;
        region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, into, 1};
        region.imageExtent = {kTexturePageSize, kTexturePageSize, 1};
        vkCmdCopyBufferToImage(layer_commands_, staging_.buffer, image, VK_IMAGE_LAYOUT_GENERAL, 1, &region);
        full_barrier(layer_commands_);
        staging_used_ += size;
    };
    forget_drawn_layer(index);
    if (depth == kDepth15Bit) {
        // A 15-bit page's layer is the loaded textures' colors as they are
        staging_used_ = (staging_used_ + kStagingAlignment - 1) & ~(kStagingAlignment - 1);
        begin(kPageTexels * 4, 0);
        read_area(page_area(layer.texture), reinterpret_cast<uint32_t*>(staging_.mapped + staging_used_));
        send_page(layers_image_.image, index, kPageTexels * 4);
        layer.kinds = kSolidColors | kSeeThroughColors | kClearColors;
        layer.stale = false;
        return;
    }
    // Reading what the game drew sends the recording, so it comes before this layer's commands
    PageNumbers& numbers = numbers_[page];
    std::vector<uint32_t> pixels;
    if (numbers.stale || from_drawn) {
        const Rect area = page_area(layer.texture);
        pixels.resize(size_t(area.width) * size_t(area.height));
        read_area(area, pixels.data(), from_drawn);
    }
    uint32_t palette[256];
    read_area(palette_area(layer.texture), palette, from_drawn);
    begin(kPageTexels, size_t(colors) * 4);
    if (!pixels.empty()) {
        std::fill(std::begin(numbers.used), std::end(numbers.used), false);
        uint8_t* out = staging_.mapped + staging_used_;
        for (const uint32_t color : pixels) {
            const uint32_t pixel = from_rgba8(color);
            for (int k = 0; k < texels_a_pixel; ++k) {
                const uint8_t number = uint8_t((pixel >> (k * 16 / texels_a_pixel)) & uint32_t(colors - 1));
                numbers.used[number] = true;
                *out++ = number;
            }
        }
        send_page(numbers_image_.image, page, kPageTexels);
        // Numbers from what the game drew hold for this layer only
        numbers.stale = from_drawn;
    }
    layer.kinds = 0;
    for (int number = 0; number < colors; ++number) {
        if (numbers.used[number]) {
            const uint16_t value = from_rgba8(palette[number]);
            layer.kinds |= (value & 0x8000) ? kSeeThroughColors : value != 0 ? kSolidColors : kClearColors;
        }
    }
    // A texture of only clear texels counts as solid, so its shapes take the solid shapes' way and draw nothing
    if (!(layer.kinds & (kSolidColors | kSeeThroughColors))) {
        layer.kinds |= kSolidColors;
    }
    std::memcpy(tables_.mapped + tables_used_, palette, size_t(colors) * 4);
    const uint32_t settings[3] = {page, index, uint32_t(tables_used_ / 4)};
    tables_used_ += size_t(colors) * 4;
    vkCmdBindPipeline(layer_commands_, VK_PIPELINE_BIND_POINT_COMPUTE, layer_pipeline_);
    vkCmdBindDescriptorSets(layer_commands_, VK_PIPELINE_BIND_POINT_COMPUTE, layer_layout_, 0, 1, &layer_set_, 0,
                            nullptr);
    vkCmdPushConstants(layer_commands_, layer_layout_, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(settings), settings);
    // 8 x 8 texels to a group
    vkCmdDispatch(layer_commands_, 32, 32, 1);
    full_barrier(layer_commands_);
    layer.stale = false;
    if (from_drawn) {
        layer.from_drawn = true;
        layer.drawn_made = textures_.drawn_changes();
        drawn_layers_.push_back(index);
    }
}

// ---- Shapes that read drawn textures ---------------------------------------------------------------------------

GameRenderer::Rect GameRenderer::texels_read(uint32_t texture, const Vertex& a, const Vertex& b, const Vertex& c,
                                             bool and_next)
{
    const float least_u = least_of(a.u, b.u, c.u), most_u = most_of(a.u, b.u, c.u);
    const float least_v = least_of(a.v, b.v, c.v), most_v = most_of(a.v, b.v, c.v);
    // A shape's coordinates end where the texel after its last begins. They wrap at 256, so a shape reaching past
    // either end reads across the whole page that way.
    const int next = and_next ? 0 : 1;
    int left = int(std::floor(least_u)), right = std::max(left, int(std::ceil(most_u)) - next);
    int top = int(std::floor(least_v)), bottom = std::max(top, int(std::ceil(most_v)) - next);
    if (left < 0 || right > 255) {
        left = 0;
        right = 255;
    }
    if (top < 0 || bottom > 255) {
        top = 0;
        bottom = 255;
    }
    const Rect page = page_area(texture);
    const int texels_a_pixel = 256 / page.width;
    left /= texels_a_pixel;
    right /= texels_a_pixel;
    return intersect(page, {page.x + left, page.y + top, right - left + 1, bottom - top + 1});
}

void GameRenderer::read_frame_drawn(uint32_t texture, const Vertex* corners, bool followable, bool blended,
                                    size_t cells)
{
    // Each of the shapes in a row that read their own frame still sees what those before it drew, as on the PS1.
    // Where the shader doesn't follow that back, a later shape takes a new copy.
    if (frame_read_run_ && follows_run_ && followable) {
        if (run_shapes_.size() < kRunTriangles && run_cell_total_ + cells <= kRunCells &&
            !((blended || run_blends_) && draws_over_run(corners))) {
            return;
        }
    } else if (frame_read_run_) {
        // A shape that meets one drawn after the copy only along an edge reads nothing it drew, since at the
        // screen's scale that edge is thinner than a PS1 pixel
        const Rect page = page_area(texture);
        float texels[6];
        for (int i = 0; i < 3; ++i) {
            texels[2 * i] = float(page.x) + corners[i].u;
            texels[2 * i + 1] = float(page.y) + corners[i].v;
        }
        const float left = least_of(texels[0], texels[2], texels[4]);
        const float right = most_of(texels[0], texels[2], texels[4]);
        const float top = least_of(texels[1], texels[3], texels[5]);
        const float bottom = most_of(texels[1], texels[3], texels[5]);
        bool overlaps = false;
        for (const auto& drawn : run_triangles_) {
            if (most_of(drawn[0], drawn[2], drawn[4]) < left || least_of(drawn[0], drawn[2], drawn[4]) > right ||
                most_of(drawn[1], drawn[3], drawn[5]) < top || least_of(drawn[1], drawn[3], drawn[5]) > bottom) {
                continue;
            }
            if (triangles_overlap(texels, drawn.data())) {
                overlaps = true;
                break;
            }
        }
        if (!overlaps) {
            follows_run_ = false;  // later shapes can't be followed back through this one
            return;
        }
    }
    draw_batch();  // the shapes of the run before, with its table
    frame_read_run_ = true;
    follows_run_ = followable;
    run_blends_ = false;
    run_triangles_.clear();
    clear_run();
    run_clip_ = intersect(drawing_area(), kPlaces);
    copy_frame_to_read(drawn_frame_);
}

void GameRenderer::copy_frame_to_read(int frame)
{
    if (read_copy_fresh_ && read_copy_of_ == frame) {
        return;
    }
    end_drawing();
    const Image& from = targets_[frame].image;
    if (!size_image(read_copy_, from.width, from.height, VK_IMAGE_USAGE_SAMPLED_BIT | kCopied, VK_FORMAT_R8G8B8A8_UNORM,
                    read_copy_set_)) {
        return;
    }
    begin_commands();
    full_barrier();
    mark_time(kTimedReadCopies);
    VkImageCopy whole{};
    whole.srcSubresource = whole.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    whole.extent = {from.width, from.height, 1};
    vkCmdCopyImage(commands_, from.image, VK_IMAGE_LAYOUT_GENERAL, read_copy_.image, VK_IMAGE_LAYOUT_GENERAL, 1, &whole);
    full_barrier();
    read_copy_of_ = frame;
    read_copy_fresh_ = true;
}

bool GameRenderer::draws_over_run(const Vertex* corners) const
{
    const float triangle[6] = {corners[0].x, corners[0].y, corners[1].x, corners[1].y, corners[2].x, corners[2].y};
    const float left = least_of(triangle[0], triangle[2], triangle[4]);
    const float right = most_of(triangle[0], triangle[2], triangle[4]);
    const float top = least_of(triangle[1], triangle[3], triangle[5]);
    const float bottom = most_of(triangle[1], triangle[3], triangle[5]);
    for (const auto& drawn : run_triangles_) {
        if (most_of(drawn[0], drawn[2], drawn[4]) <= left || least_of(drawn[0], drawn[2], drawn[4]) >= right ||
            most_of(drawn[1], drawn[3], drawn[5]) <= top || least_of(drawn[1], drawn[3], drawn[5]) >= bottom) {
            continue;
        }
        if (triangles_overlap(triangle, drawn.data())) {
            return true;
        }
    }
    return false;
}

// ---- The calls --------------------------------------------------------------------------------------------------

bool GameRenderer::elsewhere() const
{
    return thread_ && thread_->outside();
}

void GameRenderer::draw(std::shared_ptr<const renderer::List> list)
{
    if (!elsewhere()) {
        play(*list);
        return;
    }
    thread_->post([this, list = std::move(list)]() mutable {
        play(*list);
        std::lock_guard lock(lists_mutex_);
        list.reset();
    });
}

void GameRenderer::draw(const renderer::List& list)
{
    if (elsewhere()) {
        std::shared_ptr<renderer::List> copy = spare_list();
        copy->append(list);
        draw(std::move(copy));
        return;
    }
    play(list);
}

std::shared_ptr<renderer::List> GameRenderer::spare_list()
{
    std::lock_guard lock(lists_mutex_);
    for (const std::shared_ptr<renderer::List>& list : lists_) {
        if (list.use_count() == 1) {
            list->erase();
            return list;
        }
    }
    return lists_.emplace_back(std::make_shared<renderer::List>());
}

void GameRenderer::play(const renderer::List& list)
{
    using Call = renderer::List::Call;
    for (renderer::List::Reader read(list); !read.done(); read.next()) {
        switch (read.call()) {
        case Call::kFrame:
            // A run of shapes that read the frame doesn't go on from an earlier frame
            frame_read_run_ = false;
            use_frame(read.rect(0), read.number(4), read.number(5));
            expect_3d(read, read.rect(0));
            break;
        case Call::kArea:
            set_area(read.rect(0), read.number(4), read.number(5));
            break;
        case Call::kMask:
            set_mask(read.word(0) != 0);
            break;
        case Call::kClear:
            clear(read.rect(0), read.word(4));
            break;
        case Call::kCopy:
            copy(read.rect(0), read.number(4), read.number(5));
            break;
        case Call::kShape: {
            const renderer::Shape shape = read.shape();
            if (shape.kind == renderer::ShapeKind::kPolygon && shape.corner_count >= 3) {
                draw_polygon(shape);
            } else if (shape.kind == renderer::ShapeKind::kLine && shape.corner_count >= 2) {
                draw_line(shape);
            } else if (shape.kind == renderer::ShapeKind::kSprite && shape.corner_count >= 1) {
                draw_sprite(shape);
            }
            break;
        }
        case Call::kBegin3d:
            begin_3d(read.rect(0), read.word(4) != 0);
            make_shared_planes(read);
            break;
        case Call::kSeeThroughPart:
            see_through_part();
            break;
        case Call::kBehind3d:
            behind_3d(read.word(0) != 0);
            break;
        case Call::kTablePlace:
            table_place_ = read.word(0) & 0xFFFF;
            break;
        case Call::kSurfaces:
            set_surfaces(read.rest(0));
            break;
        case Call::kRipple:
            ripple(read.rect(0), read.word(4), read.number(5), read.word(6) != 0, read.number(7));
            break;
        case Call::kText:
            draw_text(read.read<renderer::TextLine>(1), read.word(0), read.rest(1 + sizeof(renderer::TextLine) / 4));
            break;
        case Call::kBand:
            draw_band(read.word(0), read.rest(1));
            break;
        case Call::kScrolledStrip:
            set_scrolled_strip(read.number(0), read.read<renderer::ScrolledStrip>(1));
            break;
        case Call::kLoadColors: {
            Rect area = read.rect(0);
            const std::span<const uint32_t> colors = read.rest(4);
            if (!area.empty() && colors.size() >= size_t(area.width) * size_t(area.height)) {
                load(area, colors_inside(area, colors.data(), [](uint32_t color) { return color; }));
            }
            break;
        }
        }
    }
}

void GameRenderer::set_area(Rect area, int trim_left, int trim_right)
{
    // A run of shapes that read the frame keeps one drawing area
    const int right = area.x + area.width - 1, bottom = area.y + area.height - 1;
    if (area.x != area_left_ || area.y != area_top_ || right != area_right_ || bottom != area_bottom_) {
        draw_batch();
        area_left_ = area.x;
        area_top_ = area.y;
        area_right_ = right;
        area_bottom_ = bottom;
        scissor_changed_ = true;
        frame_read_run_ = false;
        find_drawn_frame();
    }
    if (trim_left != area_trim_left_ || trim_right != area_trim_right_) {
        draw_batch();
        area_trim_left_ = trim_left;
        area_trim_right_ = trim_right;
        scissor_changed_ = true;
    }
}

void GameRenderer::set_mask(bool set)
{
    // A run of shapes that read the frame keeps one mask setting
    if (set != set_mask_) {
        draw_batch();
        set_mask_ = set;
        frame_read_run_ = false;
    }
}

void GameRenderer::see_through_part()
{
    if (solid_part_) {
        end_drawing();
        solid_part_ = false;
        reading_depths_ = true;
        if (keeps_places_) {
            begin_commands();
            full_barrier();  // what follows reads the places just left
        }
    }
    solid_paused_ = false;
}

void GameRenderer::behind_3d(bool behind)
{
    if (behind != behind_3d_ && (solid_part_ || solid_paused_)) {
        // What is drawn behind the solid part reads the places it left so far
        end_drawing();
        solid_part_ = !behind;
        solid_paused_ = behind;
        begin_commands();
        full_barrier();
    }
    behind_3d_ = behind;
}

void GameRenderer::set_scrolled_strip(int number, const renderer::ScrolledStrip& strip)
{
    if (number < 0 || number >= renderer::kScrolledStrips) {
        return;
    }
    const Rect& place = strip.place;
    const bool round = strip.round_first_row >= 0;
    const uint32_t words[3] = {uint32_t(place.x) | uint32_t(place.y) << 16,
                               uint32_t(place.width) | uint32_t(place.height) << kStripHeightShift |
                                   (round ? uint32_t(strip.round_first_row) << kStripRoundRowShift | kStripRowsGoRound
                                          : 0u),
                               uint32_t(strip.from_x) | uint32_t(strip.window) << 16};
    if (!std::equal(words, words + 3, texture_scrolls_ + 3 * number)) {
        draw_batch();  // the strips are part of a batch's settings
        std::copy_n(words, 3, texture_scrolls_ + 3 * number);
    }
}

GameRenderer::Batch GameRenderer::batch_for(int blend, uint32_t texel_filter, bool follows_run) const
{
    // The owner matters only to the batches that write it or check it
    const bool keeps_depth = leaves_depths(depth_test_, blend, drawing_order_);
    const bool owned = has_stencil_ && (keeps_depth || depth_test_ == kDepthTestOnly);
    const bool once = has_stencil_ && once_ && blend != kOpaque;
    // Only the solid 3D's shapes that leave their depths take them from a shared plane
    const bool in_plane = shared_plane_ != 0 && solid_part_ && keeps_depth && depth_test_ == kDepthTest && !follows_run;
    return {blend,          texel_filter, depth_test_, owned ? owner_ : 0, once,
            drawing_order_, follows_run,  behind_3d_,  on_surface_,        in_plane};
}

size_t GameRenderer::run_table_words(size_t triangles) const
{
    const size_t columns = run_cells_[2] >= run_cells_[0] ? size_t(run_cells_[2] - run_cells_[0] + 1) : 0;
    const size_t rows = run_cells_[3] >= run_cells_[1] ? size_t(run_cells_[3] - run_cells_[1] + 1) : 0;
    return kRunHeaderWords + columns * rows + 1 + run_cell_total_ + kRunTriangleWords * triangles;
}

void GameRenderer::clear_run()
{
    run_shapes_.clear();
    run_cells_[0] = run_cells_[1] = 0;
    run_cells_[2] = run_cells_[3] = -1;
    run_cell_total_ = 0;
}

uint32_t GameRenderer::add_run_triangle(const Vertex& a, const Vertex& b, const Vertex& c, int blend_mode,
                                        const TextureMeasures& measures, uint32_t loaded_layer)
{
    RunTriangle triangle{};
    triangle.measures = measures;
    triangle.shading = (a.color & kColorMask) | ((a.flags & kTextureAsItIs) ? kShadingAsItIs : 0u) |
                       (blend_mode >= 0 ? kShadingBlends | uint32_t(blend_of(blend_mode)) << kShadingBlendShift : 0u) |
                       (set_mask_ ? kShadingSetsMask : 0u);
    const Vertex* const corners[3] = {&a, &b, &c};
    const OwnTarget& into = targets_[drawn_frame_];
    for (int i = 0; i < 3; ++i) {
        triangle.x[i] = into.scale_x.on_grid(corners[i]->x, scale_x_);
        triangle.y[i] = into.scale_y.on_grid(corners[i]->y, scale_y_);
        triangle.u[i] = corners[i]->u;
        triangle.v[i] = corners[i]->v;
    }
    // Clockwise on the screen (y goes down), so that each edge has the inside on the same side
    const float area = (triangle.x[1] - triangle.x[0]) * (triangle.y[2] - triangle.y[0]) -
                       (triangle.y[1] - triangle.y[0]) * (triangle.x[2] - triangle.x[0]);
    if (area < 0) {
        std::swap(triangle.x[1], triangle.x[2]);
        std::swap(triangle.y[1], triangle.y[2]);
        std::swap(triangle.u[1], triangle.u[2]);
        std::swap(triangle.v[1], triangle.v[2]);
    }
    triangle.page = uint32_t(page_x(a.texture)) | uint32_t(page_y(a.texture)) << kRunRowShift |
                    loaded_layer << kRunLayerShift;
    // A pixel exactly on an edge belongs only to the triangle that has it as its top edge (level, the rest below
    // it) or left edge, as the graphics card gives it
    for (int i = 0; i < 3; ++i) {
        const int next = (i + 1) % 3;
        const float dx = triangle.x[next] - triangle.x[i], dy = triangle.y[next] - triangle.y[i];
        triangle.own_edges |= (dy < 0 || (dy == 0 && dx > 0)) ? 1u << i : 0u;
    }
    // The cells it can draw in are those of its corners' box within the drawing area. A triangle without area draws
    // nothing.
    triangle.cells[2] = triangle.cells[3] = -1;
    if (area != 0) {
        const float left = least_of(a.x, b.x, c.x), right = most_of(a.x, b.x, c.x);
        const float top = least_of(a.y, b.y, c.y), bottom = most_of(a.y, b.y, c.y);
        const int first_x = std::max(int(std::floor(left)), run_clip_.x);
        const int last_x = std::min(int(std::floor(right)), run_clip_.x + run_clip_.width - 1);
        const int first_y = std::max(int(std::floor(top)), run_clip_.y);
        const int last_y = std::min(int(std::floor(bottom)), run_clip_.y + run_clip_.height - 1);
        if (first_x <= last_x && first_y <= last_y) {
            triangle.cells[0] = first_x >> kRunCellShift;
            triangle.cells[1] = first_y >> kRunCellShift;
            triangle.cells[2] = last_x >> kRunCellShift;
            triangle.cells[3] = last_y >> kRunCellShift;
        }
    }
    const int saved_cells[4] = {run_cells_[0], run_cells_[1], run_cells_[2], run_cells_[3]};
    const size_t saved_cell_total = run_cell_total_;
    if (triangle.cells[2] >= triangle.cells[0]) {
        if (run_cells_[2] < run_cells_[0]) {
            std::copy_n(triangle.cells, 4, run_cells_);
        } else {
            run_cells_[0] = std::min(run_cells_[0], triangle.cells[0]);
            run_cells_[1] = std::min(run_cells_[1], triangle.cells[1]);
            run_cells_[2] = std::max(run_cells_[2], triangle.cells[2]);
            run_cells_[3] = std::max(run_cells_[3], triangle.cells[3]);
        }
        run_cell_total_ +=
            size_t(triangle.cells[2] - triangle.cells[0] + 1) * size_t(triangle.cells[3] - triangle.cells[1] + 1);
    }
    // The run's table with this triangle has to fit. If it doesn't, what there is is sent first and the table
    // starts over in the other recording.
    if (tables_used_ + run_table_words(run_shapes_.size() + 1) * 4 > tables_.size) {
        std::copy_n(saved_cells, 4, run_cells_);
        run_cell_total_ = saved_cell_total;
        finish();
        return add_run_triangle(a, b, c, blend_mode, measures, loaded_layer);
    }
    run_shapes_.push_back(triangle);
    return uint32_t(run_shapes_.size() - 1);
}

void GameRenderer::write_run_table()
{
    // The header, then where each cell's list of the triangles that can draw in it starts and where the last ends,
    // then each triangle's words
    const uint32_t columns = run_cells_[2] >= run_cells_[0] ? uint32_t(run_cells_[2] - run_cells_[0] + 1) : 0;
    const uint32_t rows = run_cells_[3] >= run_cells_[1] ? uint32_t(run_cells_[3] - run_cells_[1] + 1) : 0;
    const size_t cells = size_t(columns) * rows;
    const size_t lists = kRunHeaderWords + cells + 1;
    const size_t triangles = lists + run_cell_total_;
    const size_t words = triangles + kRunTriangleWords * run_shapes_.size();
    run_scratch_.assign(words, 0);
    uint32_t* const table = run_scratch_.data();
    table[kRunFirstColumn] = uint32_t(run_cells_[0]);
    table[kRunFirstRow] = uint32_t(run_cells_[1]);
    table[kRunColumns] = columns;
    table[kRunRows] = rows;
    table[kRunTriangleCount] = uint32_t(run_shapes_.size());
    table[kRunAreaStart] = uint32_t(run_clip_.x) | uint32_t(run_clip_.y) << 16;
    table[kRunAreaEnd] =
        uint32_t(run_clip_.x + run_clip_.width - 1) | uint32_t(run_clip_.y + run_clip_.height - 1) << 16;
    table[kRunTrianglesStart] = uint32_t(triangles);
    uint32_t* const starts = table + kRunHeaderWords;
    auto each_cell = [&](const RunTriangle& triangle, auto&& visit) {
        for (int row = triangle.cells[1]; row <= triangle.cells[3]; ++row) {
            for (int column = triangle.cells[0]; column <= triangle.cells[2]; ++column) {
                visit(size_t(row - run_cells_[1]) * columns + size_t(column - run_cells_[0]));
            }
        }
    };
    for (const RunTriangle& triangle : run_shapes_) {
        each_cell(triangle, [&](size_t cell) { ++starts[cell + 1]; });
    }
    for (size_t cell = 0; cell < cells; ++cell) {
        starts[cell + 1] += starts[cell];
    }
    run_cursor_.assign(starts, starts + cells);
    for (size_t i = 0; i < run_shapes_.size(); ++i) {
        const RunTriangle& triangle = run_shapes_[i];
        each_cell(triangle, [&](size_t cell) { table[lists + run_cursor_[cell]++] = uint32_t(i); });
        uint32_t* const out = table + triangles + kRunTriangleWords * i;
        float values[kRunPage];  // the corners and texture coordinates, which come before the page
        for (int k = 0; k < 3; ++k) {
            values[kRunCorners + 2 * k] = triangle.x[k];
            values[kRunCorners + 2 * k + 1] = triangle.y[k];
            values[kRunTexcoords + 2 * k] = triangle.u[k];
            values[kRunTexcoords + 2 * k + 1] = triangle.v[k];
        }
        std::memcpy(out, values, sizeof(values));
        out[kRunPage] = triangle.page;
        out[kRunOwnEdges] = triangle.own_edges;
        out[kRunShading] = triangle.shading;
        std::memcpy(out + kRunMeasures, &triangle.measures, sizeof(triangle.measures));
    }
    std::memcpy(tables_.mapped + tables_used_, table, words * 4);
    run_table_ = uint32_t(tables_used_ / 4);
    tables_used_ += words * 4;
}

// Whether a triangle overlaps any of the batch's
bool GameRenderer::overlaps_batch(const Vertex& a, const Vertex& b, const Vertex& c, const Bounds& bounds) const
{
    const float triangle[6] = {a.x, a.y, b.x, b.y, c.x, c.y};
    for (size_t i = 0; i < batch_bounds_.size(); ++i) {
        const Bounds& other = batch_bounds_[i];
        if (bounds.left >= other.right || other.left >= bounds.right || bounds.top >= other.bottom ||
            other.top >= bounds.bottom) {
            continue;
        }
        if (triangles_overlap(triangle, batch_triangles_[i].data())) {
            return true;
        }
    }
    return false;
}

GameRenderer::Bounds GameRenderer::bounds_of(const Vertex& a, const Vertex& b, const Vertex& c)
{
    return {std::min(a.x, std::min(b.x, c.x)), std::min(a.y, std::min(b.y, c.y)), std::max(a.x, std::max(b.x, c.x)),
            std::max(a.y, std::max(b.y, c.y))};
}

// The PS1 skips triangles that are too large. One without area or wholly outside the drawing area
// draws nothing and doesn't end a run.
bool GameRenderer::skips_triangle(const Vertex& a, const Vertex& b, const Vertex& c, const Bounds& bounds) const
{
    if (!any_size_ && (bounds.right - bounds.left >= kSkippedWidth || bounds.bottom - bounds.top >= kSkippedHeight)) {
        return true;
    }
    if ((b.x - a.x) * (c.y - a.y) == (b.y - a.y) * (c.x - a.x) || bounds.right < float(area_left_) ||
        bounds.left >= float(area_right_ + 1) || bounds.bottom < float(area_top_) ||
        bounds.top >= float(area_bottom_ + 1)) {
        return true;
    }
    if (drawn_frame_ < 0) {
        static bool reported = false;
        if (!reported) {
            reported = true;
            SDL_Log("A shape at (%d, %d) lies in none of the game's frames, so it isn't drawn", int(bounds.left),
                    int(bounds.top));
        }
        return true;
    }
    return false;
}

// Only the cells within the drawing area count, as in the run's table, since pieces can reach far past the screen's
// edges
size_t GameRenderer::cells_in_area(const Bounds& bounds) const
{
    const int left = std::max(int(std::floor(bounds.left)), area_left_) >> kRunCellShift;
    const int right = std::min(int(std::floor(bounds.right)), area_right_) >> kRunCellShift;
    const int top = std::max(int(std::floor(bounds.top)), area_top_) >> kRunCellShift;
    const int bottom = std::min(int(std::floor(bounds.bottom)), area_bottom_) >> kRunCellShift;
    return right < left || bottom < top ? size_t(0) : size_t(right - left + 1) * size_t(bottom - top + 1);
}

void GameRenderer::read_15_bit_texture(const Vertex& a, const Vertex& b, const Vertex& c, bool semi_transparent,
                                       const Bounds& bounds, TriangleTexture& texture)
{
    // A 15-bit shape reads the drawn texture that lies on top where its texels are, from its render target,
    // and the loaded textures where its texels lie outside that target, as the PS1 reads whatever lies there
    const int from = textures_.on_top(texels_read(a.texture, a, b, c));
    texture.loaded_alone = from < 0;
    if (texture.loaded_alone || !targets_[from].area.holds(texels_read(a.texture, a, b, c, true))) {
        texture.layer = texture_layer((a.texture & kTexturePageBits) | kDepth15BitPage);
    }
    // A run the shader follows back takes 15-bit shapes drawn as the PS1 draws them (evenly, no fog or depths),
    // each in one color, and not too large
    auto plain = [](const Vertex& v) {
        return (v.flags & ~(kTextureAsItIs | kSprite | kNarrowed)) == kTexturedShape && v.depth == 1.0f;
    };
    const uint32_t color = a.color & kColorMask;
    const bool one_color =
        (a.flags & kTextureAsItIs) || ((b.color & kColorMask) == color && (c.color & kColorMask) == color);
    const size_t cells = cells_in_area(bounds);
    const bool followable = color_depth(a.texture) == kDepth15Bit && !solid_part_ && depth_test_ == kNoDepthTest &&
                            !drawing_order_ && !once_ && plain(a) && plain(b) && plain(c) && one_color &&
                            cells <= kRunCells;
    if (texture.loaded_alone) {
        frame_read_run_ = false;
    } else if (from == drawn_frame_) {
        const Vertex corners[3] = {a, b, c};
        read_frame_drawn(a.texture, corners, followable, semi_transparent, cells);
        read_from(kReadCopy);
        texture.follows = frame_read_run_ && follows_run_ && followable;
    } else {
        frame_read_run_ = false;
        read_from(from);
    }
}

GameRenderer::TriangleTexture GameRenderer::triangle_texture(const Vertex& a, const Vertex& b, const Vertex& c,
                                                             bool textured, bool semi_transparent,
                                                             const Bounds& bounds)
{
    TriangleTexture texture;
    texture.layer = kNoLayer;
    texture.kinds = kSolidColors | kSeeThroughColors | kClearColors;
    texture.with_palette = textured && color_depth(a.texture) < kDepth15Bit;
    if (texture.with_palette) {
        frame_read_run_ = false;
        texture.layer = texture_layer(a.texture, reads_drawn(a.texture, a, b, c));
        texture.reads_strips = use_longer_strips(a.texture);
        texture.kinds = layers_[texture.layer].kinds;
    } else if (textured) {
        read_15_bit_texture(a, b, c, semi_transparent, bounds, texture);
    } else {
        frame_read_run_ = false;
    }
    return texture;
}

void GameRenderer::choose_batch(const Vertex& a, const Vertex& b, const Vertex& c, const Bounds& bounds,
                                bool semi_transparent, int mode, bool textured, const TriangleTexture& texture)
{
    // Opaque shapes are drawn in one go. Semi-transparent textured shapes blend only where the texel says so, so
    // they are drawn twice unless their texture has one kind of color.
    const uint32_t colors = semi_transparent && textured && !texture.follows ? texture.kinds & ~kClearColors : 0;
    const bool two_passes = colors == (kSolidColors | kSeeThroughColors);
    const Batch first = colors == kSeeThroughColors
                            ? batch_for(blend_of(mode), kSeeThroughTexels)
                            : batch_for(semi_transparent && (!textured || texture.follows) ? blend_of(mode) : kOpaque,
                                        colors != 0 ? kOpaqueTexels : kAllTexels, texture.follows);
    const Batch second = two_passes ? batch_for(blend_of(mode), kSeeThroughTexels) : Batch{};
    bool goes_on = false;
    if (batch_vertex_count_ != 0) {
        goes_on = first == batch_ && two_passes == two_passes_ && second == second_pass_;
        // All of the first pass comes before the second, so a batch drawn in two passes holds no triangles that overlap
        if (!goes_on || (two_passes && (batch_bounds_.size() >= kTwoPassTriangles || overlaps_batch(a, b, c, bounds)))) {
            draw_batch();
        }
    }
    if (!goes_on) {
        batch_ = first;
        second_pass_ = second;
        two_passes_ = two_passes;
    }
    if (vertices_used_ + (batch_vertex_count_ + 3) * sizeof(Vertex) > vertices_.size ||
        tables_used_ + kSharedPlaneBytes + sizeof(TextureMeasures) > tables_.size) {
        finish();  // a buffer is full, so what there is is sent and it starts over
    }
}

GameRenderer::CornerSettings GameRenderer::corner_settings(const Vertex& a, const Vertex& b, const Vertex& c,
                                                           bool textured, bool semi_transparent, int mode,
                                                           const TriangleTexture& texture)
{
    CornerSettings settings;
    // A narrowed sprite in a followed run is drawn as the rectangle it covers, since the run takes its number's place
    settings.narrowed_in_run = texture.follows && (a.flags & kNarrowed) != 0;
    const bool sprite = (a.flags & kSprite) != 0 && !settings.narrowed_in_run;
    const bool rectangle = rectangle_ || settings.narrowed_in_run;
    // A sprite's own drawing counts its texels in the render target's pixels, so only a followed run measures it
    const bool measured = textured && !on_surface_ && (texture.follows || !sprite);
    settings.least_u = least_of(a.u, b.u, c.u);
    settings.least_v = least_of(a.v, b.v, c.v);
    settings.most_u = most_of(a.u, b.u, c.u);
    settings.most_v = most_of(a.v, b.v, c.v);
    TextureMeasures measures = measured ? measure_texture(a, b, c, narrowing_of_) : TextureMeasures{};
    if (measured && (rectangle || sprite)) {
        measures.first = first_texel(settings.least_u) | first_texel(settings.least_v) << 16;
        measures.last = last_texel(settings.most_u) | last_texel(settings.most_v) << 16;
    }
    settings.run_triangle =
        texture.follows ? add_run_triangle(a, b, c, semi_transparent ? mode : -1, measures, texture.layer) + 1 : 0;
    run_blends_ = run_blends_ || (texture.follows && semi_transparent);
    settings.plane = shared_plane_place();
    // The shader's clamp already holds a coordinate that is the same at every corner
    settings.with_measures = measured && !sprite &&
                             (rectangle || (measures.across[3] != 0 && settings.least_u != settings.most_u) ||
                              (measures.down[3] != 0 && settings.least_v != settings.most_v));
    settings.texture_place =
        settings.with_measures ? measures_place(measures) | (rectangle ? kMeasuresWithLimits : 0) : 0;
    if (settings.with_measures || texture.reads_strips || (textured && !texture.with_palette)) {
        batch_plain_ = false;
    }
    return settings;
}

void GameRenderer::write_corners(const Vertex& a, const Vertex& b, const Vertex& c, bool textured,
                                 const TriangleTexture& texture, const CornerSettings& settings)
{
    // Written straight into the vertex buffer and never read back, since that memory is slow to read
    auto* const corners =
        reinterpret_cast<Vertex*>(vertices_.mapped + vertices_used_ + batch_vertex_count_ * sizeof(Vertex));
    const Vertex* const given[3] = {&a, &b, &c};
    for (int i = 0; i < 3; ++i) {
        Vertex& corner = corners[i];
        corner = *given[i];
        if (textured) {
            corner.texture = (corner.texture & kPageAndPalette) | texture.layer << kLayerShift;
        }
        corner.table_place = behind_3d_ ? renderer::kNoTablePlace : table_place_;
        if (on_surface_ || batch_.in_plane || texture.follows) {
            corner.run_triangle =
                on_surface_ ? surface_measures_ : batch_.in_plane ? settings.plane : settings.run_triangle;
        }
        corner.flags = (settings.narrowed_in_run ? given[i]->flags & ~(kSprite | kNarrowed) : given[i]->flags) |
                       (settings.with_measures ? kTextureMeasures : 0) | (texture.loaded_alone ? kLoadedTexels : 0);
        corner.least_u = settings.least_u;
        corner.least_v = settings.least_v;
        corner.most_u = settings.most_u;
        corner.most_v = settings.most_v;
        if (settings.with_measures) {
            corner.texture_measures = settings.texture_place;
        }
    }
}

void GameRenderer::add_triangle(const Vertex& a, const Vertex& b, const Vertex& c, bool semi_transparent, int mode,
                                bool textured)
{
    const Bounds bounds = bounds_of(a, b, c);
    if (skips_triangle(a, b, c, bounds)) {
        return;
    }
    const TriangleTexture texture = triangle_texture(a, b, c, textured, semi_transparent, bounds);
    choose_batch(a, b, c, bounds, semi_transparent, mode, textured, texture);
    batch_has_decal_ = batch_has_decal_ || (a.flags >> kDecalShift) != 0;
    const CornerSettings settings = corner_settings(a, b, c, textured, semi_transparent, mode, texture);
    write_corners(a, b, c, textured, texture, settings);
    batch_vertex_count_ += 3;
    batch_bounds_.push_back(bounds);
    if (two_passes_) {
        batch_triangles_.push_back({a.x, a.y, b.x, b.y, c.x, c.y});
    }
    drew_into(drawn_frame_, intersect({int(bounds.left), int(bounds.top), int(bounds.right - bounds.left) + kEdgePixels,
                                       int(bounds.bottom - bounds.top) + kEdgePixels},
                                      drawing_area()));
    if (frame_read_run_) {
        run_triangles_.push_back({a.x, a.y, b.x, b.y, c.x, c.y});
    }
    // A solid polygon with a distance at each corner is a surface in the 3D, a decal only part of the one it lies on
    if (solid_part_ && surface_count_ != 0 && depth_test_ != kNoDepthTest && any_size_ && !rectangle_ &&
        (a.flags >> kDecalShift) == 0 && !semi_transparent && bounds.right >= surfaces_bounds_.left &&
        bounds.left <= surfaces_bounds_.right && bounds.bottom >= surfaces_bounds_.top &&
        bounds.top <= surfaces_bounds_.bottom) {
        keep_for_surfaces(a, b, c, bounds);
    }
}

GameRenderer::TextureMeasures GameRenderer::measure_texture(const Vertex& a, const Vertex& b, const Vertex& c,
                                                            int narrowing_of)
{
    TextureMeasures measures;
    // Only a texture that runs evenly over the triangle can be told this way
    if (a.depth != b.depth || a.depth != c.depth) {
        return measures;
    }
    // Coordinates in 4096ths of a texel and positions in the largest halving of a PS1 pixel that holds all three
    // corners, so the sums below stay within 64 bits
    constexpr int kFine = 4096;
    constexpr float kFarthest = 4096;
    // A value in 4096ths, when it is a whole number of them
    auto in_fine = [](float value, int64_t& out) {
        if (!(std::abs(value) < kFarthest)) {
            return false;
        }
        const float fine = value * float(kFine);
        out = int64_t(fine);
        return float(out) == fine;
    };
    // A value as a whole number of `steps` to a PS1 pixel, when it is the float nearest one
    auto in_parts = [](float value, int64_t steps, int64_t& out) {
        out = std::llround(double(value) * double(steps));
        return std::abs(value) < kFarthest && float(double(out) / double(steps)) == value;
    };
    auto in_steps = [&](float first, float second, float third, int64_t* out) {
        if (in_fine(first, out[0]) && in_fine(second, out[1]) && in_fine(third, out[2])) {
            // The lowest bit set in any of them is the 4096ths all three are whole numbers of
            const uint64_t bits = uint64_t(out[0]) | uint64_t(out[1]) | uint64_t(out[2]) | uint64_t(kFine);
            const int64_t each = int64_t(bits & (~bits + 1));
            for (int i = 0; i < 3; ++i) {
                out[i] /= each;
            }
            return kFine / each;
        }
        // A narrowed corner lies on the narrowing's parts of a PS1 pixel, or on halves of them
        for (const int64_t steps : {int64_t(narrowing_of), int64_t(2 * narrowing_of)}) {
            if (in_parts(first, steps, out[0]) && in_parts(second, steps, out[1]) && in_parts(third, steps, out[2])) {
                return steps;
            }
        }
        return int64_t(0);
    };
    int64_t x[3] = {}, y[3] = {};
    const int64_t steps_x = in_steps(a.x, b.x, c.x, x), steps_y = in_steps(a.y, b.y, c.y, y);
    for (int k = 0; k < 2; ++k) {
        int64_t t[3];
        if (!in_fine(k == 0 ? a.u : a.v, t[0]) || !in_fine(k == 0 ? b.u : b.v, t[1]) ||
            !in_fine(k == 0 ? c.u : c.v, t[2])) {
            continue;
        }
        // How the coordinate changes across and down, as fractions of one whole number
        const int64_t bt = t[1] - t[0], ct = t[2] - t[0];
        int64_t across = 0, down = 0, whole = kFine, across_steps = 0, down_steps = 0;
        const bool changes = bt != 0 || ct != 0;
        if (changes && steps_y != 0 && bt * (y[2] - y[0]) == ct * (y[1] - y[0])) {
            const int other = y[1] != y[0] ? 1 : 2;
            down = t[other] - t[0];
            whole = kFine * (y[other] - y[0]);
            down_steps = steps_y;
        } else if (changes && steps_x != 0 && bt * (x[2] - x[0]) == ct * (x[1] - x[0])) {
            const int other = x[1] != x[0] ? 1 : 2;
            across = t[other] - t[0];
            whole = kFine * (x[other] - x[0]);
            across_steps = steps_x;
        } else if (changes && steps_x != 0 && steps_y != 0) {
            const int64_t bx = x[1] - x[0], by = y[1] - y[0], cx = x[2] - x[0], cy = y[2] - y[0];
            across = bt * cy - ct * by;
            down = ct * bx - bt * cx;
            whole = kFine * (bx * cy - by * cx);
            across_steps = steps_x;
            down_steps = steps_y;
        } else if (changes) {
            continue;
        }
        if (whole == 0) {
            continue;
        }
        if (whole < 0) {
            across = -across;
            down = -down;
            whole = -whole;
        }
        const int64_t common = std::gcd(std::gcd(across, down), whole);
        across /= common;
        down /= common;
        whole /= common;
        constexpr int64_t kMost = int64_t(1) << 30;
        if (whole >= kMost) {
            continue;
        }
        // Scaled up until the sum at the first corner is a whole number
        const int64_t at_first = t[0] * whole;
        const int64_t finer = kFine / std::gcd((at_first % kFine + kFine) % kFine, int64_t(kFine));
        whole *= finer;
        if (whole >= kMost) {
            continue;
        }
        // Only the low 32 bits of the rest count, so they may wrap
        const uint64_t slope_across = uint64_t(across) * uint64_t(finer), slope_down = uint64_t(down) * uint64_t(finer);
        const uint64_t start = uint64_t(at_first / (kFine / finer)) - slope_across * uint64_t(x[0]) -
                               slope_down * uint64_t(y[0]);
        int32_t* const out = k == 0 ? measures.across : measures.down;
        out[0] = int32_t(uint32_t(start));
        out[1] = int32_t(uint32_t(slope_across * uint64_t(across_steps)));
        out[2] = int32_t(uint32_t(slope_down * uint64_t(down_steps)));
        out[3] = int32_t(whole);
    }
    return measures;
}

uint32_t GameRenderer::measures_place(const TextureMeasures& measures)
{
    if (last_measures_place_ == UINT32_MAX || std::memcmp(&measures, &last_measures_, sizeof(measures)) != 0) {
        std::memcpy(tables_.mapped + tables_used_, &measures, sizeof(measures));
        last_measures_ = measures;
        last_measures_place_ = uint32_t(tables_used_ / 4);
        tables_used_ += sizeof(measures);
    }
    return last_measures_place_;
}

void GameRenderer::make_shared_planes(renderer::List::Reader ahead)
{
    using Call = renderer::List::Call;
    // The depth is 1 / distance as the vertex shader makes it, which runs evenly over the screen along a plane
    auto depth = [](const renderer::Corner& corner) {
        return 1.0 / double(std::max(corner.distance, kNearestDistance));
    };
    for (ahead.next(); !ahead.done() && ahead.call() != Call::kBegin3d; ahead.next()) {
        if (ahead.call() != Call::kShape) {
            continue;
        }
        const auto settings = ahead.read<renderer::DepthSettings>(offsetof(renderer::Shape, depth) / 4);
        if ((settings.shared_plane[0] | settings.shared_plane[1]) == 0) {
            continue;
        }
        const renderer::Shape shape = ahead.shape();
        if (shape.kind != renderer::ShapeKind::kPolygon) {
            continue;
        }
        for (int first = 0; first < (shape.corner_count == 4 ? 2 : 1); ++first) {
            const uint16_t number = settings.shared_plane[first];
            if (number == 0) {
                continue;
            }
            if (shared_planes_.size() <= number) {
                shared_planes_.resize(number + 1, SharedPlane{});
            }
            SharedPlane& plane = shared_planes_[number];
            const renderer::Corner &a = shape.corners[first], &b = shape.corners[first + 1],
                                   &c = shape.corners[first + 2];
            const double bx = double(b.x) - a.x, by = double(b.y) - a.y, cx = double(c.x) - a.x, cy = double(c.y) - a.y;
            const double twice_area = bx * cy - by * cx;
            if (std::abs(twice_area) / 2 > plane.area) {
                const double b_depth = depth(b) - depth(a), c_depth = depth(c) - depth(a);
                const float across = float((b_depth * cy - c_depth * by) / twice_area);
                const float down = float((c_depth * bx - b_depth * cx) / twice_area);
                plane = {a.x, a.y, across, down, float(depth(a)), 0, std::abs(twice_area) / 2};
            }
        }
    }
}

GameRenderer::SharedPlane* GameRenderer::triangle_plane()
{
    // A plane whose triangles have no area draws no pixel
    if (!batch_.in_plane || shared_plane_ >= shared_planes_.size() || shared_planes_[shared_plane_].area == 0) {
        return nullptr;
    }
    return &shared_planes_[shared_plane_];
}

uint32_t GameRenderer::shared_plane_place()
{
    SharedPlane* const plane = triangle_plane();
    if (!plane) {
        return 0;
    }
    if (plane->place == 0) {
        std::memcpy(tables_.mapped + tables_used_, plane, kSharedPlaneBytes);
        plane->place = uint32_t(tables_used_ / 4) + 1;
        tables_used_ += kSharedPlaneBytes;
    }
    return plane->place - 1;
}

void GameRenderer::draw_polygon(const renderer::Shape& shape)
{
    const renderer::DepthSettings& depth = shape.depth;
    const int corners = shape.corner_count == 4 ? 4 : 3;
    const bool textured = shape.texture != renderer::Texture::kNone, semi = shape.blend != 0;
    const int mode = semi ? (shape.blend - 1) & 3 : 0;
    const uint32_t texture = textured ? uint32_t(shape.page) | uint32_t(shape.palette) << kPaletteShift : 0;
    const uint32_t flags = (textured ? kTexturedShape : 0u) |
                           (shape.texture == renderer::Texture::kAsItIs ? kTextureAsItIs : 0u) |
                           (depth.fog ? kFog : 0u) | uint32_t(depth.decal) << kDecalShift;
    Vertex v[4]{};
    for (int k = 0; k < corners; ++k) {
        const renderer::Corner& corner = shape.corners[k];
        v[k].x = corner.x;
        v[k].y = corner.y;
        v[k].color = corner.color & kColorMask;
        v[k].u = textured ? corner.u : 0.0f;
        v[k].v = textured ? corner.v : 0.0f;
        v[k].texture = texture;
        v[k].flags = flags;
        v[k].depth = flat_textures_ ? 1.0f : corner.distance;
        v[k].distance = corner.distance;
    }
    rectangle_ = textured && depth.rectangle;
    // Shapes with exact corners are drawn at any size, since pieces cut next to the camera reach far past the
    // screen
    any_size_ = !depth.whole_pixels;
    depth_test_ = depth.test & 3;
    owner_ = depth.owner & kOwnerBits;
    once_ = depth.once;
    drawing_order_ = depth.drawing_order || behind_3d_;
    const bool on_surface = depth.on_surface && corners == 4;
    if (on_surface && semi && depth_test_ == kDepthTestOnly && !solid_part_) {
        draw_onto_surface(v, mode, textured, depth.surface & 0xFF, depth.left_out);
    } else {
        shared_plane_ = on_surface ? 0 : depth.shared_plane[0];
        add_triangle(v[0], v[1], v[2], semi, mode, textured);
        if (corners == 4) {
            shared_plane_ = on_surface ? 0 : depth.shared_plane[1];
            add_triangle(v[1], v[2], v[3], semi, mode, textured);
        }
        shared_plane_ = 0;
    }
    any_size_ = false;
    rectangle_ = false;
    depth_test_ = kNoDepthTest;
    owner_ = 0;
    once_ = false;
    drawing_order_ = false;
}

void GameRenderer::set_surfaces(std::span<const uint32_t> words)
{
    surface_count_ = words.size() / kSurfaceWords;
    if (surface_boxes_.size() < surface_count_) {
        surface_boxes_.resize(surface_count_);
    }
    const float farthest = std::numeric_limits<float>::max();
    const Bounds nowhere{farthest, farthest, -farthest, -farthest};
    surfaces_bounds_ = nowhere;
    for (size_t i = 0; i < surface_count_; ++i) {
        SurfaceBox& box = surface_boxes_[i];
        std::memcpy(&box.surface, words.data() + i * kSurfaceWords, sizeof(box.surface));
        const renderer::Surface& surface = box.surface;
        box.triangles.clear();
        box.farthest = 0;
        box.least = farthest;
        box.most = -farthest;
        box.bounds = nowhere;
        box.left = surface.middle[0];
        box.top = surface.middle[1];
        const Point first{surface.corner[0], surface.corner[1], surface.corner[2]};
        const Point sides[3] = {{surface.across[0], surface.across[1], surface.across[2]},
                                {surface.down[0], surface.down[1], surface.down[2]},
                                {surface.reach[0], surface.reach[1], surface.reach[2]}};
        const float volume = dot(sides[0], cross(sides[1], sides[2]));
        if (volume == 0) {
            continue;
        }
        for (int side = 0; side < 3; ++side) {
            const Point row = cross(sides[(side + 1) % 3], sides[(side + 2) % 3]);
            box.rows[4 * side] = row.x / volume;
            box.rows[4 * side + 1] = row.y / volume;
            box.rows[4 * side + 2] = row.z / volume;
            box.rows[4 * side + 3] = -dot(row, first) / volume;
        }
        for (int corner = 0; corner < 8; ++corner) {
            const Point at = along(along(along(first, sides[0], float(corner & 1)), sides[1], float(corner >> 1 & 1)),
                                   sides[2], float(corner >> 2));
            if (at.z < kNearestDistance) {
                box.bounds = {-farthest, -farthest, farthest, farthest};  // it reaches behind the camera
                break;
            }
            const float x = at.x / at.z + box.left, y = at.y / at.z + box.top;
            box.bounds = {std::min(box.bounds.left, x), std::min(box.bounds.top, y), std::max(box.bounds.right, x),
                          std::max(box.bounds.bottom, y)};
        }
        surfaces_bounds_ = {std::min(surfaces_bounds_.left, box.bounds.left),
                            std::min(surfaces_bounds_.top, box.bounds.top),
                            std::max(surfaces_bounds_.right, box.bounds.right),
                            std::max(surfaces_bounds_.bottom, box.bounds.bottom)};
    }
}

void GameRenderer::keep_for_surfaces(const Vertex& a, const Vertex& b, const Vertex& c, const Bounds& bounds)
{
    const Vertex* const corners[3] = {&a, &b, &c};
    const double distances[3] = {std::max(a.distance, kNearestDistance), std::max(b.distance, kNearestDistance),
                                 std::max(c.distance, kNearestDistance)};
    const SharedPlane* const plane = triangle_plane();
    for (size_t i = 0; i < surface_count_; ++i) {
        SurfaceBox& box = surface_boxes_[i];
        if (bounds.right < box.bounds.left || bounds.left > box.bounds.right || bounds.bottom < box.bounds.top ||
            bounds.top > box.bounds.bottom || (owner_ & renderer::kTakesNoShadow) != 0) {
            continue;
        }
        // A caster's own triangles neither take its shadow nor stop it, and the stencil spares its pixels
        if (owner_ != 0 && owner_ == box.surface.caster) {
            continue;
        }
        // Each corner by how far along the box's sides it lies
        float places[9], least[3], most[3];
        for (int k = 0; k < 3; ++k) {
            const Vertex& v = *corners[k];
            const double point[3] = {(double(v.x) - box.left) * distances[k], (double(v.y) - box.top) * distances[k],
                                     distances[k]};
            for (int side = 0; side < 3; ++side) {
                const float* const row = box.rows + 4 * side;
                const float along_side = float(row[0] * point[0] + row[1] * point[1] + row[2] * point[2] + row[3]);
                places[3 * k + side] = along_side;
                least[side] = k == 0 ? along_side : std::min(least[side], along_side);
                most[side] = k == 0 ? along_side : std::max(most[side], along_side);
            }
        }
        if (most[0] < 0 || least[0] > 1 || most[1] < 0 || least[1] > 1 || most[2] < 0 || least[2] > 1) {
            continue;
        }
        // Seen from straight above, one standing upright has no area, so nothing lands on it or under it
        const double across[3] = {double(places[3]) - places[0], double(places[4]) - places[1],
                                  double(places[5]) - places[2]};
        const double down[3] = {double(places[6]) - places[0], double(places[7]) - places[1],
                                double(places[8]) - places[2]};
        const double area = across[0] * down[1] - down[0] * across[1];
        if (area == 0) {
            continue;
        }
        // Its depth at the box's corner and its rise across and down, from its shared plane when it has one, so all
        // of that plane's triangles get the same numbers
        double rise_across = (across[2] * down[1] - down[2] * across[1]) / area;
        double rise_down = (across[0] * down[2] - down[0] * across[2]) / area;
        double at_corner = places[2] - rise_across * places[0] - rise_down * places[1];
        if (plane) {
            // A point lies on the plane when its distance times the plane's depth where it shows is 1
            const double facing[3] = {plane->across, plane->down,
                                      plane->depth + (double(box.left) - plane->x) * plane->across +
                                          (double(box.top) - plane->y) * plane->down};
            auto toward = [&facing](const float* way) {
                return facing[0] * way[0] + facing[1] * way[1] + facing[2] * way[2];
            };
            const double down_the_reach = toward(box.surface.reach);
            if (down_the_reach == 0) {
                continue;
            }
            at_corner = (1 - toward(box.surface.corner)) / down_the_reach;
            rise_across = -toward(box.surface.across) / down_the_reach;
            rise_down = -toward(box.surface.down) / down_the_reach;
        }
        const float triangle[kSurfaceTriangleWords] = {places[0],        places[1],          places[3],
                                                       places[4],        places[6],          places[7],
                                                       float(at_corner), float(rise_across), float(rise_down)};
        box.triangles.insert(box.triangles.end(), std::begin(triangle), std::end(triangle));
        for (int k = 0; k < 6; ++k) {
            box.farthest = std::max(box.farthest, std::abs(triangle[k]));
        }
        // The shape lands on one that rises no steeper than it runs, as the shader finds it. The box is drawn as
        // deep as those lie within its rectangle.
        const float steep_across = triangle[7] / box.surface.lengths[0];
        const float steep_down = triangle[8] / box.surface.lengths[1];
        if (steep_across * steep_across + steep_down * steep_down > 1) {
            continue;
        }
        std::array<Point, 7> piece;
        const size_t corners_within = within_unit_square(places, piece);
        if (corners_within == 0) {
            continue;
        }
        float highest = piece[0].z, lowest = piece[0].z;
        for (size_t k = 1; k < corners_within; ++k) {
            highest = std::min(highest, piece[k].z);
            lowest = std::max(lowest, piece[k].z);
        }
        const float from = std::max(highest, 0.0f), to = std::min(lowest, 1.0f);
        if (from <= to) {
            box.least = std::min(box.least, from);
            box.most = std::max(box.most, to);
        }
    }
}

void GameRenderer::draw_onto_surface(const Vertex* corners, int mode, bool textured, uint32_t number,
                                     uint32_t left_out)
{
    if (number >= surface_count_) {
        return;
    }
    const SurfaceBox& box = surface_boxes_[number];
    if (box.most < box.least) {
        return;  // nothing in the box to land on
    }
    const renderer::Surface& surface = box.surface;
    const float left = box.left, top = box.top;
    // The measures turn a point into how far along each side it lies, 0 to 1 within the box. The box's triangles
    // follow them.
    float measures[kSurfaceMeasureWords];
    std::copy_n(box.rows, 12, measures);
    measures[12] = left;
    measures[13] = top;
    measures[14] = corners[0].u;
    measures[15] = corners[0].v;
    measures[16] = corners[1].u - corners[0].u;
    measures[17] = corners[1].v - corners[0].v;
    measures[18] = corners[2].u - corners[0].u;
    measures[19] = corners[2].v - corners[0].v;
    measures[20] = surface.lengths[0];
    measures[21] = surface.lengths[1];
    measures[22] = float(left_out);
    measures[23] = surface.above;
    measures[24] = surface.below;
    measures[25] = surface.step;
    measures[26] = float(box.triangles.size() / kSurfaceTriangleWords);
    // The triangles' corners go on the finest grid across the box that keeps their differences from each other and
    // from points in the box within 32 bits, so the shader's test of a point against them is exact
    int farthest_bits = 0;
    std::frexp(box.farthest, &farthest_bits);
    const double grid = std::ldexp(1.0, std::min(30, 30 - farthest_bits));
    measures[27] = float(grid);
    const size_t triangle_bytes = box.triangles.size() * sizeof(float);
    // The measures, the box's triangles and the triangles drawn go into one recording, which making a layer could end
    if (textured && color_depth(corners[0].texture) < kDepth15Bit) {
        const uint32_t texture = corners[0].texture;
        texture_layer(texture, reads_drawn(texture, corners[0], corners[1], corners[2]) ||
                                   reads_drawn(texture, corners[1], corners[2], corners[3]));
        use_longer_strips(texture);
    }
    if (batch_.follows_run) {
        draw_batch();
    }
    if (tables_used_ + sizeof(measures) + triangle_bytes > tables_.size ||
        vertices_used_ + (batch_vertex_count_ + 3 * kSurfaceBoxTriangles) * sizeof(Vertex) > vertices_.size) {
        finish();
    }
    std::memcpy(tables_.mapped + tables_used_, measures, sizeof(measures));
    auto* const listed = reinterpret_cast<int32_t*>(tables_.mapped + tables_used_ + sizeof(measures));
    for (size_t at = 0; at < box.triangles.size(); at += kSurfaceTriangleWords) {
        const float* const triangle = box.triangles.data() + at;
        int32_t on_grid[6];
        for (int k = 0; k < 6; ++k) {
            on_grid[k] = int32_t(std::floor(triangle[k] * grid));
        }
        // Ordered so the third corner lies on the side of the first edge that the shader takes as inside
        if (int64_t(on_grid[2] - on_grid[0]) * (on_grid[5] - on_grid[1]) <
            int64_t(on_grid[3] - on_grid[1]) * (on_grid[4] - on_grid[0])) {
            std::swap(on_grid[2], on_grid[4]);
            std::swap(on_grid[3], on_grid[5]);
        }
        std::memcpy(listed + at, on_grid, sizeof(on_grid));
        std::memcpy(listed + at + 6, triangle + 6, 3 * sizeof(float));
    }
    surface_measures_ = uint32_t(tables_used_ / 4);
    tables_used_ += sizeof(measures) + triangle_bytes;
    on_surface_ = true;
    any_size_ = true;
    owner_ = surface.caster;
    // The corners' texture coordinates only say which texels the shape reads
    const auto [least_u, most_u] = std::minmax({corners[0].u, corners[1].u, corners[2].u, corners[3].u});
    const auto [least_v, most_v] = std::minmax({corners[0].v, corners[1].v, corners[2].v, corners[3].v});
    Vertex fan[5];
    for (int i = 0; i < 5; ++i) {
        fan[i] = corners[0];
        fan[i].depth = 1;
        fan[i].u = i == 0 ? least_u : most_u;
        fan[i].v = i == 0 ? least_v : most_v;
    }
    const Point first{surface.corner[0], surface.corner[1], surface.corner[2]};
    const Point sides[3] = {{surface.across[0], surface.across[1], surface.across[2]},
                            {surface.down[0], surface.down[1], surface.down[2]},
                            {surface.reach[0], surface.reach[1], surface.reach[2]}};
    // Only as deep as there is something to land on, and past both ends by as much as the top lies above, so the
    // sides drawn lie behind it. Drawing the sides that face away from the camera covers every pixel whose surface
    // point can lie in the box.
    const float spare = surface.above / (surface.above + surface.below);
    const float low[3] = {0, 0, box.least - spare}, high[3] = {1, 1, box.most + spare};
    const float camera[3] = {measures[3], measures[7], measures[11]};
    for (int side = 0; side < 3; ++side) {
        for (int end = 0; end < 2; ++end) {
            const float at = end ? high[side] : low[side];
            if (end ? camera[side] >= at : camera[side] <= at) {
                continue;
            }
            const int next = (side + 1) % 3, last = (side + 2) % 3;
            Point ring[4];
            for (int i = 0; i < 4; ++i) {
                float amounts[3];
                amounts[side] = at;
                amounts[next] = i == 1 || i == 2 ? high[next] : low[next];
                amounts[last] = i >= 2 ? high[last] : low[last];
                ring[i] = along(along(along(first, sides[0], amounts[0]), sides[1], amounts[1]), sides[2], amounts[2]);
            }
            int count = 0;
            auto add = [&](Point piece) {
                fan[count].x = piece.x / piece.z + left;
                fan[count].y = piece.y / piece.z + top;
                fan[count++].distance = piece.z;
            };
            for (int i = 0; i < 4; ++i) {
                const Point from = ring[i], to = ring[(i + 1) % 4];
                const bool in_front = from.z >= kNearestDistance;
                if (in_front) {
                    add(from);
                }
                if (in_front != (to.z >= kNearestDistance)) {
                    Point cut = along(from, along(to, from, -1), (kNearestDistance - from.z) / (to.z - from.z));
                    cut.z = kNearestDistance;
                    add(cut);
                }
            }
            for (int i = 2; i < count; ++i) {
                add_triangle(fan[0], fan[i - 1], fan[i], true, mode, textured);
            }
        }
    }
    on_surface_ = false;
}

void GameRenderer::draw_line(const renderer::Shape& shape)
{
    const int count = std::min<int>(shape.corner_count, 4);
    const bool semi = shape.blend != 0;
    const int mode = semi ? (shape.blend - 1) & 3 : 0;
    // Depth code for lines because not everything has this for some god forsaken reason
    depth_test_ = shape.depth.test & 3;
    owner_ = shape.depth.owner & kOwnerBits;
    once_ = shape.depth.once;
    drawing_order_ = shape.depth.drawing_order || behind_3d_;
    for (int k = 0; k + 1 < count; ++k) {
        auto corner = [&](int i) {
            Vertex v{};
            v.x = shape.corners[i].x;
            v.y = shape.corners[i].y;
            v.distance = shape.corners[i].distance;
            v.color = shape.corners[i].color & kColorMask;
            return v;
        };
        const Vertex a = corner(k), b = corner(k + 1);
        // The PS1 draws one pixel across the line at each step, right of or below where it passes, both ends
        // included. That makes a band a pixel thick, reaching a pixel past the far corner.
        const float dx = b.x - a.x, dy = b.y - a.y;
        Vertex a0 = a, a1 = a, b0 = b, b1 = b;
        if (std::abs(dx) >= std::abs(dy)) {
            const float slope = dx != 0 ? dy / dx : 0.0f;
            const float start = dx >= 0 ? a.x : a.x + 1, end = dx >= 0 ? b.x + 1 : b.x;
            a0.x = a1.x = start;
            b0.x = b1.x = end;
            a0.y = a.y + (start - a.x) * slope;
            b0.y = a.y + (end - a.x) * slope;
            a1.y = a0.y + 1;
            b1.y = b0.y + 1;
        } else {
            const float slope = dx / dy;
            const float start = dy >= 0 ? a.y : a.y + 1, end = dy >= 0 ? b.y + 1 : b.y;
            a0.y = a1.y = start;
            b0.y = b1.y = end;
            a0.x = a.x + (start - a.y) * slope;
            b0.x = a.x + (end - a.y) * slope;
            a1.x = a0.x + 1;
            b1.x = b0.x + 1;
        }
        add_triangle(a0, a1, b0, semi, mode, false);
        add_triangle(a1, b0, b1, semi, mode, false);
    }
    depth_test_ = kNoDepthTest;
    owner_ = 0;
    once_ = false;
    drawing_order_ = false;
}

void GameRenderer::draw_sprite(const renderer::Shape& shape)
{
    if (shape.width == 0 || shape.height == 0) {
        return;
    }
    const renderer::DepthSettings& depth = shape.depth;
    const renderer::Corner& at = shape.corners[0];
    const bool textured = shape.texture != renderer::Texture::kNone, semi = shape.blend != 0;
    const float width = float(shape.width), height = float(shape.height);
    Vertex corner{at.x,
                  at.y,
                  at.color & kColorMask,
                  textured ? at.u : 0.0f,
                  textured ? at.v : 0.0f,
                  textured ? uint32_t(shape.page) | uint32_t(shape.palette) << kPaletteShift : 0u,
                  (textured ? kTexturedShape | kSprite : 0u) |
                      (shape.texture == renderer::Texture::kAsItIs ? kTextureAsItIs : 0u)};
    corner.distance = at.distance;
    const bool narrowed = textured && depth.narrow_to != 0 && depth.narrow_of != 0;
    if (textured) {
        // A sprite's corners in 4096ths of a PS1 pixel, which keep the far ones exact in a float, and the rest apart
        const float x = std::floor(corner.x * 4096) / 4096, y = std::floor(corner.y * 4096) / 4096;
        const float per_pixel = 4096.0f * 65536;
        corner.corner_rest = uint32_t((corner.x - x) * per_pixel) | uint32_t((corner.y - y) * per_pixel) << 16;
        corner.x = x;
        corner.y = y;
    }
    // Sprite depth because like lines not everything has this for some god forsaken reason AGAIN.
    corner.depth = 1;
    depth_test_ = depth.test & 3;
    owner_ = depth.owner & kOwnerBits;
    once_ = depth.once;
    drawing_order_ = depth.drawing_order || behind_3d_;
    Vertex top_right = corner, bottom_left = corner, bottom_right = corner;
    top_right.x += width;
    top_right.u += width;
    bottom_left.y += height;
    bottom_left.v += height;
    bottom_right.x += width;
    bottom_right.u += width;
    bottom_right.y += height;
    bottom_right.v += height;
    // The shader divides a pixel's steps by the pixels a texel takes, in floats. The steps stay under the sprite's
    // last texel times those pixels, and a sprite that could pass what the division tells for certain is drawn as
    // the rectangle it covers.
    const double narrowed_to = narrowed ? double(depth.narrow_to) : 1.0;
    bool fits = double(most_pixels_x_) * narrowed_to * double(bottom_right.u) <= kToldByFloats &&
                double(most_pixels_y_) * double(bottom_right.v) <= kToldByFloats;
    if (narrowed) {
        // The shader counts pixels and texels from each corner's own place, so a sprite whose numbers pass 32 bits
        // is drawn as a rectangle too
        const int64_t to = depth.narrow_to, of = depth.narrow_of;
        const int64_t toward = depth.narrow_toward;
        for (Vertex* each : {&corner, &top_right, &bottom_left, &bottom_right}) {
            const int64_t own = int64_t(each->x * 4096);
            fits = fits && std::abs(toward * 2048) * of + std::abs(own - toward * 2048) * to < (int64_t(1) << 30);
            each->own_x = int32_t(own);
            each->x = float(double(toward) / 2 + (double(each->x) - double(toward) / 2) * double(to) / double(of));
            each->flags |= kNarrowed;
            each->run_triangle = uint32_t(to) | uint32_t(of) << 8 | uint32_t(uint16_t(toward)) << 16;
        }
    }
    if (textured && !fits) {
        for (Vertex* each : {&corner, &top_right, &bottom_left, &bottom_right}) {
            each->flags &= ~(kSprite | kNarrowed);
            each->run_triangle = 0;
        }
        rectangle_ = true;
    }
    const int mode = semi ? (shape.blend - 1) & 3 : 0;
    add_triangle(corner, top_right, bottom_left, semi, mode, textured);
    add_triangle(top_right, bottom_left, bottom_right, semi, mode, textured);
    rectangle_ = false;
    depth_test_ = kNoDepthTest;
    owner_ = 0;
    once_ = false;
    drawing_order_ = false;
}

void GameRenderer::clear(Rect given, uint32_t color)
{
    const Rect area = intersect(given, kPlaces);
    if (area.empty()) {
        return;
    }
    draw_batch();
    const VkClearColorValue value{{float(color & 0xFF) / 255.0f, float((color >> 8) & 0xFF) / 255.0f,
                                   float((color >> 16) & 0xFF) / 255.0f, 0.0f}};
    // Clears the part of each frame and copy it reaches, unless another drawn texture lies on top there
    for (int k = 0; k < kTargets; ++k) {
        const Rect part = intersect(area, targets_[k].area);
        if (!targets_[k].live || part.empty()) {
            continue;
        }
        if (const int top = textures_.on_top(part); top >= 0 && top != k) {
            continue;
        }
        // As a frame starts it is cleared where it is drawn into, in the drawing pass
        bool cleared = false;
        if (k == drawn_frame_) {
            pass_clear_ = &value;
            cover(part);
            cleared = pass_clear_ == nullptr;
            pass_clear_ = nullptr;
        }
        mark_time(kTimed2d);
        if (cleared) {
            drew_into(k, part);
            continue;
        }
        if (drawing_ && target_ == k) {
            VkClearAttachment attachment{};
            attachment.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            attachment.colorAttachment = 0;
            attachment.clearValue.color = value;
            VkClearRect rect{};
            rect.rect = to_pixels(k, part);
            rect.layerCount = 1;
            vkCmdClearAttachments(commands_, 1, &attachment, 1, &rect);
        } else {
            end_drawing();
            begin_commands();
            full_barrier();
            clear_area(targets_[k].image, to_pixels(k, part), value);
            full_barrier();
        }
        drew_into(k, part);
    }
    frame_read_run_ = false;
}

void GameRenderer::ripple(Rect given, uint32_t tint, int amount, bool by_factor, int position)
{
    const Rect frame = intersect(given, kPlaces);
    const int target = frame_for(frame);
    if (target < 0) {
        return;
    }
    // The lines come from the finished frame, and go over all of it whatever the drawing area, in a pass of its own
    end_drawing();
    copy_frame_to_read(target);
    if (read_copy_of_ != target) {
        return;
    }
    read_from(kReadCopy);
    const RenderTarget into = render_target(target);
    Vertex corner{};
    corner.color = tint & kColorMask;
    corner.texture = uint32_t(frame.y) | uint32_t(position / 128) << kRippleLineShift |
                     uint32_t(position % 128) << kRippleStepShift | (by_factor ? kRippleByFactor : 0u) |
                     (uint32_t(amount) & 0xFF) << kRippleAmountShift;
    corner.flags = uint32_t(frame.height) << kRippleHeightShift;
    Vertex top_left = corner, top_right = corner, bottom_left = corner, bottom_right = corner;
    top_left.x = bottom_left.x = float(frame.x);
    top_right.x = bottom_right.x = float(frame.x + frame.width);
    top_left.y = top_right.y = float(frame.y);
    bottom_left.y = bottom_right.y = float(frame.y + frame.height);
    const Vertex corners[6] = {top_left, top_right, bottom_left, top_right, bottom_left, bottom_right};
    if (vertices_used_ + sizeof(corners) > vertices_.size) {
        finish();  // the vertex buffer is full, so what there is is sent and it starts over
    }
    begin_commands();
    full_barrier();  // the frame's copy is read below
    std::memcpy(vertices_.mapped + vertices_used_, corners, sizeof(corners));
    target_ = target;
    const VkRect2D area = to_pixels(target, frame);
    DrawingPass pass{area};
    pass.colors[0] = pass_image(targets_[target].image);
    mark_time(kTimed2d);
    device_->begin_pass(commands_, pass);
    const VkViewport viewport = into.viewport();
    vkCmdSetViewport(commands_, 0, 1, &viewport);
    vkCmdSetScissor(commands_, 0, 1, &area);
    const VkDescriptorSet sets[2] = {descriptor_set_, read_copy_set_};
    vkCmdBindDescriptorSets(commands_, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_layout_, 0, 2, sets, 0, nullptr);
    vkCmdBindPipeline(commands_, VK_PIPELINE_BIND_POINT_GRAPHICS, wave_pipeline_);
    state_known_ = false;
    push_settings(Batch{}, false);
    vkCmdDraw(commands_, 6, 1, uint32_t(vertices_used_ / sizeof(Vertex)), 0);
    device_->end_pass(commands_);
    vertices_used_ += sizeof(corners);
    full_barrier();
    frame_read_run_ = false;
    drew_into(target, frame);
    scissor_changed_ = true;
}

bool GameRenderer::text_style(const renderer::TextLine& line, TextStyle& style) const
{
    // Made for the pixels of the frame drawn into, so a line comes out as wide as measured at any scale
    style.scale_x = targets_[drawn_frame_].scale_x.value();
    style.scale_y = targets_[drawn_frame_].scale_y.value();
    style.pixel_size = line.size * style.scale_y;
    style.size_key = uint64_t(std::lround(style.pixel_size * kSizeSteps));
    style.weight = line.weight & kWeightMask;
    style.stretch = int(std::lround(line.squeeze * style.scale_x / style.scale_y * kStretchSteps));
    if (style.size_key == 0 || style.size_key > kLargestSizeKey || style.stretch <= 0 ||
        style.stretch > kLargestStretch) {
        return false;
    }
    style.range = kLetterRange * style.pixel_size;
    // The thicker strokes and the border, from parts of the size to 255ths of the range
    auto of_range = [](float amount) {
        return std::min(kRangeSteps, uint32_t(std::lround(amount / kLetterRange * float(kRangeSteps))));
    };
    style.flags = kLetter | of_range(line.thicker) << kThickerShift | of_range(line.border) << kBorderShift;
    style.border = line.border_color & kColorMask;
    return true;
}

uint64_t GameRenderer::letter_key(const TextStyle& style, uint32_t character)
{
    return uint64_t(character) << kCharacterShift | uint64_t(style.weight) << kWeightShift |
           style.size_key << kSizeKeyShift | uint64_t(style.stretch);
}

// The letters drawn for the first time are made and go into the atlas together. When it is full, what was drawn from
// it is drawn and it starts over.
void GameRenderer::make_new_letters(const TextStyle& style)
{
    new_letters_.clear();
    for (int attempt = 0;; ++attempt) {
        for (const uint32_t character : text_characters_) {
            const uint64_t key = letter_key(style, character);
            if (placed_letters_.count(key) != 0 || std::any_of(new_letters_.begin(), new_letters_.end(),
                                                               [&](const NewLetter& n) { return n.key == key; })) {
                continue;
            }
            NewLetter& made = new_letters_.emplace_back();
            made.key = key;
            Letter& letter = made.letter;
            if (!letter_source_(character, style.weight, style.pixel_size, float(style.stretch) / kStretchSteps,
                                style.range, letter) ||
                letter.width < 0 || letter.height < 0 ||
                letter.distances.size() < size_t(letter.width) * size_t(letter.height)) {
                letter = {};
            } else if (size_t(letter.width) * size_t(letter.height) > staging_.size) {
                letter.width = letter.height = 0;
            }
        }
        bool room = true;
        for (NewLetter& n : new_letters_) {
            if (n.letter.width > 0 && n.letter.height > 0 &&
                !find_letter_room(n.letter.width, n.letter.height, n.x, n.y)) {
                room = false;
                if (attempt > 0) {
                    n.letter.width = n.letter.height = 0;  // larger than the whole atlas
                }
            }
        }
        if (room || attempt > 0) {
            break;
        }
        end_drawing();
        start_letters_over();
    }
}

// `pending` counts the staging bytes after staging_used_ that the copies in letter_copies_ take
void GameRenderer::send_letter_copies(size_t& pending)
{
    if (letter_copies_.empty()) {
        return;
    }
    full_barrier();
    if (letters_to_clear_) {
        const VkClearColorValue empty{};
        const VkImageSubresourceRange whole{VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        vkCmdClearColorImage(commands_, letters_.image, VK_IMAGE_LAYOUT_GENERAL, &empty, 1, &whole);
        full_barrier();
        letters_to_clear_ = false;
    }
    vkCmdCopyBufferToImage(commands_, staging_.buffer, letters_.image, VK_IMAGE_LAYOUT_GENERAL,
                           uint32_t(letter_copies_.size()), letter_copies_.data());
    full_barrier();
    staging_used_ = (staging_used_ + pending + kStagingAlignment - 1) & ~(kStagingAlignment - 1);
    pending = 0;
    letter_copies_.clear();
}

void GameRenderer::upload_new_letters()
{
    size_t pending = 0;
    const float atlas = float(letters_size_);
    for (const NewLetter& n : new_letters_) {
        const size_t bytes = size_t(n.letter.width) * size_t(n.letter.height);
        if (bytes > 0) {
            if (staging_used_ + pending + bytes > staging_.size) {
                send_letter_copies(pending);
                finish();
            }
            if (letter_copies_.empty()) {
                end_drawing();
                begin_commands();
                mark_time(kTimedUploads);
            }
            std::memcpy(staging_.mapped + staging_used_ + pending, n.letter.distances.data(), bytes);
            VkBufferImageCopy region{};
            region.bufferOffset = staging_used_ + pending;
            region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            region.imageOffset = {n.x, n.y, 0};
            region.imageExtent = {uint32_t(n.letter.width), uint32_t(n.letter.height), 1};
            letter_copies_.push_back(region);
            pending += bytes;
        }
        // Each pixel of a letter drawn at its own size takes the middle of a texel
        PlacedLetter& placed = placed_letters_[n.key];
        placed = {(float(n.x) + kTexelMiddle) / atlas,
                  (float(n.y) + kTexelMiddle) / atlas,
                  (float(n.x + n.letter.width) + kTexelMiddle) / atlas,
                  (float(n.y + n.letter.height) + kTexelMiddle) / atlas,
                  n.letter.width,
                  n.letter.height,
                  n.letter.left,
                  n.letter.top,
                  n.letter.advance};
    }
    send_letter_copies(pending);
}

void GameRenderer::draw_letters(const renderer::TextLine& line, const TextStyle& style)
{
    // The pen and the baseline go on the frame's pixels, where the letters' pixels are the atlas's
    const uint32_t color = line.color & kColorMask;
    float pen = line.x * style.scale_x;
    const float baseline = std::round(line.y * style.scale_y);
    float left = kBeyondFrame, top = kBeyondFrame, right = -kBeyondFrame, bottom = -kBeyondFrame;
    for (const uint32_t character : text_characters_) {
        const auto found = placed_letters_.find(letter_key(style, character));
        if (found == placed_letters_.end()) {
            continue;
        }
        const PlacedLetter& letter = found->second;
        if (letter.width > 0 && letter.height > 0) {
            const float x0 = (std::round(pen) + letter.left) / style.scale_x;
            const float y0 = (baseline + letter.top) / style.scale_y;
            const float x1 = x0 + float(letter.width) / style.scale_x;
            const float y1 = y0 + float(letter.height) / style.scale_y;
            const Vertex top_left{x0, y0, color, letter.u0, letter.v0, style.border, style.flags};
            Vertex top_right = top_left, bottom_left = top_left, bottom_right = top_left;
            top_right.x = bottom_right.x = x1;
            top_right.u = bottom_right.u = letter.u1;
            bottom_left.y = bottom_right.y = y1;
            bottom_left.v = bottom_right.v = letter.v1;
            add_letter_triangle(top_left, top_right, bottom_left);
            add_letter_triangle(top_right, bottom_left, bottom_right);
            left = std::min(left, x0);
            top = std::min(top, y0);
            right = std::max(right, x1);
            bottom = std::max(bottom, y1);
        }
        pen += letter.advance;
    }
    if (right > left) {
        const int x = int(std::floor(left)), y = int(std::floor(top));
        frame_read_run_ = false;
        drew_into(drawn_frame_,
                  intersect({x, y, int(right) - x + kEdgePixels, int(bottom) - y + kEdgePixels}, drawing_area()));
    }
}

void GameRenderer::draw_text(const renderer::TextLine& line, uint32_t count, std::span<const uint32_t> characters)
{
    if (!letter_source_ || characters.size() < (size_t(count) + 1) / 2) {
        return;
    }
    if (drawn_frame_ < 0) {
        return;
    }
    TextStyle style;
    if (!text_style(line, style)) {
        return;
    }
    text_characters_.clear();
    for (uint32_t i = 0; i < count; ++i) {
        if (const uint32_t character = characters[i / 2] >> (i % 2 * kCharacterBits) & kCharacterMask; character != 0) {
            text_characters_.push_back(character);
        }
    }
    make_new_letters(style);
    upload_new_letters();
    draw_letters(line, style);
}

void GameRenderer::start_letters_over()
{
    placed_letters_.clear();
    letters_x_ = letters_y_ = letters_row_height_ = 0;
    letters_to_clear_ = true;
}

bool GameRenderer::find_letter_room(int width, int height, int& x, int& y)
{
    // Row by row, a pixel apart
    if (width + 1 > letters_size_ || height + 1 > letters_size_) {
        return false;
    }
    if (letters_x_ + width + 1 > letters_size_) {
        letters_x_ = 0;
        letters_y_ += letters_row_height_;
        letters_row_height_ = 0;
    }
    if (letters_y_ + height + 1 > letters_size_) {
        return false;
    }
    x = letters_x_;
    y = letters_y_;
    letters_x_ += width + 1;
    letters_row_height_ = std::max(letters_row_height_, height + 1);
    return true;
}

void GameRenderer::add_letter_triangle(const Vertex& a, const Vertex& b, const Vertex& c)
{
    const Batch letters{kCoverage};
    if (batch_vertex_count_ != 0 && (batch_ != letters || two_passes_)) {
        draw_batch();
    }
    batch_ = letters;
    batch_plain_ = false;
    second_pass_ = {};
    two_passes_ = false;
    if (vertices_used_ + (batch_vertex_count_ + 3) * sizeof(Vertex) > vertices_.size) {
        finish();
    }
    Vertex corners[3] = {a, b, c};
    for (Vertex& corner : corners) {
        corner.table_place = table_place_;
    }
    std::memcpy(vertices_.mapped + vertices_used_ + batch_vertex_count_ * sizeof(Vertex), corners, sizeof(corners));
    batch_vertex_count_ += 3;
    batch_bounds_.push_back(bounds_of(a, b, c));
}

void GameRenderer::draw_band(uint32_t color, std::span<const uint32_t> places)
{
    const size_t corners = places.size() / 4;
    if (drawn_frame_ < 0 || corners < 3 || corners > renderer::kBandCorners) {
        return;
    }
    draw_batch();
    const size_t vertex_bytes = 6 * corners * sizeof(Vertex), line_bytes = 6 * corners * sizeof(float);
    if (vertices_used_ + vertex_bytes > vertices_.size || tables_used_ + line_bytes > tables_.size) {
        finish();
    }
    // In the frame's pixels from its corner, as the shader counts them
    const OwnTarget& target = targets_[drawn_frame_];
    const float scale_x = target.scale_x.value(), scale_y = target.scale_y.value();
    struct Point {
        float x, y;
    };
    Point outlines[2][renderer::kBandCorners];
    for (size_t k = 0; k < 2 * corners; ++k) {
        float place[2];
        std::memcpy(place, &places[2 * k], sizeof(place));
        outlines[k / corners][k % corners] = {(place[0] - float(target.area.x)) * scale_x,
                                              (place[1] - float(target.area.y)) * scale_y};
    }
    // Each edge's line as share_inside reads it, the band on its inner side; an edge without length cuts nothing
    struct Line {
        float x = 0, y = 0, at = 1;
        bool cuts = false;
    };
    Line lines[2][renderer::kBandCorners];
    for (int side = 0; side < 2; ++side) {
        for (size_t i = 0; i < corners; ++i) {
            const size_t next = (i + 1) % corners;
            const Point from = outlines[side][i], to = outlines[side][next];
            const float length = std::hypot(to.x - from.x, to.y - from.y);
            if (length == 0) {
                continue;
            }
            Line& line = lines[side][i];
            line.cuts = true;
            line.x = (from.y - to.y) / length;
            line.y = (to.x - from.x) / length;
            const Point other = outlines[1 - side][i], other_next = outlines[1 - side][next];
            if (line.x * (other.x + other_next.x - 2 * from.x) + line.y * (other.y + other_next.y - 2 * from.y) < 0) {
                line.x = -line.x;
                line.y = -line.y;
            }
            line.at = -(line.x * from.x + line.y * from.y);
        }
    }
    // The triangles reach every pixel the band touches. A pixel is drawn when its corner lies inside them, so each
    // line moves out by the pixel's reach that way, and a 16th more, the coarsest grid Vulkan lets a card put corners
    // on.
    auto reach = [](const Line& line) {
        return line.cuts ? std::max(line.x, 0.0f) + std::max(line.y, 0.0f) + 1.0f / 16 : 0.0f;
    };
    Point moved[2][renderer::kBandCorners];
    for (int side = 0; side < 2; ++side) {
        for (size_t i = 0; i < corners; ++i) {
            const Line& before = lines[side][(i + corners - 1) % corners];
            const Line& after = lines[side][i];
            const float out_before = reach(before), out_after = reach(after);
            const float turn = before.x * after.y - before.y * after.x;
            Point move{-(out_before * before.x + out_after * after.x), -(out_before * before.y + out_after * after.y)};
            if (turn != 0) {
                move = {(out_after * before.y - out_before * after.y) / turn,
                        (out_before * after.x - out_after * before.x) / turn};
            } else if (before.cuts && after.cuts) {
                move = {move.x / 2, move.y / 2};
            }
            moved[side][i] = {(outlines[side][i].x + move.x) / scale_x + float(target.area.x),
                              (outlines[side][i].y + move.y) / scale_y + float(target.area.y)};
        }
    }
    Vertex made[6 * renderer::kBandCorners]{};
    float tabled[6 * renderer::kBandCorners];
    Bounds bounds{1e30f, 1e30f, -1e30f, -1e30f};
    for (size_t i = 0; i < corners; ++i) {
        const size_t next = (i + 1) % corners;
        const Point around[6] = {moved[0][i], moved[0][next], moved[1][i], moved[1][i], moved[0][next], moved[1][next]};
        const float two_lines[6] = {lines[1][i].x, lines[1][i].y, lines[1][i].at,
                                    lines[0][i].x, lines[0][i].y, lines[0][i].at};
        std::copy_n(two_lines, 6, tabled + 6 * i);
        for (size_t k = 0; k < 6; ++k) {
            Vertex& corner = made[6 * i + k];
            corner.x = around[k].x;
            corner.y = around[k].y;
            corner.color = color & kColorMask;
            corner.flags = kBand;
            corner.table_place = table_place_;
            corner.texture_measures = uint32_t(tables_used_ / 4 + 6 * i);
            bounds = {std::min(bounds.left, corner.x), std::min(bounds.top, corner.y), std::max(bounds.right, corner.x),
                      std::max(bounds.bottom, corner.y)};
        }
    }
    std::memcpy(vertices_.mapped + vertices_used_, made, vertex_bytes);
    std::memcpy(tables_.mapped + tables_used_, tabled, line_bytes);
    tables_used_ += line_bytes;
    // The pixels it covers whole are drawn as any opaque shape's, then the ones it covers in part by their share
    batch_ = batch_for(kOpaque, 1);
    second_pass_ = batch_;
    second_pass_.blend = kCoverage;
    second_pass_.texel_filter = 2;
    two_passes_ = true;
    batch_plain_ = false;
    batch_vertex_count_ = 6 * corners;
    draw_batch();
    frame_read_run_ = false;
    const Rect area = drawing_area();
    const int x = int(std::floor(bounds.left)), y = int(std::floor(bounds.top));
    drew_into(drawn_frame_,
              intersect({x, y, int(std::ceil(bounds.right)) - x, int(std::ceil(bounds.bottom)) - y}, area));
}

void GameRenderer::set_fog(const uint8_t levels[32], int map_shift, int game_limit, int far_limit)
{
    if (elsewhere()) {
        std::array<uint8_t, 32> copy;
        std::copy_n(levels, copy.size(), copy.begin());
        thread_->post([=, this] { set_fog(copy.data(), map_shift, game_limit, far_limit); });
        return;
    }
    uint32_t packed[4] = {};
    for (int i = 0; i < 32; ++i) {
        packed[i / kFogLevelsPerWord] |= uint32_t(levels[i] & kFogLevelMask) << (i % kFogLevelsPerWord * kFogLevelBits);
    }
    if (std::memcmp(packed, fog_levels_, sizeof(packed)) != 0 || uint32_t(map_shift) != fog_map_shift_ ||
        uint32_t(game_limit) != fog_game_limit_ || uint32_t(far_limit) != fog_far_limit_) {
        draw_batch();  // the setting is part of each batch's drawing
        std::memcpy(fog_levels_, packed, sizeof(packed));
        fog_map_shift_ = uint32_t(map_shift);
        fog_game_limit_ = uint32_t(game_limit);
        fog_far_limit_ = uint32_t(far_limit);
    }
}

void GameRenderer::set_fog_color(const float color[3], const float strength[8])
{
    if (elsewhere()) {
        std::array<float, 3> color_copy;
        std::array<float, 8> strength_copy;
        std::copy_n(color, color_copy.size(), color_copy.begin());
        std::copy_n(strength, strength_copy.size(), strength_copy.begin());
        thread_->post([=, this] { set_fog_color(color_copy.data(), strength_copy.data()); });
        return;
    }
    auto byte = [](float value) { return uint32_t(std::lround(std::clamp(value, 0.0f, 1.0f) * 255.0f)); };
    const uint32_t packed_color = byte(color[0] / 255) | byte(color[1] / 255) << 8 | byte(color[2] / 255) << 16;
    uint32_t packed[2] = {};
    for (int step = 0; step < 8; ++step) {
        packed[step / 4] |= byte(strength[step]) << (step % 4 * 8);
    }
    if (packed_color != fog_color_ || packed[0] != fog_strengths_[0] || packed[1] != fog_strengths_[1]) {
        draw_batch();  // the setting is part of each batch's drawing
        fog_color_ = packed_color;
        fog_strengths_[0] = packed[0];
        fog_strengths_[1] = packed[1];
    }
}

void GameRenderer::begin_3d(Rect within, bool keeps_places)
{
    // The frame's first pass cleared for this 3D and goes on
    const bool cleared = coming_3d_cleared_ && drawn_frame_ == coming_3d_frame_;
    if (!solid_part_ || keeps_places != keeps_places_) {
        if (cleared) {
            draw_batch();
        } else if (keeps_places && !places_from_start_) {
            ready_places();
        } else {
            end_drawing();
        }
        solid_part_ = true;
        keeps_places_ = keeps_places;
    }
    coming_3d_ = {};
    coming_3d_cleared_ = false;
    places_from_start_ = false;
    reading_depths_ = false;
    has_depths_ = true;
    table_place_ = renderer::kNoTablePlace;
    shared_planes_.clear();
    surface_count_ = 0;
    const Rect area = intersect(within, kPlaces);
    if (area.width <= 0 || area.height <= 0 || cleared) {
        return;
    }
    draw_batch();
    close_pass();
    pass_clears_3d_ = area;
    begin_drawing();
    pass_clears_3d_ = {};
}

void GameRenderer::expect_3d(renderer::List::Reader ahead, Rect frame)
{
    using Call = renderer::List::Call;
    coming_3d_ = {};
    coming_3d_cleared_ = false;
    places_from_start_ = false;
    bool drawn_before = false;
    for (ahead.next(); !ahead.done() && ahead.call() != Call::kFrame; ahead.next()) {
        if (ahead.call() == Call::kShape || ahead.call() == Call::kText || ahead.call() == Call::kBand) {
            drawn_before = true;
        } else if (ahead.call() == Call::kBegin3d) {
            const bool keeps_places = ahead.word(4) != 0;
            // What is drawn before the 3D has no second color target, so the places wait for the 3D's own pass
            if (keeps_places && drawn_before) {
                return;
            }
            coming_3d_ = intersect(ahead.rect(0), kPlaces);
            coming_3d_frame_ = frame_for(frame);
            has_depths_ = true;
            reading_depths_ = false;
            if (keeps_places && !(solid_part_ && keeps_places_)) {
                ready_places();
            }
            places_from_start_ = keeps_places;
            return;
        }
    }
}

void GameRenderer::ready_places()
{
    end_drawing();
    begin_commands();
    full_barrier();
}

void GameRenderer::copy(Rect given, int x, int y)
{
    const Rect from = intersect(given, kPlaces);
    const Rect to = intersect({x, y, from.width, from.height}, kPlaces);
    if (to.empty()) {
        return;
    }
    // Loaded textures are copied among themselves, a drawn texture from its render target
    const Rect taken{from.x, from.y, to.width, to.height};
    const int target = textures_.on_top(taken);
    if (target >= 0) {
        copy_from_target(target, taken, to);
    } else {
        loaded(to, textures_.copy(from, to));
    }
}

void GameRenderer::copy_from_target(int from_target, Rect from, Rect to)
{
    if (!targets_[from_target].area.holds(from)) {
        static bool reported = false;
        if (!reported) {
            reported = true;
            SDL_Log("A copy from (%d, %d) takes from more than one frame or copy, so it isn't made", from.x,
                    from.y);
        }
        return;
    }
    end_drawing();
    RenderTarget taken = render_target(from_target);
    const int frame = textures_.on_top(to);
    const bool into_frame = frame >= 0 && frame < kFrames && targets_[frame].area.holds(to);
    const int into = into_frame ? frame : keep_copy(to, taken.scale_x, taken.scale_y);
    if (into < 0) {
        return;
    }
    // A copy within one frame goes through the frame's copy, since the areas may overlap
    if (into == from_target) {
        if (into >= kFrames) {
            return;
        }
        copy_frame_to_read(into);
        taken = taken.with(read_copy_, read_copy_set_);
    }
    begin_commands();
    full_barrier();
    mark_time(kTimedCopies);
    const Transfer part{from, to};
    record_transfers(taken, render_target(into), {&part, 1});
    full_barrier();
    frame_read_run_ = false;
    if (into_frame) {
        drew_into(into, to);
    } else {
        drawn_over_frames(to, into);
    }
}

int GameRenderer::keep_copy(Rect area, Scale scale_x, Scale scale_y)
{
    const uint32_t width = uint32_t(scale_x.edge(int64_t(area.width) * 256));
    const uint32_t height = uint32_t(scale_y.edge(int64_t(area.height) * 256));
    // The one kept there before at this scale, else a spare one
    int k = spare_target(kFrames, kTargets);
    for (int other = kFrames; other < kTargets; ++other) {
        const OwnTarget& kept = targets_[other];
        if (kept.live && kept.area == area && kept.image.width == width && kept.image.height == height) {
            k = other;
        }
    }
    OwnTarget& kept = targets_[k];
    if (!size_image(kept.image, width, height, kTargetUsage, VK_FORMAT_R8G8B8A8_UNORM, kept.read_set)) {
        return -1;
    }
    textures_.forget_drawn(k);
    kept.area = area;
    kept.scale_x = scale_x;
    kept.scale_y = scale_y;
    kept.live = true;
    kept.used = ++targets_used_;
    return k;
}

void GameRenderer::keep_area(Rect area)
{
    if (elsewhere()) {
        thread_->post([this, area] { keep_area(area); });
        return;
    }
    kept_area_ = {};
    const int frame = frame_for(intersect(area, kPlaces));
    if (frame < 0) {
        return;
    }
    end_drawing();
    if (!size_image(kept_, targets_[frame].image.width, targets_[frame].image.height, kCopied)) {
        return;
    }
    begin_commands();
    kept_area_ = intersect(area, kPlaces);
    full_barrier();
    mark_time(kTimedCopies);
    const RenderTarget kept = render_target(frame).with(kept_);
    const Transfer whole{kept_area_, kept_area_};
    record_transfers(render_target(frame), kept, {&whole, 1});
    full_barrier();
}

void GameRenderer::restore_area()
{
    if (elsewhere()) {
        thread_->post([this] { restore_area(); });
        return;
    }
    const int frame = frame_for(kept_area_);
    if (frame < 0) {
        return;
    }
    end_drawing();
    begin_commands();
    full_barrier();
    mark_time(kTimedCopies);
    const RenderTarget kept = render_target(frame).with(kept_);
    const Transfer whole{kept_area_, kept_area_};
    record_transfers(kept, render_target(frame), {&whole, 1});
    full_barrier();
    frame_read_run_ = false;
    drew_into(frame, kept_area_);
}

void GameRenderer::upload(Rect area, const uint16_t* pixels)
{
    GameTextures::Colors colors = colors_inside(area, pixels, to_rgba8);
    if (area.empty()) {
        return;
    }
    game_thread_textures_.load(area, colors);
    if (elsewhere()) {
        thread_->post([this, area, colors = std::move(colors)] { load(area, colors); });
        return;
    }
    load(area, std::move(colors));
}

void GameRenderer::load(Rect area, GameTextures::Colors colors)
{
    if (!area.empty()) {
        loaded(area, textures_.load(area, std::move(colors)));
    }
}

void GameRenderer::read_back(Rect area, uint16_t* pixels)
{
    if (elsewhere()) {
        thread_->post([this, area, pixels] { read_back(area, pixels); });
        thread_->wait();
        return;
    }
    area = intersect(area, kPlaces);
    if (area.empty()) {
        return;
    }
    std::vector<uint32_t> colors(size_t(area.width) * size_t(area.height));
    read_on_top(area, colors.data());
    std::transform(colors.begin(), colors.end(), pixels, from_rgba8);
}

void GameRenderer::read_on_top(const Rect& area, uint32_t* colors)
{
    textures_.read(area, colors);
    textures_.on_top(area, on_top_);
    for (int k = 0; k < kTargets; ++k) {
        // The part of the area where this target's drawn textures lie on top
        int left = area.width, right = 0, top = area.height, bottom = 0;
        for (int y = 0; y < area.height; ++y) {
            for (int x = 0; x < area.width; ++x) {
                if (on_top_[size_t(y) * size_t(area.width) + size_t(x)] == k) {
                    left = std::min(left, x);
                    right = std::max(right, x + 1);
                    top = std::min(top, y);
                    bottom = y + 1;
                }
            }
        }
        if (right <= left || !targets_[k].live) {
            continue;
        }
        // One sample of each PS1 pixel, the first pixel of its block, from the first row of each block
        const OwnTarget& own = targets_[k];
        auto pixel_x = [&](int x) { return (area.x + x - own.area.x) * own.scale_x.pixels / own.scale_x.per; };
        auto pixel_y = [&](int y) { return (area.y + y - own.area.y) * own.scale_y.pixels / own.scale_y.per; };
        const int first_x = pixel_x(left), row_pixels = pixel_x(right - 1) - first_x + 1;
        const int band = std::max(1, int(staging_.size / (size_t(row_pixels) * 4)));
        for (int first = top; first < bottom; first += band) {
            const int rows = std::min(band, bottom - first);
            finish();
            begin_commands();
            full_barrier();
            read_regions_.clear();
            for (int y = 0; y < rows; ++y) {
                VkBufferImageCopy row{};
                row.bufferOffset = VkDeviceSize(y) * VkDeviceSize(row_pixels) * 4;
                row.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
                row.imageOffset = {first_x, pixel_y(first + y), 0};
                row.imageExtent = {uint32_t(row_pixels), 1, 1};
                read_regions_.push_back(row);
            }
            mark_time(kTimedReadBack);
            vkCmdCopyImageToBuffer(commands_, own.image.image, VK_IMAGE_LAYOUT_GENERAL, staging_.buffer,
                                   uint32_t(read_regions_.size()), read_regions_.data());
            full_barrier();
            finish_and_wait();
            const uint32_t* in = reinterpret_cast<const uint32_t*>(staging_.mapped);
            for (int y = first; y < first + rows; ++y) {
                for (int x = left; x < right; ++x) {
                    const size_t at = size_t(y) * size_t(area.width) + size_t(x);
                    if (on_top_[at] == k) {
                        // The PS1 pixel's 16 bits, as a loaded texture has them
                        colors[at] = to_rgba8(
                            from_rgba8(in[size_t(y - first) * size_t(row_pixels) + size_t(pixel_x(x) - first_x)]));
                    }
                }
            }
        }
    }
}

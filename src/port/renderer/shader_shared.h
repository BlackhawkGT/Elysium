#pragma once
// The numbers the renderer and its shaders share. Each shader starts with them under the same names.
#include "renderer/drawing_list.h"

#include <cstdint>

namespace shader_shared {

// A vertex's flags
constexpr uint32_t kTexturedShape = 1;
// The texture's colors are drawn as they are, not shaded
constexpr uint32_t kTextureAsItIs = 2;
constexpr uint32_t kFog = 4;
constexpr uint32_t kLetter = 8;
constexpr uint32_t kSprite = 16;
constexpr uint32_t kTextureMeasures = 32;
// The same whole texture coordinate at every corner, across and down
constexpr uint32_t kSameAcross = 64;
constexpr uint32_t kSameDown = 128;
// A sprite narrowed across
constexpr uint32_t kNarrowed = 256;
// A 15-bit shape that reads the loaded textures alone
constexpr uint32_t kLoadedTexels = 512;
// A band with smooth edges
constexpr uint32_t kBand = 1024;
// A decal's steps from the surface it lies on, in the flags' top byte
constexpr uint32_t kDecalShift = 24;
// A letter's strokes and border take 8 bits each of the flags, in 255ths of the letter's range
constexpr uint32_t kThickerShift = 8, kBorderShift = 16;
constexpr uint32_t kRangeSteps = 255;

// A vertex's texture word keeps the PS1's texture page word in its low half and the layer above it
constexpr uint32_t kLayerShift = 16;
// In place of a layer, for a 15-bit shape that reads no loaded texture
constexpr uint32_t kNoLayer = 0x3FF;
// A texture page's place, in steps of 64 pixels across and 256 lines down
constexpr uint32_t kPageColumnBits = 0xF, kPageRowShift = 4;
constexpr int kPageColumnWidth = 64, kTexturePageSize = 256;
// A texture page's color depth
constexpr uint32_t kDepthShift = 7, kDepthBits = 0x3;
constexpr uint32_t kDepth4Bit = 0, kDepth8Bit = 1, kDepth15Bit = 2;

// A run triangle's page, x | y << 12 in PS1 pixels, with the layer of its loaded textures above them
constexpr uint32_t kRunRowShift = 12, kRunLayerShift = 22;
// A run triangle's shading starts with its color
constexpr uint32_t kShadingAsItIs = 1u << 24;
constexpr uint32_t kShadingBlends = 1u << 25;
constexpr uint32_t kShadingBlendShift = 26, kShadingBlendBits = 0x7;
constexpr uint32_t kShadingSetsMask = 1u << 29;

// A longer strip's layer, with the page it lies on when that isn't the shape's
constexpr uint32_t kStripLayerBits = 0xFF, kStripPageShift = 8;
constexpr uint32_t kStripOnOtherPage = 1u << 31;
// The strip lies on more than one page, so it moves only with the game's frames
constexpr uint32_t kStripOnTwoPages = 1u << 30;

// Which texels a batch draws
constexpr uint32_t kAllTexels = 0, kOpaqueTexels = 1, kSeeThroughTexels = 2;

// A batch's blend, half and half, adding, taking away or adding a quarter for the see-through ones
enum Blend { kOpaque, kAverage, kAdd, kSubtract, kAddQuarter };

// How a see-through shape keeps the game's drawing order, and the sky behind the 3D at the farthest depth
constexpr uint32_t kNoDrawingOrder = 0, kDrawingOrder = 1, kDrawingOrderAndDepth = 2, kSkyBehind3D = 3;

// A scrolled strip's place, size and window, x | y << 16 but for the size, which also has the first row of a strip
// whose rows go round
constexpr uint32_t kStripPlaceBits = 0x3FF, kStripHeightShift = 10;
constexpr uint32_t kStripRoundRowShift = 20, kStripRoundRowBits = 0x1FF;
constexpr uint32_t kStripRowsGoRound = 1u << 31;

// The screen ripple's texture word holds the frame's top line, the wave's place in whole lines and 128ths and the
// amount, and its flags hold the frame's height
constexpr uint32_t kRippleTopBits = 0x1FF, kRippleLineShift = 9, kRippleStepShift = 17, kRippleLineBits = 0x7F;
constexpr uint32_t kRippleByFactor = 1u << 16, kRippleAmountShift = 24;
constexpr uint32_t kRippleHeightShift = 8, kRippleHeightBits = 0x3FF;

// The smooth fog's palette step for each of its 32 distances
constexpr uint32_t kFogLevelBits = 4, kFogLevelMask = 0xF, kFogLevelsPerWord = 8;

// A run's table starts with where its cells start, how many there are across and down, its triangles, its drawing
// area's corners and where its triangles' words start
constexpr uint32_t kRunFirstColumn = 0, kRunFirstRow = 1, kRunColumns = 2, kRunRows = 3, kRunTriangleCount = 4;
constexpr uint32_t kRunAreaStart = 5, kRunAreaEnd = 6, kRunTrianglesStart = 7, kRunHeaderWords = 8;
// Its cells are 8 x 8 PS1 pixels
constexpr uint32_t kRunCellShift = 3;
// A run triangle's words, its corners and texture coordinates (x and y, u and v) as floats
constexpr uint32_t kRunCorners = 0, kRunTexcoords = 6, kRunPage = 12, kRunOwnEdges = 13, kRunShading = 14;
constexpr uint32_t kRunMeasures = 15, kRunTriangleWords = 25;

struct Named {
    const char* name;
    uint32_t value;
};

constexpr Named kAll[] = {
    {"kTexturedShape", kTexturedShape},
    {"kTextureAsItIs", kTextureAsItIs},
    {"kFog", kFog},
    {"kLetter", kLetter},
    {"kSprite", kSprite},
    {"kTextureMeasures", kTextureMeasures},
    {"kSameAcross", kSameAcross},
    {"kSameDown", kSameDown},
    {"kNarrowed", kNarrowed},
    {"kLoadedTexels", kLoadedTexels},
    {"kBand", kBand},
    {"kDecalShift", kDecalShift},
    {"kThickerShift", kThickerShift},
    {"kBorderShift", kBorderShift},
    {"kRangeSteps", kRangeSteps},
    {"kLayerShift", kLayerShift},
    {"kNoLayer", kNoLayer},
    {"kPageColumnBits", kPageColumnBits},
    {"kPageRowShift", kPageRowShift},
    {"kPageColumnWidth", kPageColumnWidth},
    {"kTexturePageSize", kTexturePageSize},
    {"kDepthShift", kDepthShift},
    {"kDepthBits", kDepthBits},
    {"kDepth4Bit", kDepth4Bit},
    {"kDepth8Bit", kDepth8Bit},
    {"kDepth15Bit", kDepth15Bit},
    {"kRunRowShift", kRunRowShift},
    {"kRunLayerShift", kRunLayerShift},
    {"kShadingAsItIs", kShadingAsItIs},
    {"kShadingBlends", kShadingBlends},
    {"kShadingBlendShift", kShadingBlendShift},
    {"kShadingBlendBits", kShadingBlendBits},
    {"kShadingSetsMask", kShadingSetsMask},
    {"kStripLayerBits", kStripLayerBits},
    {"kStripPageShift", kStripPageShift},
    {"kStripOnOtherPage", kStripOnOtherPage},
    {"kStripOnTwoPages", kStripOnTwoPages},
    {"kAllTexels", kAllTexels},
    {"kOpaqueTexels", kOpaqueTexels},
    {"kSeeThroughTexels", kSeeThroughTexels},
    {"kOpaque", kOpaque},
    {"kAverage", kAverage},
    {"kAdd", kAdd},
    {"kSubtract", kSubtract},
    {"kAddQuarter", kAddQuarter},
    {"kNoDrawingOrder", kNoDrawingOrder},
    {"kDrawingOrder", kDrawingOrder},
    {"kDrawingOrderAndDepth", kDrawingOrderAndDepth},
    {"kSkyBehind3D", kSkyBehind3D},
    {"kStripPlaceBits", kStripPlaceBits},
    {"kStripHeightShift", kStripHeightShift},
    {"kStripRoundRowShift", kStripRoundRowShift},
    {"kStripRoundRowBits", kStripRoundRowBits},
    {"kStripRowsGoRound", kStripRowsGoRound},
    {"kStripRowSteps", renderer::kStripRowSteps},
    {"kRippleTopBits", kRippleTopBits},
    {"kRippleLineShift", kRippleLineShift},
    {"kRippleStepShift", kRippleStepShift},
    {"kRippleLineBits", kRippleLineBits},
    {"kRippleByFactor", kRippleByFactor},
    {"kRippleAmountShift", kRippleAmountShift},
    {"kRippleHeightShift", kRippleHeightShift},
    {"kRippleHeightBits", kRippleHeightBits},
    {"kFogLevelBits", kFogLevelBits},
    {"kFogLevelMask", kFogLevelMask},
    {"kFogLevelsPerWord", kFogLevelsPerWord},
    {"kRunFirstColumn", kRunFirstColumn},
    {"kRunFirstRow", kRunFirstRow},
    {"kRunColumns", kRunColumns},
    {"kRunRows", kRunRows},
    {"kRunTriangleCount", kRunTriangleCount},
    {"kRunAreaStart", kRunAreaStart},
    {"kRunAreaEnd", kRunAreaEnd},
    {"kRunTrianglesStart", kRunTrianglesStart},
    {"kRunHeaderWords", kRunHeaderWords},
    {"kRunCellShift", kRunCellShift},
    {"kRunCorners", kRunCorners},
    {"kRunTexcoords", kRunTexcoords},
    {"kRunPage", kRunPage},
    {"kRunOwnEdges", kRunOwnEdges},
    {"kRunShading", kRunShading},
    {"kRunMeasures", kRunMeasures},
    {"kRunTriangleWords", kRunTriangleWords},
};

}  // namespace shader_shared

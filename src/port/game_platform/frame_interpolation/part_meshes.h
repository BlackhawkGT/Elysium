#pragma once
// A model part's mesh as the game reads it
#include "game_platform/frame_interpolation/internal.h"

extern "C" {
#include "mesh.h"
}

namespace frame_interpolation {

inline const uint32_t* corner_words(const Part& part)
{
    return reinterpret_cast<const uint32_t*>(part.model_data) + (int32_t(part.mesh[kMeshCorners]) >> 2);
}

// The shift decode_corner takes for the part's corners
inline int corner_shift(const Part& part)
{
    return int16_t(6 - (part.mesh[kMeshCounts] >> 24));
}

// Calls `each(polygon, index, count)` for the triangles, then the four-cornered faces
template <typename Each> void for_each_polygon(const Part& part, Each each)
{
    const uint32_t counts = part.mesh[kMeshCounts];
    const auto* polygon = reinterpret_cast<const MeshPolygon*>(part.model_data + part.mesh[kMeshTriangles]);
    for (uint32_t n = counts & 0xFF; n > 0; --n, ++polygon) {
        const uint32_t info = polygon->info;
        const uint32_t index[3] = {info & 0x7F, (info >> 7) & 0x7F, (info >> 14) & 0x7F};
        each(*polygon, index, 3);
    }
    polygon = reinterpret_cast<const MeshPolygon*>(part.model_data + part.mesh[kMeshQuads]);
    for (uint32_t n = (counts >> 8) & 0xFF; n > 0; --n, ++polygon) {
        const uint32_t info = polygon->info;
        const uint32_t index[4] = {info & 0x7F, (info >> 7) & 0x7F, (info >> 14) & 0x7F, (info >> 21) & 0x7F};
        each(*polygon, index, 4);
    }
}

// A corner's sharing code, in its color word's top byte, with its place among the shared corners below
constexpr uint32_t kShareBits = 0xC0, kSharedPlaceBits = 0x3F;
constexpr uint32_t kKeepForLaterParts = 0x80, kTakeFromEarlierParts = 0xC0;

// Calls `keep` for each corner kept for the model's later parts and `take` for each taken from its earlier parts
template <typename Keep, typename Take>
void for_shared_corners(const Part& part, const uint32_t* colors, uint32_t count, Keep keep, Take take)
{
    const uint32_t* codes = part.kind == MODEL_PART_PLAYER ? colors + part.corners : colors;
    for (uint32_t n = 0; n < count; ++n) {
        const uint32_t code = codes[n] >> 24;
        const int shared = kSharedLast - int(code & kSharedPlaceBits);
        if ((code & kShareBits) == kKeepForLaterParts) {
            keep(n, shared);
        } else if ((code & kShareBits) == kTakeFromEarlierParts) {
            take(n, shared);
        }
    }
}

}  // namespace frame_interpolation

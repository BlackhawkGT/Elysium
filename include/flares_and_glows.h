#ifndef MML2_FLARES_AND_GLOWS_H
#define MML2_FLARES_AND_GLOWS_H

#include "scalar_types.h"

typedef struct ColorPair {
    uint32_t a, b;
} ColorPair;

typedef struct FlareLayoutEntry {
    uint16_t spacing;
    uint16_t colorIndex;
    union {
        uint32_t packedSize;
        struct {
            uint16_t reserved, size;
        } parts;
    } sizeData;
} FlareLayoutEntry;

typedef struct LensFlarePacket {
    uint32_t drawMode;
    uint32_t colorCode;
    uint32_t screenPosition;
    uint32_t color2;
    uint32_t size;
    uint32_t texture;
} LensFlarePacket;

extern ColorPair g_lensFlareColors[2][10];
extern FlareLayoutEntry g_lensFlareLayouts[32];

struct Unit;
void SpawnSpinningStarFlash(struct Unit *source);

void StartLensFlare(struct Unit *self);
void UpdateLensFlare(struct Unit *self);
void StartGrowingPulseGlow(struct Unit *self);
void UpdateGrowingPulseGlow(struct Unit *self);
void StartFadingScreenOverlay(struct Unit *self);
void DrawLensFlareSprites(struct Unit *self);
void DrawFadingScreenOverlay(struct Unit *self);

#endif

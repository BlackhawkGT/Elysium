#ifndef MML2_SKY_EFFECTS_H
#define MML2_SKY_EFFECTS_H

#include "entity.h"
#include "libgte.h"
#include "state_tables.h"

typedef struct LensFlareSprite {
    int16_t spacing;
    int16_t size;
    uint32_t texture;
    uint32_t color;
    uint32_t color2;
} LensFlareSprite;

extern LensFlareSprite *g_sunLensFlareVariants[2];
extern SmallEntityFunc g_sunLensFlareStates[2];
extern SmallEntityFunc g_rainbowStates[];

typedef struct {
    uint32_t c[4];
} FourColors;
typedef struct {
    uint32_t c[6];
} SixColors;

typedef union SkyEffectData {
    SmallEntity object;
    struct {
        uint8_t prefix[offsetof(SmallEntity, position)];
        VECTOR position;
    } rainbow;
    struct {
        uint8_t _00[offsetof(SmallEntity, data.words)];
        LensFlareSprite *sprites;
    } sunLensFlare;
} SkyEffectData;
#define SKY_EFFECT_DATA(effect) ((SkyEffectData *)(effect))

extern int16_t g_rainbowDarkBandWidths[4];
extern int16_t g_rainbowBrightBandWidths[6];
extern uint8_t g_rainbowSegmentColors[28];
extern FourColors g_rainbowDarkColors[7];
extern SixColors g_rainbowBrightColors[7];

typedef struct AuroraWaves {
    uint16_t swayPhaseA, swayPhaseB, swayPhaseC;
    uint8_t redPhase, greenPhase, bluePhase;
} AuroraWaves;

/* A color from three 64-step sine samples, one per channel. */
#define AURORA_COLOR(a, b, c)                                                               \
    ((((g_sinTable64[(c) & 0x3f] * 512) & 0xff0000) | (g_sinTable64[(b) & 0x3f] & 0xff00) | \
      ((g_sinTable64[(a) & 0x3f] >> 7) & 0xff)) +                                           \
     0x20b020)
/* One sixteenth of each channel. FADE_AURORA_COLOR takes away n sixteenths. */
#define AURORA_COLOR_FADE_STEP(c) \
    (((((c) & 0xff0000) >> 4) & 0xff0000) | ((((c) & 0xff00) >> 4) & 0xff00) | ((((c) & 0xff) >> 4) & 0xff))
#define FADE_AURORA_COLOR(c, n) ((c) - AURORA_COLOR_FADE_STEP(c) * (n))
#define AURORA_SWAY_X(x, a, b, c) \
    ((x) + (g_sinTable64[a] * 0x180 >> 12) + (g_sinTable64[b] * 256 >> 12) + (g_sinTable64[c] * 256 >> 12))

void SunLensFlare_DrawSpriteChain(const short *screenCoordinates, int chainIndex, short pitch, short yaw);

#endif

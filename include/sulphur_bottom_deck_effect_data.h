#ifndef MML2_SULPHUR_BOTTOM_DECK_EFFECT_DATA_H
#define MML2_SULPHUR_BOTTOM_DECK_EFFECT_DATA_H

#include "scalar_types.h"

/* U for the four sprite frames, then V. */
typedef struct SulphurBottomDeckSpriteTexture {
    uint8_t textureU[4];
    uint8_t textureV[4];
} SulphurBottomDeckSpriteTexture;

typedef struct SulphurBottomDeckTintData {
    uint32_t color;
    uint8_t brightening;
    uint8_t _05[11];
} SulphurBottomDeckTintData;

#define SULPHUR_BOTTOM_DECK_TINT_DATA(e) ((SulphurBottomDeckTintData *)&(e)->data)

extern SulphurBottomDeckSpriteTexture g_sulphurBottomDeckAnimatedSpriteTexture;

extern int32_t g_sulphurBottomDeckFlashRayAngles[16];
/* Eight ray lengths, then eight glow sizes. */
extern int32_t g_sulphurBottomDeckFlashRayRadii[16];

#endif

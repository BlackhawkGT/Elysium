#ifndef MML2_LOBBED_SHOT_H
#define MML2_LOBBED_SHOT_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct LobbedShotData {
    HitRecord hit;
    int16_t textureU;
    uint8_t _0A[0x16];
} LobbedShotData;

typedef struct TextureCorner {
    int16_t u;
    int16_t v;
} TextureCorner;

extern TextureCorner g_lobbedShotTextureCorners[3];
extern uint32_t g_lobbedShotPalettes[3];
extern uint32_t g_lobbedShotTexturePages[3];

#endif

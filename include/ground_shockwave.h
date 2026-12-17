#ifndef MML2_GROUND_SHOCKWAVE_H
#define MML2_GROUND_SHOCKWAVE_H

#include "entity.h"
#include "scalar_types.h"

typedef struct GroundShockwaveTexture {
    uint16_t tpage;
    uint16_t clut;
    uint16_t brightness;
    uint16_t scrollSpeed;
} GroundShockwaveTexture;
typedef struct GroundShockwaveWork {
    union {
        uint8_t *model;
        int16_t timeLeft;
    } modelData;
    GroundShockwaveTexture *texture;
} GroundShockwaveWork;

typedef void (*GroundShockwaveStateFunc)(Model *, GroundShockwaveWork *);
extern GroundShockwaveStateFunc g_groundShockwaveStates[];
extern GroundShockwaveTexture g_groundShockwaveTextures[3];

#endif

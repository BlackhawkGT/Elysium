#ifndef MML2_DAMAGED_SHIP_SMOKE_WORK_H
#define MML2_DAMAGED_SHIP_SMOKE_WORK_H

#include "entity.h"
#include "scalar_types.h"
#include "struct_copies.h"

typedef struct DamagedShipSmokePuff {
    uint8_t flags;
    signed char verticalSpeed;
    int16_t width;
    union {
        struct {
            int16_t x, y, z, angle;
        } components;
        PaddedShortVector vector;
    } position;
} DamagedShipSmokePuff;

typedef struct DamagedShipSmokeTrail {
    DamagedShipSmokePuff puffs[8];
    struct {
        uint8_t nextPuff, puffTimer, textureOffset;
        signed char fade;
        int16_t puffWidth;
        uint8_t drawHead, unused;
    } state;
} DamagedShipSmokeTrail;

typedef union DamagedShipSmokeModel {
    Model model;
    struct {
        uint8_t _00[offsetof(Model, mapCollision)];
        DamagedShipSmokeTrail trail;
    } smoke;
} DamagedShipSmokeModel;

typedef struct DamagedShipSmokeFrame {
    int32_t texturePage;
    int32_t clut;
    int16_t u, v;
    int16_t size;   /* width and height in texels */
    int16_t unused; /* not read by the drawing code */
    uint32_t color;
} DamagedShipSmokeFrame;

extern DamagedShipSmokeFrame g_damagedShipSmokeFrames[8];

#define SMOKE_PUFF_IN_USE 0x80

#endif

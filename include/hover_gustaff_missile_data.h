#ifndef MML2_HOVER_GUSTAFF_MISSILE_DATA_H
#define MML2_HOVER_GUSTAFF_MISSILE_DATA_H
#include "scalar_types.h"
#include "hit_record.h"

typedef struct MissileFlame {
    uint16_t shrinkDelay;
    uint8_t size;
    uint8_t frameU;
} MissileFlame;

typedef struct HoverGustaffMissileData {
    union {
        struct {
            HitRecord hit;
            int16_t spread;
            MissileFlame flames[5];
            uint8_t _1E[2];
        } saulKada;
        struct {
#if POINTERS_ARE_8_BYTES
            uint8_t _00[8]; /* where HoverGustaffLockOnData keeps its owner's address */
#else
            uint8_t _00[4];
#endif
            HitRecord hit;
            uint8_t _0C[8];
            int16_t timer;
        } homing;
    } modes;
} HoverGustaffMissileData;
#define HOVER_GUSTAFF_MISSILE_DATA(e) ((HoverGustaffMissileData *)&(e)->data)
#endif

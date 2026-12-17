#ifndef MML2_MIDOSU_H
#define MML2_MIDOSU_H

#include "scalar_types.h"
#include "state_tables.h"
#include "hit_record.h"

typedef struct MidosuData {
    union {
        HitRecord hit;
        struct {
            uint8_t pad[6];
            uint8_t flags;
            uint8_t animationStartFrame;
        } bytes;
    } hitData;
    int16_t hoverTimer;
    uint8_t _0A[2];
    uint8_t moveEvents;
    uint8_t wallBehavior;
    uint8_t _0E[2];
    int16_t timer;
    int16_t moveHeading;
    int16_t startHeight;
    uint8_t _16[2];
    uint8_t status;
    uint8_t behaviorFlags;
    uint8_t animationFrame;
    uint8_t glow;
    signed char pulseStep;
    uint8_t _1D[3];
} MidosuData;

#define MIDOSU_DATA(e) ((MidosuData *)&(e)->data)
#define MIDOSU_HOLD_ANIMATION 1

/* MidosuData.behaviorFlags bits. */
#define MIDOSU_IGNORES_HITS 0x02
/* Hitting a wall does not start the wall step. */
#define MIDOSU_IGNORES_WALLS 0x08
/* Only heavy hits hurt it. */
#define MIDOSU_ARMORED 0x10
#define MIDOSU_ATTACKING 0x20
#define MIDOSU_NO_LOCK_ON 0x80

extern ActorSceneFunc g_midosuCutscenes[2];

#endif

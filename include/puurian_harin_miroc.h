#ifndef MML2_PUURIAN_HARIN_MIROC_H
#define MML2_PUURIAN_HARIN_MIROC_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct PuurianData {
    union {
        uint16_t flags;
        uint8_t flagsLow;
    } flagData;
    int16_t timer;
    uint32_t playerDistance;
    int16_t aimHeading;
    int16_t aimPitch;
    int16_t headTurn;
    int16_t headPitch;
    HitRecord hit;
    HitRecord sideHit;
} PuurianData;

/* PuurianData.flagData.flags bits. */
/* Set at the start when game flag 0x5b6 is set; until then it ignores the player and can't be locked on. */
#define PUURIAN_AWAKE 0x001
/* Set once it starts attacking the player; hits then make it stagger or guard. */
#define PUURIAN_ALERTED 0x002
#define PUURIAN_AIMING 0x004
#define PUURIAN_ARMORED 0x008
#define PUURIAN_IGNORES_HITS 0x010
#define PUURIAN_BELOW_HALF_LIFE 0x020
#define PUURIAN_BELOW_QUARTER_LIFE 0x040
#define PUURIAN_BELOW_EIGHTH_LIFE 0x080
/* It closes up after a hit; hits from the player restart the wait instead of doing damage. */
#define PUURIAN_GUARDING 0x100

typedef struct HarinData {
    uint8_t _00[4];
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t targetHeading;
    HitRecord hit;
    int16_t damageUntilRetreat;
    int16_t cooldown;
    uint8_t status;
    uint8_t contact;
    int16_t aimOffsetX;
    int16_t aimOffsetZ;
    uint16_t wallSides;
    int16_t unusedAimOffset;
    uint8_t animationFrame;
    uint8_t _1F;
} HarinData;

#define HARIN_DATA(e) ((HarinData *)&(e)->data)

/* HarinData.status bits. */
#define HARIN_NO_HIT_SPHERE 0x01
#define HARIN_IGNORES_HITS 0x02
#define HARIN_IGNORES_WALLS 0x04
#define HARIN_BOUNCES 0x40
#define HARIN_NO_LOCK_ON 0x80

typedef struct MirocData {
    HitRecord hit;
    union {
        uint8_t _08[8];
        struct {
            int16_t hitHeading;
            uint16_t hitDistance;
            uint8_t hitReserved[4];
        } collision;
    } collisionData;
#if POINTERS_ARE_8_BYTES
    uint8_t faceRoom[0x10]; /* the room a talking Shu's face takes */
#endif
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t targetHeading;
    uint8_t status;
    uint8_t contact;
    int16_t wanderTimer;
    int16_t restTimer;
    signed char attackCooldown;
    uint8_t hitCount;
    int16_t *route;
} MirocData;

#define MIROC_DATA(e) ((MirocData *)&(e)->data)

/* MirocData.status bits. */
#define MIROC_NO_HIT_SPHERE 0x01
#define MIROC_IGNORES_HITS 0x02
#define MIROC_IGNORES_WALLS 0x04
#define MIROC_NO_FALL 0x08
#define MIROC_HURTS_ON_TOUCH 0x10
#define MIROC_BOUNCES 0x40
#define MIROC_NO_LOCK_ON 0x80

#define PUURIAN_DATA(e) ((PuurianData *)&(e)->data)

#endif

#ifndef MML2_BLITZKRIEG_H
#define MML2_BLITZKRIEG_H

#include "cell_area.h"
#include "entity.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t pad;
} BlitzkriegAreaCenter;

extern BlitzkriegAreaCenter g_blitzkriegAreaCenters[5];

typedef struct BlitzkriegData {
    HitRecord mainHit;
    HitRecord chainHits[3];
    uint32_t playerDistance;
    union {
        uint32_t status;
        uint8_t statusLow;
    } statusData;
    union {
        uint16_t timer;
        uint8_t timerLow;
    } extra;
    uint16_t tauntTimer;
    uint8_t *heldObjects[2];
    uint16_t headingToPlayer;
    int16_t moveHeading;
    uint8_t motionKind;
    uint8_t cueIndex;
    uint8_t cueTime;
    uint8_t cloaking;
    int16_t cloakLevel;
    uint8_t playerArea;
    uint8_t spotDistance;
    int16_t targetX;
    int16_t targetZ;
    int16_t _44;
    uint16_t soundTimer;
    uint8_t randomSpotTries;
#if POINTERS_ARE_8_BYTES
    uint8_t unusedTail[0x07]; /* keeps the record within the 0x60 bytes its model part group gives it */
#else
    uint8_t unusedTail[0x17];
#endif
} BlitzkriegData;

extern BlitzkriegData *g_blitzkriegData;

/* Model part group 4, which keeps the battle data after its first matrix. */
typedef struct BlitzkriegPartGroup {
    EntityMatrix matrix;
    BlitzkriegData data;
} BlitzkriegPartGroup;

typedef struct BlitzkriegCue {
    uint8_t time;
    uint8_t action;
    int16_t value;
} BlitzkriegCue;

extern BlitzkriegCue g_blitzkriegBurrowCues[30];
extern BlitzkriegCue g_blitzkriegSurfaceCues[18];
extern BlitzkriegCue g_blitzkriegSinkCues[27];
extern BlitzkriegCue g_blitzkriegLeapOntoSurfaceCues[41];
extern BlitzkriegCue g_blitzkriegLeapAndDiveCues[56];
extern BlitzkriegCue g_blitzkriegBurrowFromSurfaceCues[33];

#define BLITZKRIEG_CUE_VELOCITY_Y 0
#define BLITZKRIEG_CUE_VELOCITY_Z 1
#define BLITZKRIEG_CUE_ACCELERATION_Y 2
#define BLITZKRIEG_CUE_SHOW_PART 3
#define BLITZKRIEG_CUE_HIDE_PART 4
#define BLITZKRIEG_CUE_END 0xFF

/* BlitzkriegData.statusData.status bits. */
#define BLITZKRIEG_HIT_SHAPES_OFF 0x8
#define BLITZKRIEG_INVULNERABLE 0x10
/* A hit this frame did at least twice the stagger damage. */
#define BLITZKRIEG_STAGGER_HIT 0x20
#define BLITZKRIEG_CANNOT_STAGGER 0x40
#define BLITZKRIEG_HIT 0x80
#define BLITZKRIEG_PLAYER_OFF_FLOOR 0x100
#define BLITZKRIEG_NEAR_PLAYER_AREA_CENTER 0x200
#define BLITZKRIEG_DEFEATED 0x400
/* After the first try, landing spots are picked in random directions. */
#define BLITZKRIEG_PICKING_RANDOM_SPOTS 0x800
/* Picked at random with the spot to move to; there it surfaces and attacks instead of leaping. */
#define BLITZKRIEG_SURFACE_AT_SPOT 0x1000
#define BLITZKRIEG_TAUNT_SHOWN 0x2000

extern BlitzkriegCue g_blitzkriegMissileLeapCues[57];

extern CellArea g_blitzkriegArenaCells;

#endif

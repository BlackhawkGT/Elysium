#ifndef MML2_GALGALFUMMI_H
#define MML2_GALGALFUMMI_H

#include "hit_record.h"
#include "entity.h"
#include "entity_stats.h"
#include "player_struct.h"
#include "scalar_types.h"

typedef struct GalgalfummiMove {
    const EntityStats *stats;
    signed char spot;
    signed char nextSpot;
    signed char playerSpot;
    signed char lastPlayerSpot;
    int16_t spotHeading;
    int16_t jumpHeading;
#if POINTERS_ARE_8_BYTES
    uint8_t unusedTail[0x2C]; /* keeps the record within the 0x40 bytes its model part group gives it */
#else
    uint8_t unusedTail[0x34];
#endif
} GalgalfummiMove;

/* Model part group 2, which keeps the movement data and two hit records in the space of its last two parts. */
typedef struct GalgalfummiPartGroup {
    EntityMatrix matrices[2];
    GalgalfummiMove move;
    PartPosition positions[2];
    HitRecord hits[2];
} GalgalfummiPartGroup;

typedef struct GalgalfummiData {
    struct SmallEntity *spawner;
    struct Actor *linkedEntity;
    union GalgalfummiTongueModel *spawnedModel;
    GalgalfummiMove *moveData;
    HitRecord *hitData;
    union {
        uint32_t status;
        uint8_t statusLow;
    } statusData;
    int16_t timer;
    int16_t stepCount;
    int16_t headingToTarget;
    int16_t pitchToTarget;
} GalgalfummiData;

typedef struct GalgalfummiExplodingData {
    uint8_t _00[2];
    int16_t floorHeight;
    int16_t burnTimeLeft;
    int16_t puffTimer;
    uint8_t unusedTail[0x18];
} GalgalfummiExplodingData;

typedef struct GalgalfummiDroppingData {
    uint8_t _00[2];
    int16_t shakeTime;
    int16_t floorHeight;
    uint8_t unusedTail[0x1a];
} GalgalfummiDroppingData;

#define GALGALFUMMI_DATA(e) ((GalgalfummiData *)&(e)->data)

/* The heading from one spot to another, by [spot][next spot]. */
extern int16_t g_galgalfummiSpotHeadings[4][4];

#endif

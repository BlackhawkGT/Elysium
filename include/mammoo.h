#ifndef MML2_MAMMOO_H
#define MML2_MAMMOO_H

#include "scalar_types.h"
#include "hit_record.h"
#include "entity.h"

typedef struct MammooData {
    HitRecord hit;
    union {
        struct {
            int16_t goalHeading;
            signed char hitCount;
            uint8_t status;
            int16_t timer;
            uint8_t hitSphereStep;
            uint8_t _0F;
            uint16_t nearbyLink;
            uint8_t _12[8];
        } charger;
        struct {
            uint8_t _08[8];
            int16_t goalHeading;
            uint8_t hitCount;
            uint8_t status;
            int16_t timer;
            uint8_t counter;
            uint8_t pad;
            uint16_t nearbyLink;
        } pits;
        struct {
            uint8_t _08[0x0A];
            int16_t x;
            int16_t y;
            int16_t z;
            int16_t heading;
        } home;
    } work;
    int16_t lastDamage;
    uint8_t canPickTarget;
    uint8_t hitCooldown;
    uint8_t _1E[2];
} MammooData;

struct RushMammooWeakSpot;

typedef struct RushMammooData {
    HitRecord hit;
    struct RushMammooWeakSpot *weakSpotHits;
    uint32_t status;
    union {
        uint32_t playerDistance;
        struct {
            uint8_t _10;
            uint8_t areaSignal;
        } signal;
    } playerDistanceData;
    int16_t timer;
    uint8_t _16[2];
    int16_t headingToPlayer;
    uint16_t goalHeading;
    union {
        uint8_t _1C[2];
        struct {
            uint8_t defeatCount;
            uint8_t defeatAreaSignal;
        } defeats;
    } defeatData;
    uint8_t volleysFired;
    uint8_t _1F;
} RushMammooData;
#define RUSH_MAMMOO_DATA(e) ((RushMammooData *)&(e)->data)

/* MammooData status bits; the charger and pits layouts use the same ones. */
#define MAMMOO_AIRBORNE 0x01
/* No hit sphere and no damage, as while buried or defeated. */
#define MAMMOO_IGNORES_HITS 0x02
#define MAMMOO_CHARGING 0x04
/* Set by a hit that staggers it: 32 or more damage, or the eighth hit. */
#define MAMMOO_STAGGER_HIT 0x08
#define MAMMOO_LEAP_NEXT 0x10
#define MAMMOO_HIT 0x20

#define RUSH_MAMMOO_AIRBORNE 0x00000001

#define RUSH_MAMMOO_ANGRY 0x00004000

#define MAMMOO_DATA(e) ((MammooData *)&(e)->data)

struct RushMammooWeakSpot {
    HitRecord hit;
    int16_t staggerBuildup;
    int16_t pitchOffset;
    uint32_t unused[13];
};

#define RUSH_MAMMOO_PLAYER_IN_ARENA 0x00000200

#define RUSH_MAMMOO_STUNNED 0x00008000

void Mammoo_JumpWhenPlayerNear(Actor *self);

#endif

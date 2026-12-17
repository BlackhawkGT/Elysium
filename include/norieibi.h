#ifndef MML2_NORIEIBI_H
#define MML2_NORIEIBI_H

#include "entity.h"
#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "hit_record.h"

typedef struct NorieibiVariant1Data {
    HitRecord hit;
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t goalHeading;
    int16_t homeY;
    uint16_t nearbyLink;
    uint8_t wallHits;
    uint8_t status;
    uint8_t animationFrame;
    uint8_t _13[0xd];
} NorieibiVariant1Data;
#define NORIEIBI_VARIANT_1_DATA(e) ((NorieibiVariant1Data *)&(e)->data)

typedef struct NorieibiData {
    HitRecord hit;
    HitRecord secondHit;
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t goalHeading;
    int16_t homeY;
    uint16_t nearbyLink;
    uint8_t wallHits;
    uint8_t status;
    uint8_t animationFrame;
    uint8_t _1B[5];
} NorieibiData;

#define NORIEIBI_DATA(e) ((NorieibiData *)&(e)->data)
/* NorieibiData.status bits; the small variant uses the same ones. */
#define NORIEIBI_IGNORES_HITS 0x02
/* Swimming no longer turns away from walls or other entities. */
#define NORIEIBI_IGNORES_WALLS 0x04
#define NORIEIBI_LUNGING 0x10
#define NORIEIBI_ATTACKING 0x20
#define NORIEIBI_NO_LOCK_ON 0x80

void NumberNorieibiGroup(Actor *self);
void Norieibi_CountDownSiblings(Actor *self);
void Norieibi_ClearSiblingFlag(Actor *self);
void Norieibi_CountDownAndNumberSiblings(Actor *self);

int Norieibi_TakeDamage(Actor *self);

extern CollisionShape g_norieibiVariant1CollisionShape;

extern ActorFunc g_norieibiStates[];
extern ActorFunc g_norieibiSwimSteps[];
extern ActorFunc g_norieibiOutOfWaterSteps[];
void Norieibi_OutOfWater(Actor *self);
void Norieibi_Swim(Actor *self);
void Norieibi_ExplodeAndDropPickups(Actor *self);
uint32_t Norieibi_MoveWithCollision(Actor *self);
uint32_t Norieibi_StoreWallHits(Actor *self);

#endif

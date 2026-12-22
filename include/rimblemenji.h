#ifndef MML2_RIMBLEMENJI_H
#define MML2_RIMBLEMENJI_H

#include "entity.h"
#include "collision_shape.h"
#include "hit_record.h"
#include "entity_stats.h"
#include "scalar_types.h"

typedef struct RimblemenjiExtra {
    HitRecord hits[2];
    EntityStats *stats;
    int16_t moveHeading;
    int16_t facingGoal;
    int16_t pendingDamage;
    int16_t damageTaken;
    int16_t coreHeight;
    int16_t coreBaseHeight;
    int16_t bodyHeight;
    int16_t lastPlayerHeading;
    int16_t edgeAttackFrames;
    int16_t edgeAttackCount;
    int16_t edgeWaitFrames;
    int16_t secondFormTimer;
    int16_t hintTimer;
    uint8_t hintStep;
#if POINTERS_ARE_8_BYTES
    uint8_t unusedTail[0x09]; /* keeps the record within the 0x40 bytes its model part group gives it */
#else
    uint8_t unusedTail[0x11];
#endif
} RimblemenjiExtra;

typedef struct RimblemenjiData {
    struct Model *core;
    Unit *stageUnit;
    RimblemenjiExtra *extra;
    union {
        uint32_t status;
        uint8_t statusLow;
    } statusData;
    int16_t timer;
    union {
        int16_t frameCount;
        uint8_t frameCountLow;
    } frameCountData;
    union {
        struct {
            int16_t playerHeading;
            int16_t playerPitch;
        } heading;
        int32_t playerAngles;
    } playerHeadingData;
    int16_t targetHeading;
    int16_t targetPitch;
    int16_t playerDistance;
    int16_t reach;
} RimblemenjiData;

#define RIMBLEMENJI_DATA(e) ((RimblemenjiData *)&(e)->data)

#define RIMBLEMENJI_DEAD 0x00000001

#define RIMBLEMENJI_BOB_SOUND 0x00000040

#define RIMBLEMENJI_WOBBLE 0x00000020

#define RIMBLEMENJI_SECOND_FORM 0x00001000

#define RIMBLEMENJI_HIT 0x2
/* Below a fifth of its life. */
#define RIMBLEMENJI_LIFE_LOW 0x800
#define RIMBLEMENJI_SPREAD_OUT 0x20000
#define RIMBLEMENJI_FLATTENED 0x20000000
/* Hit while wandering; it turns to flee. */
#define RIMBLEMENJI_STARTLED 0x40000000
#define RIMBLEMENJI_FLEEING 0x80000000
/* Set by the flat spread; the next spread after heavy damage is the leap. */
#define RIMBLEMENJI_LEAP_NEXT 0x80
/* Set when the leap and spread ends; the next move is the throw. */
#define RIMBLEMENJI_THROW_NEXT 0x100
/* Which way the heading to the player moved since the last throw. While it keeps moving the same way, throws
   lead the player further. */
#define RIMBLEMENJI_PLAYER_HEADING_ROSE 0x200
#define RIMBLEMENJI_PLAYER_HEADING_FELL 0x400

#define RIMBLEMENJI_LIFE_GAUGE_COLOR 0x006040c0u

extern CollisionShape g_rimblemenjiCollisionShape;

void Rimblemenji_TurnTowardAngle(Actor *self, short targetAngle);
void Rimblemenji_TakeDamage(Actor *self);
void Rimblemenji_ApplyHitDamage(Actor *self);
void Rimblemenji_CreatePaletteFade(Actor *self);
void AddRimblemenjiHitShapes(Actor *self);
void Rimblemenji_StretchSpreadAndAdvance(Actor *self);
void Rimblemenji_ShrinkAwayAndExplode(Actor *self);
void Rimblemenji_SpawnExplosion(Actor *self);
void Rimblemenji_SpawnGelGlob(Actor *self);

void Rimblemenji_SpawnEffectNearby(Actor *self, int spreadShift);
void Rimblemenji_SpawnScatteredExplosion(Actor *self);
void Rimblemenji_ThrowAtPlayer(Actor *self);

#endif

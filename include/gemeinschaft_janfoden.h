#ifndef MML2_GEMEINSCHAFT_JANFODEN_H
#define MML2_GEMEINSCHAFT_JANFODEN_H

#include "entity.h"
#include "hit_record.h"
#include "scalar_types.h"
#include "state_tables.h"

typedef struct GemeinschaftParts {
    HitRecord hits[10];
    SmallEntity *hitOwners[2];
    Model *energyBall;
    Model *breakSmoke[2];
    uint8_t _64[4];
    int16_t chargeFrames;
    int16_t fireCooldown;
    int16_t burnFrames;
    uint8_t damagePhase;
#if POINTERS_ARE_8_BYTES
    uint8_t _6F[0x29]; /* keeps the record within the 0xB0 bytes its model part group gives it */
#else
    uint8_t _6F[0x41];
#endif
} GemeinschaftParts;

typedef struct GemeinschaftData {
    uint32_t unusedStartupWord;
    uint8_t _04[4];
    GemeinschaftParts *parts;
    uint8_t *carrier;
    int16_t timer;
    union {
        uint16_t status;
        uint8_t statusLow;
    } statusData;
    int16_t headTurn;
    uint16_t savedShape;
    int16_t hitTimer;
    int16_t frameCount;
    int16_t hitSoundTimer;
    uint8_t spawnCount;
    uint8_t waitTimer;
} GemeinschaftData;

typedef struct JanfodenData {
    HitRecord hit;
    int16_t timer;
    int16_t attackStep;
    uint8_t status;
    uint8_t _0D;
    int16_t headTurn;
    uint16_t targetHeading;
    int16_t homeX;
    int16_t homeZ;
    uint16_t shotSound;
    uint8_t shotKind;
    uint8_t _19[7];
} JanfodenData;

#define GEMEINSCHAFT_DATA(e) ((GemeinschaftData *)&(e)->data)

/* GemeinschaftData.statusData.status bits. */
#define GEMEINSCHAFT_BELOW_TWO_THIRDS_LIFE 0x1
#define GEMEINSCHAFT_SPAWN_REQUESTED 0x2
#define GEMEINSCHAFT_AIMING 0x4
#define GEMEINSCHAFT_CHARGING_SHOT 0x8
/* Hits on the gun used up its stun damage during a charge, or life fell below a third. The energy ball bursts
   and no new charge starts. */
#define GEMEINSCHAFT_CHARGE_BROKEN 0x10
#define GEMEINSCHAFT_BELOW_THIRD_LIFE 0x20
/* Each keeps one sound from playing twice: the two hatch sounds, the player in the wide aiming arc, the player
   within 2048. */
#define GEMEINSCHAFT_HATCH_SOUND_PLAYED 0x40
#define GEMEINSCHAFT_HATCH_SECOND_SOUND_PLAYED 0x80
#define GEMEINSCHAFT_WIDE_ARC_SOUND_PLAYED 0x100
#define GEMEINSCHAFT_PLAYER_NEAR_SOUND_PLAYED 0x200

#define JANFODEN_DATA(e) ((JanfodenData *)&(e)->data)

extern ActorFunc g_gemeinschaftCalincaTundraStates[];
void Gemeinschaft_CalincaTundra_AimAtPlayer(Actor *self);
void Gemeinschaft_CalincaTundra_RunStep(Actor *self);
void Gemeinschaft_CalincaTundra_SmokeAndStartDefeatTalk(Actor *self);
void Gemeinschaft_SpawnModelIfFewActors(Actor *self);
void Gemeinschaft_CalincaTundra_UpdateDamagePhase(Actor *self);
void Gemeinschaft_CalincaTundra_TakeHit(Actor *self);

#endif

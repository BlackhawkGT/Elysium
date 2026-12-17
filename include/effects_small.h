#ifndef MML2_EFFECTS_SMALL_H
#define MML2_EFFECTS_SMALL_H

#include "hit_record.h"
#include "scalar_types.h"

typedef struct CrusherShotData {
    uint16_t timer;
    uint8_t _02[2];
    int16_t heading;
    uint8_t _06[2];
    uint8_t *link;
    uint8_t _0C[4];
} CrusherShotData;

struct Actor;

typedef struct SmallSpawnerData {
    union {
        uint32_t timer;
        struct Actor *actor;
        int16_t shortTimer;
        uint8_t actorIndices[4];
        struct {
            uint8_t actorA;
            uint8_t actorB;
            uint8_t waveRow;
            uint8_t count;
        } actors;
        struct {
            uint8_t _00;
            uint8_t wave;
        } glyde;
    } extra;
    union {
        uint32_t timer2;
        struct {
            uint8_t signal;
            uint8_t waitTimer;
            uint8_t _06;
            uint8_t waitSignal;
        } signals;
        struct {
            uint8_t signal;
            uint8_t waitTimer;
            uint8_t groupStatus;
            uint8_t waitSignal;
        } group;
    } timer2Data;
} SmallSpawnerData;

#define SMALL_SPAWNER_DATA(e) ((SmallSpawnerData *)&(e)->data)

typedef struct PlayerWeaponData {
    uint16_t range;
    uint16_t attack;
    uint16_t level;
    uint16_t counter;
    union {
        struct {
            uint16_t spinSoundTimer;
            uint16_t unusedLaunchValue;
        } drillArm;
        struct {
            uint16_t lockedOn;
            uint16_t timeLeft;
            uint16_t ringSize;
            uint16_t _0E;
            uint32_t targetDistance;
            uint8_t *child;
        } hyperShell;
        struct {
            uint16_t spread;
            uint16_t spreadStep;
        } spread;
        struct {
            uint16_t trailLength;
            uint16_t age;
            uint16_t trailTimer;
            uint16_t _0E;
            uint8_t *trail;
        } trail;
        struct Unit *link;
        HitRecord hit;
        struct {
            uint16_t _08;
            uint16_t _0A;
            uint16_t hitWall;
            uint16_t _0E;
            int16_t startX;
            int16_t startY;
            int16_t startZ;
            uint16_t _16;
            uint16_t _18;
            uint16_t pitch;
            uint16_t _1C;
        } capsule;
    } work;
} PlayerWeaponData;

typedef struct SmallEffectData {
    union {
        uint32_t timer;
        struct {
            int16_t drift;
            uint8_t fade;
            uint8_t _03;
            uint8_t spike;
        } glow;
        struct {
            int16_t angle;
            uint16_t length;
            int16_t timer;
            int16_t distance;
        } streak;
        struct {
            int16_t x;
            int16_t y;
            int16_t z;
        } step;
        struct {
            int16_t x;
            int16_t y;
            int16_t z;
            signed char fade;
            uint8_t unused;
        } spinTrail;
        struct {
            int16_t pulse;
            int16_t soundTimer;
        } pulse;
        struct {
            uint8_t side;
            uint8_t _01;
            uint8_t grayLevel;
            uint8_t _03;
            uint8_t signal;
            uint8_t cell;
            uint8_t angle;
            uint8_t turn;
        } watch;
        struct {
            uint16_t width;
            uint16_t stepLength;
            uint8_t fadeLevel;
            uint8_t _05;
            uint8_t angle;
            uint8_t turn;
        } burst;
        struct {
            uint32_t targetX;
            union {
                uint32_t targetZ;
                struct {
                    uint8_t entity;
                    uint8_t part;
                    int16_t speed;
                } attachment;
            } targetZData;
        } sight;
    } extra;
} SmallEffectData;

#define SMALL_EFFECT_DATA(e) ((SmallEffectData *)&(e)->data)

#endif

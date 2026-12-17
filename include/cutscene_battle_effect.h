#ifndef MML2_CUTSCENE_BATTLE_EFFECT_H
#define MML2_CUTSCENE_BATTLE_EFFECT_H

#include "struct_copies.h"

typedef LongVector RotatedVector;

typedef struct ExplosionTrailData {
    int x;
    int z;
    short dx;
    short dz;
    short count;
    uint16_t model;
} ExplosionTrailData;

typedef struct TrailStyle {
    int16_t a, b;
    uint16_t startSize;
    int16_t sizeStep;
} TrailStyle;

typedef struct TrailState {
    int16_t age, lifetime;
    int16_t vx, vy, vz;
    uint16_t size;
} TrailState;

typedef struct StreakState {
    int16_t age;
    int16_t _02;
    ShortVector velocity;
    ShortVector spacing; /* gap between neighboring sprites, per unit of sprite size */
} StreakState;

typedef struct CosSin {
    int16_t c, s;
} CosSin;

extern TrailStyle g_cutsceneBattleEffectSmokePuffStyles[2];

#define g_trigComponentPairs ((CosSin *)rcossin_tbl)

#endif

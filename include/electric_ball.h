#ifndef MML2_ELECTRIC_BALL_H
#define MML2_ELECTRIC_BALL_H

#include "entity.h"
#include "scalar_types.h"

typedef struct TimedPoint {
    int16_t x, y, z, t;
} TimedPoint;

typedef struct EffectPacket {
    uint32_t tag, c, xy, mode, z, tex;
} EffectPacket;

typedef struct ElectricBallSparkWork {
    TimedPoint sparks[16];
    signed char remainingShots;
} ElectricBallSparkWork;

typedef struct ElectricBallScreenPoint {
    int16_t x, y;
} ElectricBallScreenPoint;

#define ELECTRIC_BALL_SPARKS(e) ((TimedPoint *)&(e)->acceleration)
#define ELECTRIC_BALL_SPARK_WORK(e) ((ElectricBallSparkWork *)&(e)->acceleration)

void GetElectricBallBlinkColor(uint32_t *out, unsigned life, unsigned mode);

#endif

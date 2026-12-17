#ifndef MML2_SERA_DASH_SPARK_WORK_H
#define MML2_SERA_DASH_SPARK_WORK_H

#include "scalar_types.h"

typedef struct SeraDashSpark {
    int16_t tilt;
    int16_t heading;
    int16_t size;
    int16_t _06;
} SeraDashSpark;

typedef struct SeraDashSparkWork {
    int16_t timeLeft;
    int16_t count;
    uint16_t nextSpark;
    uint16_t _06;
    SeraDashSpark sparks[8];
    struct EntityBody *owner;
} SeraDashSparkWork;

struct Model;
typedef void (*SeraDashSparkFunc)(struct Model *self, SeraDashSparkWork *data);

#endif

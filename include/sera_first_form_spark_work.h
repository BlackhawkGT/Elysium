#ifndef MML2_SERA_FIRST_FORM_SPARK_WORK_H
#define MML2_SERA_FIRST_FORM_SPARK_WORK_H

#include "entity.h"

typedef struct SparkTrailPoint {
    short x;
    short y;
    short z;
    short w;
} SparkTrailPoint;

typedef struct SeraFirstFormSparkWork {
    SparkTrailPoint sparks[16];
    signed char sizes[16];
    int16_t timer;
    signed char sparkCount;
} SeraFirstFormSparkWork;

#define SERA_FIRST_FORM_SPARK_WORK(self) ((SeraFirstFormSparkWork *)&(self)->rotation)

#endif

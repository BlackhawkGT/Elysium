#ifndef MML2_SERA_SPARK_RING_WORK_H
#define MML2_SERA_SPARK_RING_WORK_H

#include "sera_first_form_spark_work.h"

/* The ring's sparks, kept from the model's rotation on. Each spark's w is its speed. */
typedef struct SeraSparkRingWork {
    SparkTrailPoint sparks[16];
    signed char sizes[16];
    signed char sparkCount;
} SeraSparkRingWork;

#define SERA_SPARK_RING_WORK(self) ((SeraSparkRingWork *)&(self)->rotation)

#endif

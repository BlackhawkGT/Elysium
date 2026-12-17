#ifndef MML2_SPREAD_BUSTER_SPARK_H
#define MML2_SPREAD_BUSTER_SPARK_H

#include "entity.h"

typedef struct SparkSet {
    int count;
    uint8_t a[8];
    uint8_t b[8];
    uint8_t c[4];
    uint8_t d[4];
} SparkSet;

void DrawSpreadBusterSpark(Model *self, uint32_t *sparks);

typedef void (*SpreadBusterSparkFunc)(Model *self, SparkSet *data);
extern SpreadBusterSparkFunc g_spreadBusterSparkStates[];

#endif

#ifndef MML2_PLAYER_STATUS_SPARK_WORK_H
#define MML2_PLAYER_STATUS_SPARK_WORK_H

#include "scalar_types.h"

typedef struct PlayerStatusSparkWork {
    short n;
    short pad;
    /* Start and end angle of each spark, in 64ths of a turn. */
    uint8_t ang[16];
} PlayerStatusSparkWork;

struct Model;
typedef void (*PlayerStatusSparkFunc)(struct Model *self, PlayerStatusSparkWork *data);

#endif

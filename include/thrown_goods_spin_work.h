#ifndef MML2_THROWN_GOODS_SPIN_WORK_H
#define MML2_THROWN_GOODS_SPIN_WORK_H

#include "entity.h"

typedef struct ThrownGoodsSpinWork {
    int16_t velocity[3];
    uint16_t phase;
} ThrownGoodsSpinWork;

void DrawHorizontalRing(Model *self);

#endif

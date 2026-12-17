#ifndef MML2_EVENT_SCENE_14_H
#define MML2_EVENT_SCENE_14_H

#include "entity.h"

typedef struct RainData {
    signed char windX;
    signed char windZ;
    uint8_t maximumCount;
    uint8_t interval;
    int16_t count;
    uint16_t timer;
} RainData;

void Rain_Init(Unit *rain);
void Rain_Update(Unit *rain);
void EventScene14_MovePlayerToModel(EventScene *scene);

#endif

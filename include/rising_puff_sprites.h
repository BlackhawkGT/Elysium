#ifndef MML2_RISING_PUFF_SPRITES_H
#define MML2_RISING_PUFF_SPRITES_H

#include "scalar_types.h"

struct Unit;

signed char IsPointHiddenFromCamera(struct Unit *entity);

typedef struct RisingPuffData {
    int16_t heights[4];
    signed char delays[4];
    signed char frames[4];
} RisingPuffData;

#define RISING_PUFF_DATA(self) ((RisingPuffData *)&(self)->data)

void DrawRisingPuffSprites(struct Unit *self);

extern uint8_t g_risingPuffStartTimers[4];
extern signed char g_risingPuffStartHeights[4];
extern uint8_t g_risingPuffStartFramesLeft[4];

void StartRisingPuffsWhenVisible(struct Unit *self);

#endif

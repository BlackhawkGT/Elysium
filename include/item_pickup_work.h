#ifndef MML2_ITEM_PICKUP_WORK_H
#define MML2_ITEM_PICKUP_WORK_H

#include "entity.h"
#include "scalar_types.h"

typedef struct BobbingPickupData {
    uint8_t contact;
    signed char bobPhase;
    int16_t baseHeight;
    uint8_t frames;
    uint8_t _05[0xb];
} BobbingPickupData;

#define BOBBING_PICKUP_DATA(self) ((BobbingPickupData *)&(self)->data)

extern void (*g_itemPickupSteps[2])(Model *self);
enum { ITEM_PICKUP_RANGE, ITEM_PICKUP_HEIGHT_OFFSET, ITEM_PICKUP_RANGE_STRIDE };

extern int16_t g_itemPickupRanges[];

#endif

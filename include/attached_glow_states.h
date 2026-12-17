#ifndef MML2_ATTACHED_GLOW_STATES_H
#define MML2_ATTACHED_GLOW_STATES_H

#include "entity_pool_updates.h"

typedef struct AttachedGlowData {
    signed char brightness;
    uint8_t timer;
    uint8_t _02[14];
} AttachedGlowData;

#define ATTACHED_GLOW_DATA(e) ((AttachedGlowData *)&(e)->data)

extern UnitFunc g_attachedGlowVariants[];
extern uint32_t g_unitGlowColors[8];

#endif

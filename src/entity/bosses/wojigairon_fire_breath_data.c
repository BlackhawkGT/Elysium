#include "game_functions.h"
#include "state_tables.h"
#include "wojigairon_fire_breath.h"

void WojigaironFireBreath_GrowAndDraw(Model *self);

/* 0x800F2630 */
ModelFunc g_wojigaironFireBreathStates[] = {
    WojigaironFireBreath_Init,
    WojigaironFireBreath_GrowAndDraw,
    RemoveModelState,
};

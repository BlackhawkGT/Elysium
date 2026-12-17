#include "small_effect_callbacks.h"
#include "state_tables.h"

void SmallEffect_InitElectricArc(SmallEntity *self);
void SmallEffect_DrawElectricArc(SmallEntity *self);

/* 0x80101514 */
SmallEntityFunc g_smallEffectStates[] = {
    SmallEffect_InitElectricArc,
    SmallEffect_DrawElectricArc,
};

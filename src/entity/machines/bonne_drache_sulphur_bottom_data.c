#include "effect_functions.h"
#include "entity_state_dispatch.h"
#include "game_functions.h"
#include "state_tables.h"

void BonneDrache_SulphurBottom_Variant1_Init(Model *self);
void BonneDrache_SulphurBottom_Variant1_GetHitAndCrash(Model *self);

/* 0x800F97AC */
ModelFunc g_bonneDracheSulphurBottomVariant1States[] = {
    BonneDrache_SulphurBottom_Variant1_Init,
    BonneDrache_SulphurBottom_Variant1_GetHitAndCrash,
    RemoveModelState,
};

#include "effect_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "entity_dispatch.h"

extern ModelFunc g_bonneDracheSulphurBottomVariant1States[];

/* 0x800EEE10 */
void UpdateBonneDrache_SulphurBottom_Variant1(Model *self)
{
    ENTITY_HANDLER(self, g_bonneDracheSulphurBottomVariant1States, state)(self);
}

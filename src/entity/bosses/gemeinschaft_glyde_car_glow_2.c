#include "entity.h"
#include "scalar_types.h"
#include "units.h"

/* 0x800FAFEC */
void GemeinschaftGlydeCarGlow_CalincaTundraB_InitSteadyGlow(Unit *unit)
{
    unit->state = 1;
    *(uint16_t *)&COLOR_WAVE_UNIT_DATA(unit)->size = 32;
    COLOR_WAVE_UNIT_DATA(unit)->colorCodeData.colorCode = 0x2E808080;
}

/* 0x800FB0C0 */
void GemeinschaftGlydeCarGlow_CalincaTundraB_InitFlash(Unit *unit)
{
    unit->state = 1;
    unit->step = 0;
    *(uint16_t *)&COLOR_WAVE_UNIT_DATA(unit)->size = 0;
    COLOR_WAVE_UNIT_DATA(unit)->colorCodeData.colorCode = 0x2E808080;
    unit->spawn.settings.spawnSetting3 = 1;
}

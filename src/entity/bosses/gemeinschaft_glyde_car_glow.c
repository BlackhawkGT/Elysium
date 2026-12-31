#include "boss_functions.h"
#include "controller_views.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "units.h"

extern UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates[];
extern UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBVariants[];

/* 0x800FB00C */
void GemeinschaftGlydeCarGlow_CalincaTundraB_PulseSteadyGlow(Unit *self)
{
    int wave = g_sinTable64[((g_frameCounter << 2) & 0x3C) >> 1];
    int masked;
    COLOR_WAVE_UNIT_DATA(self)->size = (wave >> 8) + 32;
    masked = wave & 0x1FC0;
    COLOR_WAVE_UNIT_DATA(self)->colorCodeData.colorCode = ((masked << 11) | (masked << 3) | (wave >> 5)) + 0x2E404040;
    QueueTexturedQuadAtPoint(self);
}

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

/* 0x800FB0E4 */
void GemeinschaftGlydeCarGlow_CalincaTundraB_GrowPulseAndShrinkFlash(Unit *self)
{
    int wave;
    int color;
    ColorWaveUnitData *data;

    data = (ColorWaveUnitData *)&self->data;
    switch (self->step) {
        case 0:
            if (data->size < self->spawn.values.spawnValue) {
                data->size += (signed char)self->spawn.settings.spawnSetting3;
            } else {
                data->size = self->spawn.values.spawnValue;
                self->step++;
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting4 < 16) {
                self->spawn.settings.spawnSetting4++;
                wave = g_sinTable64[self->spawn.settings.spawnSetting4 & 0x1f];
                data->size = (self->spawn.values.spawnValue * wave >> 14) + self->spawn.values.spawnValue;
                color = wave >> 5;
                data->colorCodeData.colorCode = ((color << 16) | (color << 8) | color) + 0x2e7f7f7f;
            } else if (self->phase != 0) {
                self->spawn.settings.spawnSetting4++;
                wave = g_sinTable64[self->spawn.settings.spawnSetting4 & 0x1f];
                data->size = (self->spawn.values.spawnValue * wave >> 14) + self->spawn.values.spawnValue;
                color = wave >> 5;
                data->colorCodeData.colorCode = ((color << 16) | (color << 8) | color) + 0x2e7f7f7f;
                if ((self->spawn.settings.spawnSetting4 & 0x1f) == 0x1f) {
                    self->spawn.settings.spawnSetting4 = 0;
                    self->step++;
                }
            }
            break;
        case 2:
            data->size -= self->spawn.values.spawnValue >> 3;
            if ((signed char)++self->spawn.settings.spawnSetting4 == 8) {
                data->size = 0;
                self->step = 3;
            }
            break;
        case 3:
            if ((g_controller1Pressed & PAD_CIRCLE) != 0) {
                self->state = 0;
            }
            break;
    }
    QueueTexturedQuadAtPoint(self);
}

extern UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates[];

/* 0x800FB084 */
void GemeinschaftGlydeCarGlow_CalincaTundraB_RunFlash(Unit *self)
{
    g_gemeinschaftGlydeCarGlowCalincaTundraBFlashStates[self->state](self);
}

/* 0x800FAFB0 */
void GemeinschaftGlydeCarGlow_CalincaTundraB_RunSteadyGlow(Unit *self)
{
    g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates[self->state](self);
}

/* 0x800FAF74 */
void UpdateGemeinschaftGlydeCarGlow_CalincaTundraB(Unit *self)
{
    ENTITY_HANDLER(self, g_gemeinschaftGlydeCarGlowCalincaTundraBVariants, variant)(self);
}

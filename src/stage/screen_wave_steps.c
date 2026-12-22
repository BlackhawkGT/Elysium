#include "common_entity_dispatchers.h"
#include "main_draw_commands.h"
#include "screen_wave_steps.h"

/* 0x800FA040 */
void UpdateScreenWave2(Unit *self)
{
    g_screenWaveStates2[self->state](self, (ScreenWaveData *)&self->data);
}

/* 0x800FA07C */
void ScreenWave_Init(Unit *self, ScreenWaveData *data)
{
    self->state = 1;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->scroll = 0;
    data->unusedStartupByte = 0;
    data->lowSettingBits = (self->spawn.settings.spawnSetting & 0xf) << 6;
    data->highSettingBit = (self->spawn.settings.spawnSetting & 0x10) << 8;
    if (self->variant != 0) {
        data->strength = 2;
    } else {
        data->strength = 1;
    }
    ScreenWave_Run(self, data);
}

/* 0x800FA0FC */
void ScreenWave_Run(Unit *self, ScreenWaveData *data)
{
    if (g_screenWipeActive == 0) {
        g_screenWaveVariants[self->variant](self, data);
    }
}

extern Handler g_screenWaveStates[];

/* 0x800EDF30 */
void UpdateScreenWave(Unit *self)
{
    g_screenWaveStates[self->state](self, &self->data);
}

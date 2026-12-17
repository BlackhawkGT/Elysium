#include "screen_wave_steps.h"
#include "state_tables.h"

void DrawScrollingScreenWaveWithShift(Unit *self, ScreenWaveData *data);
void ScreenWave_DoNothing(Unit *self, ScreenWaveData *data);
void ScreenWave_DoNothing2(Unit *self, ScreenWaveData *data);
void ScreenWave_DoNothing3(Unit *self, ScreenWaveData *data);
void DrawScrollingScreenWave(Unit *self, ScreenWaveData *data);

/* 0x800EF9A0 in DAT/ST00T.BIN */
void (*g_screenWaveVariants[])(Unit *self, ScreenWaveData *data) = {
    DrawScrollingScreenWaveWithShift,
    DrawScrollingScreenWaveWithShift,
    ScreenWave_DoNothing,
    ScreenWave_DoNothing2,
    ScreenWave_DoNothing3,
    DrawScrollingScreenWaveWithShift,
    DrawScrollingScreenWave,
};

void ScreenWave_Init(Unit *self, ScreenWaveData *data);
void DespawnUnit(Unit *unit);

/* 0x800FF694 */
Handler g_screenWaveStates2[3] = {
    ScreenWave_Init,
    ScreenWave_Run,
    DespawnUnit,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_screen_wave_steps_data[] = {
    {"DAT/ST50T.BIN", (void *)&g_screenWaveStates2, sizeof(g_screenWaveStates2)},
    {0},
};

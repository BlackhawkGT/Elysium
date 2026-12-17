#ifndef MML2_SCREEN_WAVE_STEPS_H
#define MML2_SCREEN_WAVE_STEPS_H

#include "entity.h"
#include "state_tables.h"

typedef struct ScreenWaveData {
    uint8_t scroll;
    uint8_t _01;
    uint8_t unusedStartupByte;
    uint8_t _03;
    uint16_t lowSettingBits;
    uint16_t highSettingBit;
    uint8_t strength;
    uint8_t _09[7];
} ScreenWaveData;

extern Handler g_screenWaveStates2[3];
extern void (*g_screenWaveVariants[])(Unit *self, ScreenWaveData *data);

void ScreenWave_Run(Unit *self, ScreenWaveData *data);

#endif

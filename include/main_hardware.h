#ifndef MML2_MAIN_HARDWARE_H
#define MML2_MAIN_HARDWARE_H

#include "ps1_libapi.h"
#include "scalar_types.h"
#include "main_tables.h"

#define ROOT_COUNTER_2 0xF2000002u

#define g_audioTimerEvent (*(uint32_t *)&g_audioState.timerEventHandle)
extern uint8_t g_debugTextBuffer[];
extern uint8_t *g_debugTextEnd;
extern signed char g_debugTextPage;
extern signed char g_selectedDebugTextPage;

void StopAudioTimer(void);
void InitializeDebugText(void);

#endif

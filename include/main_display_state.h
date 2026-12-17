#ifndef MML2_MAIN_DISPLAY_STATE_H
#define MML2_MAIN_DISPLAY_STATE_H

#include "scalar_types.h"

extern volatile uint32_t g_vsyncCounter;

void IncrementVSyncCounter(void);
void SetPrimPacketBank(int bank);

#endif

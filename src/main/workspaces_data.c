#include "input_vibration.h"

void AdvanceVibration(void);
void HoldVibration(void);

/* 0x8006B330 */
void (*g_vibrationUpdates[])(void) = {
    AdvanceVibration,
    HoldVibration,
};

#ifndef MML2_MAIN_WORKSPACES_H
#define MML2_MAIN_WORKSPACES_H

#include "scalar_types.h"

/* How much the large motor's strength drops each frame; ResetVibration clears the whole word. */
typedef union VibrationFadeStep {
    uint32_t word;
    signed char step;
} VibrationFadeStep;

extern VibrationFadeStep g_vibrationFadeStep;

void ClearHitSpheres(void);
void ResetVibration(void);

#endif

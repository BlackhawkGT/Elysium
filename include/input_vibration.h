#ifndef MML2_INPUT_VIBRATION_H
#define MML2_INPUT_VIBRATION_H

#include "main_workspaces.h"

typedef union VibrationState {
    struct {
        uint32_t pending;
        uint32_t motors;
    } words;
    struct {
        signed char active;
        uint8_t update;
        signed char smallMotorDone;
        signed char largeMotorDone;
        uint8_t smallMotor;
        uint8_t smallMotorTime;
        uint8_t largeMotorStrength;
        uint8_t largeMotorTime;
    } values;
} VibrationState;

extern VibrationState g_vibrationState;

extern void (*g_vibrationUpdates[])(void);

void StartVibrationFromShortPoint(uint32_t smallMotor, uint32_t largeMotor, uint32_t nearDistance, uint32_t farDistance,
                                  const int16_t *position);

#endif

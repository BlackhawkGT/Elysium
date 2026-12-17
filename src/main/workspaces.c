#include "ps1_libgte.h"
#include "main_workspaces.h"
#include "controller.h"
#include "input_vibration.h"
#include "gameplay_state.h"
#include "camera.h"
#include "entity.h"
#include "position_math_functions.h"
#include "game_globals.h"

uint32_t g_hitSphereCount;
VibrationState g_vibrationState;
VibrationFadeStep g_vibrationFadeStep;

/* 0x800426F4 */
void ClearHitSpheres(void)
{
    g_hitSphereCount = 0;
}

/* 0x80046FF4 */
void ResetVibration(void)
{
    g_vibrationState.words.pending = 0;
    g_vibrationState.words.motors = 0;
    g_vibrationFadeStep.word = 0;
}

/* 0x8004717C */
void StartVibration(uint32_t motorSettings, uint32_t largeMotorSettings)
{
    uint32_t strength;
    GameplayState *gameplay = &g_gameplayState;
    if (*(signed char *)&gameplay->buttonSettings.values.vibrationOff == 0 && gameplay->gameMode != 2) {
        strength = largeMotorSettings & 0xffff;
        g_vibrationState.words.pending = 1;
        if (strength >= g_vibrationState.values.largeMotorStrength || (largeMotorSettings >> 24) != 0) {
            g_vibrationState.values.smallMotorTime = motorSettings >> 8;
            g_vibrationState.values.largeMotorTime = largeMotorSettings >> 8;
            g_vibrationState.values.smallMotor = motorSettings;
            g_vibrationState.values.largeMotorStrength = strength;
            g_vibrationFadeStep.step = largeMotorSettings >> 16;
        }
    }
}

/* 0x800471EC */
void StartVibrationFromPoint(uint32_t strengths, uint32_t settings, int nearDistance, uint32_t farDistance,
                             const EntityPosition *source)
{
    EntityPosition difference;
    uint32_t delta;
    uint32_t distance;
    uint32_t newStrength;
    uint32_t distanceRange;
    GameplayState *gameplay = &g_gameplayState;
    if (*(signed char *)&gameplay->buttonSettings.values.vibrationOff == 0 && gameplay->gameMode != 2) {
        difference.x.value = (int32_t)((uint32_t)g_cameraState.position.x - source->x.parts.units);
        difference.y.value = (int32_t)((uint32_t)g_cameraState.position.y - source->y.parts.units);
        difference.z.value = (int32_t)((uint32_t)g_cameraState.position.z - source->z.parts.units);
        g_vibrationState.words.pending = 1;
        distance = SquareRoot0((uint32_t)difference.x.value * difference.x.value +
                               (uint32_t)difference.y.value * difference.y.value +
                               (uint32_t)difference.z.value * difference.z.value);
        if (distance <= farDistance) {
            /* Dead code - the clamp is stored in the last difference component and never used. */
            if (distance < (uint32_t)nearDistance)
                difference.z.value = nearDistance;
            delta = farDistance - distance;
            distanceRange = farDistance - nearDistance;
            newStrength = (delta * (settings & 0xffff)) / distanceRange + 1;
            if (newStrength >= g_vibrationState.values.largeMotorStrength || (settings >> 24) != 0) {
                g_vibrationState.values.smallMotor = (char)((delta * (strengths & 0xffff)) / distanceRange) + 1;
                g_vibrationState.values.largeMotorStrength = newStrength;
                g_vibrationState.values.smallMotorTime = (char)((delta * (strengths >> 8 & 0xff)) / distanceRange) + 1;
                g_vibrationState.values.largeMotorTime = (char)((delta * (settings >> 8 & 0xff)) / distanceRange) + 1;
                g_vibrationFadeStep.step = (char)((delta * (settings >> 16 & 0xff)) / distanceRange) + 1;
            }
        }
    }
}

/* 0x80047008 */
/* The motor bytes go straight to the pad. */
void UpdateVibration(void)
{
    ControllerState *controller;
    if (g_vibrationState.values.active != 0) {
        g_vibrationUpdates[g_vibrationState.values.update]();
        controller = &g_controller0;
        if (controller->extendedType != 0) {
            controller->actuators[0] = g_vibrationState.values.smallMotor;
            controller->actuators[1] = g_vibrationState.values.largeMotorStrength;
        } else if ((g_vibrationState.values.smallMotor | g_vibrationState.values.largeMotorStrength) != 0) {
            controller->actuators[0] = 0x40;
            controller->actuators[1] = 1;
        } else {
            controller->actuators[0] = 0x40;
            controller->actuators[1] = 0;
        }
    }
}

/* 0x80047174 */
void HoldVibration(void)
{
}

/* 0x800470A8 */
void AdvanceVibration(void)
{
    if (g_vibrationState.values.smallMotorDone == 0) {
        --g_vibrationState.values.smallMotorTime;
        if (g_vibrationState.values.smallMotorTime == 0) {
            g_vibrationState.values.smallMotor = 0;
            ++g_vibrationState.values.smallMotorDone;
        }
    }
    if (g_vibrationState.values.largeMotorDone == 0) {
        if (g_vibrationState.values.largeMotorTime != 0 && --g_vibrationState.values.largeMotorTime == 0) {
            g_vibrationState.values.largeMotorStrength = 0;
            ++g_vibrationState.values.largeMotorDone;
        } else if (g_vibrationState.values.largeMotorStrength > g_vibrationFadeStep.step) {
            g_vibrationState.values.largeMotorStrength -= g_vibrationFadeStep.step;
        } else {
            g_vibrationState.values.largeMotorStrength = 0;
            ++g_vibrationState.values.largeMotorDone;
        }
    }
    if ((g_vibrationState.values.smallMotor | g_vibrationState.values.largeMotorStrength) == 0) {
        g_vibrationState.words.pending = 0;
    }
}

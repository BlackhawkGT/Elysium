#include "matrix_battery_states.h"
#include "state_tables.h"

void MatrixBattery_Init(Actor *self);
void MatrixBattery_RunStep(Actor *self);

/* 0x800F3E44 */
ActorFunc g_matrixBatteryStates[] = {
    MatrixBattery_Init,
    MatrixBattery_RunStep,
    MatrixBattery_Defeated,
};

/* 0x800F3E20 */
PaddedShortVector g_matrixBatterySmokePoints[3] = {
    { 64, -740, 256, 0 },
    { 192, -464, 0, 0 },
    { -192, -464, 64, 0 },
};

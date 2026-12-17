#ifndef MML2_MATRIX_BATTERY_STATES_H
#define MML2_MATRIX_BATTERY_STATES_H

#include "entity.h"

void MatrixBattery_Defeated(Actor *self);
void MatrixBattery_FireStraightShells(Actor *self);
void MatrixBattery_Die(Actor *self);
void MatrixBattery_FallAndRemove(Actor *self);
Model *MatrixBattery_SpawnSmoke(uint16_t *position, int kind, int smokeValue);

#endif

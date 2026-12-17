#ifndef MML2_CALINCA_TRAIN_FUNCTIONS_H
#define MML2_CALINCA_TRAIN_FUNCTIONS_H

#include "effect_functions.h"

struct Model;

void CalincaTrain_YosyonkeCity_Init(struct Model *self);
void UpdateCalincaTrain_CalincaTundra(struct Model *self);
extern ModelFunc g_calincaTrainStates[3];

#endif

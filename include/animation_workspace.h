#ifndef MML2_ANIMATION_WORKSPACE_H
#define MML2_ANIMATION_WORKSPACE_H

#include "geometry_types.h"
#include "scalar_types.h"

extern uint8_t *g_matrixStackTop;

#define MATRIX_STACK_TOP_AT_ADDRESS g_matrixStackTop

void PushAnimationWorkspace(const MATRIX *source);
void PopAnimationWorkspace(MATRIX *destination);

#endif

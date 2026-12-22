#include "collision_shape.h"
#include "state_tables.h"

void MatrixBatteryShell_Init(SceneObject *self);
void MatrixBatteryShell_FlyInArc(SceneObject *self);
void MatrixBatteryShell_ExplodeAlongPath(SceneObject *self);
void MatrixBatteryShell_ExplodeOnImpact(SceneObject *self);

/* 0x800F4120 */
SceneObjectFunc g_matrixBatteryShellStates[] = {
    MatrixBatteryShell_Init,
    MatrixBatteryShell_FlyInArc,
    MatrixBatteryShell_ExplodeAlongPath,
    MatrixBatteryShell_ExplodeOnImpact,
};

#include "state_tables.h"

void EnergyBallShot_Init(SceneObject *self);
void EnergyBallShot_Fly(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x800FD830 in DAT/ST0E01T.BIN */
SceneObjectFunc g_energyBallShotStates[] = {
    EnergyBallShot_Init,
    EnergyBallShot_Fly,
    HomingSparkBall_Remove,
};

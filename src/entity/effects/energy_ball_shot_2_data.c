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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_energy_ball_shot_2_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST0ET.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST1001T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST10T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST12T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST13T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST14T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST22T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST27T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST34T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {"DAT/ST38T.BIN", (void *)&g_energyBallShotStates, sizeof(g_energyBallShotStates)},
    {0},
};

#include "collision_shape.h"
#include "state_tables.h"

void HomingEnergyBall_Init(SceneObject *self);
void HomingEnergyBall_RiseThenHome(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x800FC71C in DAT/ST37T.BIN */
SceneObjectFunc g_homingEnergyBallStates[] = {
    HomingEnergyBall_Init,
    HomingEnergyBall_RiseThenHome,
    HomingSparkBall_Remove,
};

/* 0x800FC710 in DAT/ST37T.BIN */
CollisionShape g_homingEnergyBallCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_homing_energy_ball_data[] = {
    {"DAT/ST37T.BIN", (void *)&g_homingEnergyBallCollisionShape, sizeof(g_homingEnergyBallCollisionShape)},
    {"DAT/ST37T.BIN", (void *)&g_homingEnergyBallStates, sizeof(g_homingEnergyBallStates)},
    {"DAT/ST38T.BIN", (void *)&g_homingEnergyBallCollisionShape, sizeof(g_homingEnergyBallCollisionShape)},
    {"DAT/ST38T.BIN", (void *)&g_homingEnergyBallStates, sizeof(g_homingEnergyBallStates)},
    {"DAT/ST44T.BIN", (void *)&g_homingEnergyBallCollisionShape, sizeof(g_homingEnergyBallCollisionShape)},
    {"DAT/ST44T.BIN", (void *)&g_homingEnergyBallStates, sizeof(g_homingEnergyBallStates)},
    {"DAT/ST50T.BIN", (void *)&g_homingEnergyBallCollisionShape, sizeof(g_homingEnergyBallCollisionShape)},
    {"DAT/ST50T.BIN", (void *)&g_homingEnergyBallStates, sizeof(g_homingEnergyBallStates)},
    {0},
};

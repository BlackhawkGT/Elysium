#include "bal_kacche_defense_actions.h"
#include "state_tables.h"
#include "scalar_types.h"

void BalKacche_Patroller_PatrolThenApproach(Actor *self);
void BalKacche_Patroller_SprayPlayerWithSpores(Actor *self);
void BalKacche_Patroller_ChargeAtPlayer(Actor *self);
void BalKacche_Patroller_FlyHome(Actor *self);
void BalKacche_RecoverFromStun(Actor *self);
void BalKacche_Patroller_Die(Actor *self);
void BalKacche_Patroller_RiseThenSetHome(Actor *self);

/* 0x80104648 in DAT/ST42T.BIN */
ActorFunc g_balKacchePatrollerSteps[] = {
    BalKacche_Patroller_PatrolThenApproach,
    BalKacche_Patroller_SprayPlayerWithSpores,
    BalKacche_Patroller_ChargeAtPlayer,
    BalKacche_Patroller_FlyHome,
    BalKacche_RecoverFromStun,
    BalKacche_Patroller_Die,
    BalKacche_Patroller_RiseThenSetHome,
};

/* 0x80100B2C in DAT/ST27T.BIN */
CollisionShape g_balKacchePatrollerCollisionShape = {
    -80, 80, -80, 80, -80, 80,
};

/* 0x80100B38 in DAT/ST27T.BIN */
CollisionCylinder g_balKacchePatrollerExtraCollisionShapes[1] = {
    { 0, 0, 0, 80, -80, 80 },
};

/* 0x80100B50 in DAT/ST27T.BIN */
uint8_t g_balKacchePatrollerVariants[4] = {
    0,
    1,
    1,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_bal_kacche_defense_area_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_balKacchePatrollerCollisionShape, sizeof(g_balKacchePatrollerCollisionShape)},
    {"DAT/ST27T.BIN", (void *)&g_balKacchePatrollerExtraCollisionShapes, sizeof(g_balKacchePatrollerExtraCollisionShapes)},
    {"DAT/ST27T.BIN", (void *)&g_balKacchePatrollerSteps, sizeof(g_balKacchePatrollerSteps)},
    {"DAT/ST27T.BIN", (void *)&g_balKacchePatrollerVariants, sizeof(g_balKacchePatrollerVariants)},
    {"DAT/ST34T.BIN", (void *)&g_balKacchePatrollerCollisionShape, sizeof(g_balKacchePatrollerCollisionShape)},
    {"DAT/ST34T.BIN", (void *)&g_balKacchePatrollerExtraCollisionShapes, sizeof(g_balKacchePatrollerExtraCollisionShapes)},
    {"DAT/ST34T.BIN", (void *)&g_balKacchePatrollerSteps, sizeof(g_balKacchePatrollerSteps)},
    {"DAT/ST34T.BIN", (void *)&g_balKacchePatrollerVariants, sizeof(g_balKacchePatrollerVariants)},
    {"DAT/ST42T.BIN", (void *)&g_balKacchePatrollerCollisionShape, sizeof(g_balKacchePatrollerCollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_balKacchePatrollerExtraCollisionShapes, sizeof(g_balKacchePatrollerExtraCollisionShapes)},
    {"DAT/ST42T.BIN", (void *)&g_balKacchePatrollerSteps, sizeof(g_balKacchePatrollerSteps)},
    {"DAT/ST42T.BIN", (void *)&g_balKacchePatrollerVariants, sizeof(g_balKacchePatrollerVariants)},
    {0},
};

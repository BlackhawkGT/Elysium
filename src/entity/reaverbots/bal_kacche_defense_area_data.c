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

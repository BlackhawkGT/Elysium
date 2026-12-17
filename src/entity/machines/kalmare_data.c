#include "game_globals.h"
#include "machine_functions.h"
#include "state_tables.h"
#include "scalar_types.h"

void Kalmare_Init(Actor *self, KalmareData *data);
void Kalmare_RunStep(Actor *self, KalmareData *data);
void Kalmare_Explode(Actor *self, KalmareData *data);
void Kalmare_WaitForPlayer(Actor *self, KalmareData *data);
void Kalmare_FollowPlayer(Actor *self, KalmareData *data);
void Kalmare_SprayGas(Actor *self, KalmareData *data);
void Kalmare_CarryAndThrow(Actor *self, KalmareData *data);
void Kalmare_RiseFromGround(Actor *self);

/* 0x800FB36C */
void (*g_kalmareStates[])(Actor *self, KalmareData *data) = {
    Kalmare_Init,
    Kalmare_RunStep,
    Kalmare_Explode,
};

/* 0x800FB378 */
Handler g_kalmareSteps[] = {
    Kalmare_WaitForPlayer, Kalmare_FollowPlayer, Kalmare_SprayGas, Kalmare_CarryAndThrow, Kalmare_RiseFromGround,
};

/* 0x800FB354 */
CollisionShape g_kalmareCollisionShape = {
    -48, 48, -96, 96, -48, 48,
};

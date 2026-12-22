#include "collision_shape.h"
#include "game_globals.h"
#include "juunid_dispatch.h"
#include "state_tables.h"

void Juunid_Init(Model *self);
void Juunid_RunMoveSteps(Model *self);
void Juunid_ExplodeAndDropPickups(Model *self);

/* 0x800FB864 in DAT/ST36T.BIN */
ModelFunc g_juunidStates[] = {
    Juunid_Init,
    Juunid_RunMoveSteps,
    Juunid_ExplodeAndDropPickups,
};

void Juunid_StartPatrol(Model *self);
void Juunid_Patrol(Model *self);
void Juunid_RollAtPlayer(Model *self);
void Juunid_StopRolling(Model *self);

/* 0x800FB870 in DAT/ST36T.BIN */
ModelFunc g_juunidMoveSteps[] = {
    Juunid_StartPatrol,
    Juunid_Patrol,
    Juunid_RollAtPlayer,
    Juunid_StopRolling,
};

/* JP 0x800FB880; US 0x800FB868 in DAT/ST36T.BIN */
int16_t g_unusedJuunidThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x800FB84C in DAT/ST36T.BIN */
CollisionShape g_juunidCollisionShape = { -64, 64, -64, 64, -64, 64 };

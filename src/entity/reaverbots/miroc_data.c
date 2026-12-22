#include "collision_shape.h"
#include "game_functions.h"
#include "game_globals.h"
#include "miroc_states.h"
#include "scalar_types.h"
#include "state_tables.h"

void Miroc_WaitForPlayer(Actor *self);
void Miroc_Wander(Actor *self);
void Miroc_FallToFloor(Actor *self);
void Miroc_LeapAtPlayer(Actor *self);
void Miroc_FollowRoute(Actor *self);
void Miroc_KnockedBack(Actor *self);
void Miroc_TurnAfterWallHit(Actor *self);

/* 0x800FE894 in DAT/ST2DT.BIN */
ActorFunc g_mirocSteps[] = {
    Miroc_WaitForPlayer, Miroc_Wander,      Miroc_FallToFloor, DoNothing,
    Miroc_LeapAtPlayer,  Miroc_FollowRoute, Miroc_KnockedBack, Miroc_TurnAfterWallHit,
};

void Miroc_Init(Actor *self);
void Miroc_RunStep(Actor *self);
void Miroc_RunLiftedSteps(Actor *self);
void Miroc_Die(Actor *self);
void Miroc_Vanish(Actor *self);
void Mirumijee_Despawn(Actor *self);
void Miroc_Carried(Actor *self);

/* 0x800FE87C in DAT/ST2DT.BIN */
ActorFunc g_mirocStates[] = {
    Miroc_Init, Miroc_RunStep, Miroc_RunLiftedSteps, Miroc_Die, Miroc_Vanish, Mirumijee_Despawn,
};

/* 0x800FE8C4 in DAT/ST2DT.BIN */
ActorFunc g_mirocLiftedSteps[] = {
    Miroc_Carried,
    Miroc_FallAndRecover,
};

/* 0x800FE8B4 in DAT/ST2DT.BIN */
int16_t g_mirocVanishSpotsX[4] = {
    0,
    -56,
    56,
    0,
};

/* 0x800FE8BC in DAT/ST2DT.BIN */
int16_t g_mirocVanishSpotsZ[4] = {
    -64,
    32,
    32,
    0,
};

/* 0x800FF238 in DAT/ST50T.BIN */
int16_t g_mirocRoute0[8] = {
    2048, 1024, 3072, 3072, 0, -256, 1, 0,
};

/* 0x800FF248 in DAT/ST50T.BIN */
int16_t g_mirocRoute1[8] = {
    2048, -128, 1024, -2176, 2048, 1024, 1, 0,
};

/* 0x800FF258 in DAT/ST50T.BIN */
int16_t g_mirocRoute2[6] = {
    3072, 3584, 0, -1024, 1, 0,
};

/* 0x800FF264 in DAT/ST50T.BIN */
int16_t g_mirocRoute3[6] = {
    3072, 3712, 0, -1024, 1, 0,
};

/* 0x800FF270 in DAT/ST50T.BIN */
/* 0x800FE86C in DAT/ST2DT.BIN */
int16_t *g_mirocRoutes[4] = {
    g_mirocRoute0,
    g_mirocRoute1,
    g_mirocRoute2,
    g_mirocRoute3,
};

/* 0x800FE804 in DAT/ST2DT.BIN */
CollisionShape g_mirocCollisionShapes[2] = {
    { -24, 24, -128, 0, -48, 32 },
    { -72, 72, -384, 0, -144, 96 },
};

/* 0x800FE81C in DAT/ST2DT.BIN */
CollisionCylinder g_mirocExtraCollisionShapes[2] = {
    { 0, 0, 0, 64, -64, 64 },
    { 0, 0, 0, 64, -64, 64 },
};

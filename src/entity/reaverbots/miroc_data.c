#include "game_functions.h"
#include "miroc_states.h"
#include "state_tables.h"
#include "scalar_types.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_miroc_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_mirocLiftedSteps, sizeof(g_mirocLiftedSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocStates, sizeof(g_mirocStates)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocSteps, sizeof(g_mirocSteps)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocVanishSpotsX, sizeof(g_mirocVanishSpotsX)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocVanishSpotsZ, sizeof(g_mirocVanishSpotsZ)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocLiftedSteps, sizeof(g_mirocLiftedSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocStates, sizeof(g_mirocStates)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocSteps, sizeof(g_mirocSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocVanishSpotsX, sizeof(g_mirocVanishSpotsX)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocVanishSpotsZ, sizeof(g_mirocVanishSpotsZ)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocLiftedSteps, sizeof(g_mirocLiftedSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocStates, sizeof(g_mirocStates)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocSteps, sizeof(g_mirocSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocVanishSpotsX, sizeof(g_mirocVanishSpotsX)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocVanishSpotsZ, sizeof(g_mirocVanishSpotsZ)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocLiftedSteps, sizeof(g_mirocLiftedSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocStates, sizeof(g_mirocStates)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocSteps, sizeof(g_mirocSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocVanishSpotsX, sizeof(g_mirocVanishSpotsX)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocVanishSpotsZ, sizeof(g_mirocVanishSpotsZ)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocLiftedSteps, sizeof(g_mirocLiftedSteps)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocStates, sizeof(g_mirocStates)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocSteps, sizeof(g_mirocSteps)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocVanishSpotsX, sizeof(g_mirocVanishSpotsX)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocVanishSpotsZ, sizeof(g_mirocVanishSpotsZ)},
    {"DAT/ST50T.BIN", (void *)&g_mirocLiftedSteps, sizeof(g_mirocLiftedSteps)},
    {"DAT/ST50T.BIN", (void *)&g_mirocStates, sizeof(g_mirocStates)},
    {"DAT/ST50T.BIN", (void *)&g_mirocSteps, sizeof(g_mirocSteps)},
    {"DAT/ST50T.BIN", (void *)&g_mirocVanishSpotsX, sizeof(g_mirocVanishSpotsX)},
    {"DAT/ST50T.BIN", (void *)&g_mirocVanishSpotsZ, sizeof(g_mirocVanishSpotsZ)},
    {0},
};

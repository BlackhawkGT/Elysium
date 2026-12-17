#include "juunid_dispatch.h"
#include "state_tables.h"
#include "game_globals.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_juunid_data[] = {
    {"DAT/ST36T.BIN", (void *)&g_juunidMoveSteps, sizeof(g_juunidMoveSteps)},
    {"DAT/ST36T.BIN", (void *)&g_juunidStates, sizeof(g_juunidStates)},
    {"DAT/ST36T.BIN", (void *)&g_unusedJuunidThrowData, sizeof(g_unusedJuunidThrowData)},
    {"DAT/ST37T.BIN", (void *)&g_juunidMoveSteps, sizeof(g_juunidMoveSteps)},
    {"DAT/ST37T.BIN", (void *)&g_juunidStates, sizeof(g_juunidStates)},
    {"DAT/ST37T.BIN", (void *)&g_unusedJuunidThrowData, sizeof(g_unusedJuunidThrowData)},
    {"DAT/ST38T.BIN", (void *)&g_juunidMoveSteps, sizeof(g_juunidMoveSteps)},
    {"DAT/ST38T.BIN", (void *)&g_juunidStates, sizeof(g_juunidStates)},
    {"DAT/ST38T.BIN", (void *)&g_unusedJuunidThrowData, sizeof(g_unusedJuunidThrowData)},
    {"DAT/ST4DT.BIN", (void *)&g_juunidMoveSteps, sizeof(g_juunidMoveSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_juunidStates, sizeof(g_juunidStates)},
    {"DAT/ST4DT.BIN", (void *)&g_unusedJuunidThrowData, sizeof(g_unusedJuunidThrowData)},
    {"DAT/ST50T.BIN", (void *)&g_juunidMoveSteps, sizeof(g_juunidMoveSteps)},
    {"DAT/ST50T.BIN", (void *)&g_juunidStates, sizeof(g_juunidStates)},
    {"DAT/ST50T.BIN", (void *)&g_unusedJuunidThrowData, sizeof(g_unusedJuunidThrowData)},
    {0},
};

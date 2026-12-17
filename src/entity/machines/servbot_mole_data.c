#include "servbot_mole.h"
#include "state_tables.h"
#include "scalar_types.h"

void ServbotMole_Surface(Actor *self);
void ServbotMole_WaitAfterSurfacing(Actor *self);
void ServbotMole_TurnAndApproachPlayer(Actor *self);
void ServbotMole_UnusedTurnAndApproachPlayer(Actor *self);
void ServbotMole_SteerAroundEdge(Actor *self);
void ServbotMole_ShakeAndTurnToPlayer(Actor *self);
void ServbotMole_ChargeAtPlayer(Actor *self);
void ServbotMole_LeapAtPlayer(Actor *self);
void ServbotMole_RecoilBack(Actor *self);
void ServbotMole_ExplodeAndReleaseServbot(Actor *self);

/* 0x80101230 in DAT/ST3C01T.BIN */
ActorFunc g_servbotMoleSteps[] = {
    ServbotMole_Surface,
    ServbotMole_WaitAfterSurfacing,
    ServbotMole_TurnAndApproachPlayer,
    ServbotMole_UnusedTurnAndApproachPlayer,
    ServbotMole_SteerAroundEdge,
    ServbotMole_ShakeAndTurnToPlayer,
    ServbotMole_ChargeAtPlayer,
    ServbotMole_LeapAtPlayer,
    ServbotMole_RecoilBack,
    ServbotMole_ExplodeAndReleaseServbot,
};

/* 0x80101800 */
ServbotMoleData *g_servbotMoleData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_servbot_mole_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_servbotMoleData, sizeof(g_servbotMoleData)},
    {"DAT/ST3C01T.BIN", (void *)&g_servbotMoleSteps, sizeof(g_servbotMoleSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_servbotMoleData, sizeof(g_servbotMoleData)},
    {"DAT/ST3CT.BIN", (void *)&g_servbotMoleSteps, sizeof(g_servbotMoleSteps)},
    {0},
};

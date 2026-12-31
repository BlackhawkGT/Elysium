#include "scalar_types.h"
#include "servbot_mole.h"
#include "state_tables.h"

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

/* 0x80101270 */
uint32_t g_servbotMoleVoices[8] = {
    0, 1, 2, 0, 1, 2, 0, 1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_servbot_mole_data[] = {
    {"DAT/ST3C01T.BIN", &g_servbotMoleData, sizeof(g_servbotMoleData)},
    {"DAT/ST3CT.BIN", &g_servbotMoleData, sizeof(g_servbotMoleData)},
    {0},
};

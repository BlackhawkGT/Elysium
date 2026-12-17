#include "state_tables.h"

void Guildmaster_FlyingShipDockScene_Init(Actor *self);
void Guildmaster_FlyingShipDockScene_RunVariant(Actor *self);

/* 0x8010719C in DAT/ST1703T.BIN */
ActorFunc g_guildmasterFlyingShipDockSceneStates[] = {
    Guildmaster_FlyingShipDockScene_Init,
    Guildmaster_FlyingShipDockScene_RunVariant,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_guildmaster_nino_arrival_2_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_guildmasterFlyingShipDockSceneStates, sizeof(g_guildmasterFlyingShipDockSceneStates)},
    {"DAT/ST1704T.BIN", (void *)&g_guildmasterFlyingShipDockSceneStates, sizeof(g_guildmasterFlyingShipDockSceneStates)},
    {"DAT/ST1706T.BIN", (void *)&g_guildmasterFlyingShipDockSceneStates, sizeof(g_guildmasterFlyingShipDockSceneStates)},
    {"DAT/ST17T.BIN", (void *)&g_guildmasterFlyingShipDockSceneStates, sizeof(g_guildmasterFlyingShipDockSceneStates)},
    {0},
};

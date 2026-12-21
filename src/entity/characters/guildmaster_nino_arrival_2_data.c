#include "state_tables.h"

void Guildmaster_FlyingShipDockScene_Init(Actor *self);
void Guildmaster_FlyingShipDockScene_RunVariant(Actor *self);

/* 0x8010719C in DAT/ST1703T.BIN */
ActorFunc g_guildmasterFlyingShipDockSceneStates[] = {
    Guildmaster_FlyingShipDockScene_Init,
    Guildmaster_FlyingShipDockScene_RunVariant,
};

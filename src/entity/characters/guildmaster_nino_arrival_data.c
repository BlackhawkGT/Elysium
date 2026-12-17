#include "state_tables.h"
#include "game_functions.h"
#include "collision_shape.h"

void Guildmaster_NinoArrival_PlayIntroAnimations(Actor *self);
void Guildmaster_NinoArrival_WalkToCenter(Actor *self);
void Guildmaster_NinoArrival_PoseFacingCenter(Actor *self);

/* 0x800F2684 */
ActorFunc g_guildmasterNinoArrivalSteps[] = {
    Guildmaster_NinoArrival_PlayIntroAnimations,
    Guildmaster_NinoArrival_WalkToCenter,
    Guildmaster_NinoArrival_PoseFacingCenter,
};

void Guildmaster_FlyingShipDockScene_WalkInThenBlinkOnCues(Actor *self);
void DoNothingForActor(Actor *self);

/* 0x801071A4 in DAT/ST1703T.BIN */
ActorFunc g_guildmasterFlyingShipDockSceneSteps[] = {
    Guildmaster_FlyingShipDockScene_WalkInThenBlinkOnCues,
    DoNothingForActor,
    DoNothing,
};

/* 0x80107190 */
CollisionShape g_guildmasterFlyingShipDockSceneCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_guildmaster_nino_arrival_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_guildmasterFlyingShipDockSceneCollisionShape, sizeof(g_guildmasterFlyingShipDockSceneCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_guildmasterFlyingShipDockSceneSteps, sizeof(g_guildmasterFlyingShipDockSceneSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_guildmasterFlyingShipDockSceneCollisionShape, sizeof(g_guildmasterFlyingShipDockSceneCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_guildmasterFlyingShipDockSceneSteps, sizeof(g_guildmasterFlyingShipDockSceneSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_guildmasterFlyingShipDockSceneCollisionShape, sizeof(g_guildmasterFlyingShipDockSceneCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_guildmasterFlyingShipDockSceneSteps, sizeof(g_guildmasterFlyingShipDockSceneSteps)},
    {"DAT/ST17T.BIN", (void *)&g_guildmasterFlyingShipDockSceneCollisionShape, sizeof(g_guildmasterFlyingShipDockSceneCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_guildmasterFlyingShipDockSceneSteps, sizeof(g_guildmasterFlyingShipDockSceneSteps)},
    {"DAT/ST46T.BIN", (void *)&g_guildmasterNinoArrivalSteps, sizeof(g_guildmasterNinoArrivalSteps)},
    {0},
};

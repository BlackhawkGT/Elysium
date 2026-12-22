#include "collision_shape.h"
#include "game_functions.h"
#include "state_tables.h"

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

void Guildmaster_FlyingShipDockScene_Init(Actor *self);
void Guildmaster_FlyingShipDockScene_RunVariant(Actor *self);

/* 0x8010719C in DAT/ST1703T.BIN */
ActorFunc g_guildmasterFlyingShipDockSceneStates[] = {
    Guildmaster_FlyingShipDockScene_Init,
    Guildmaster_FlyingShipDockScene_RunVariant,
};

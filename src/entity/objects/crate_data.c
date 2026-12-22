#include "crate_steps.h"
#include "effect_functions.h"
#include "entity_pool_updates.h"
#include "game_globals.h"
#include "object_functions.h"
#include "state_tables.h"

void Crate_Init(Model *self);
void Crate_RunCarriedSteps(Model *self);
void Crate_RunLaunchedSteps(Model *self);

/* 0x80105BF8 in DAT/ST16T.BIN */
ModelFunc g_crateStates[] = {
    Crate_Init, Crate_RunGroundSteps, Crate_RunCarriedSteps, Crate_RunLaunchedSteps, Crate_BreakApart,
};

void Crate_WaitForLaunch(Model *self);

/* 0x80105C18 in DAT/ST16T.BIN */
ModelFunc g_crateCarriedSteps[] = {
    Crate_HoldUntilThrown,
    Crate_TumbleAndLand,
};

/* 0x80105C20 in DAT/ST16T.BIN */
ModelFunc g_crateLaunchedSteps[] = {
    Crate_WaitForLaunch,
    Crate_TumbleAndLand,
};

/* JP 0x800FC654; US 0x800FC7E8 in DAT/ST37T.BIN */
CollisionCylinder g_motherZoneKeyUnusedExtraCollisionShape[1] = {
    { 0, 0, 0, 256, -512, 512 },
};

void Crate_RestOnGround(Model *self);
void Crate_Fall(Model *self);
void Crate_KnockedFlying(Model *self);

/* 0x80105C0C in DAT/ST16T.BIN */
ModelFunc g_crateGroundSteps[] = {
    Crate_RestOnGround,
    Crate_Fall,
    Crate_KnockedFlying,
};

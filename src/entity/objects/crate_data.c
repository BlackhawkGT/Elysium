#include "entity_pool_updates.h"
#include "object_functions.h"
#include "state_tables.h"
#include "crate_steps.h"
#include "effect_functions.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_crate_data[] = {
    {"DAT/ST16T.BIN", (void *)&g_crateCarriedSteps, sizeof(g_crateCarriedSteps)},
    {"DAT/ST16T.BIN", (void *)&g_crateLaunchedSteps, sizeof(g_crateLaunchedSteps)},
    {"DAT/ST16T.BIN", (void *)&g_crateStates, sizeof(g_crateStates)},
    {"DAT/ST31T.BIN", (void *)&g_crateCarriedSteps, sizeof(g_crateCarriedSteps)},
    {"DAT/ST31T.BIN", (void *)&g_crateLaunchedSteps, sizeof(g_crateLaunchedSteps)},
    {"DAT/ST31T.BIN", (void *)&g_crateStates, sizeof(g_crateStates)},
    {"DAT/ST36T.BIN", (void *)&g_crateCarriedSteps, sizeof(g_crateCarriedSteps)},
    {"DAT/ST36T.BIN", (void *)&g_crateLaunchedSteps, sizeof(g_crateLaunchedSteps)},
    {"DAT/ST36T.BIN", (void *)&g_crateStates, sizeof(g_crateStates)},
    {"DAT/ST37T.BIN", (void *)&g_crateCarriedSteps, sizeof(g_crateCarriedSteps)},
    {"DAT/ST37T.BIN", (void *)&g_crateLaunchedSteps, sizeof(g_crateLaunchedSteps)},
    {"DAT/ST37T.BIN", (void *)&g_crateStates, sizeof(g_crateStates)},
    {"DAT/ST37T.BIN", (void *)&g_motherZoneKeyUnusedExtraCollisionShape, sizeof(g_motherZoneKeyUnusedExtraCollisionShape)},
    {"DAT/ST38T.BIN", (void *)&g_crateCarriedSteps, sizeof(g_crateCarriedSteps)},
    {"DAT/ST38T.BIN", (void *)&g_crateLaunchedSteps, sizeof(g_crateLaunchedSteps)},
    {"DAT/ST38T.BIN", (void *)&g_crateStates, sizeof(g_crateStates)},
    {"DAT/ST4AT.BIN", (void *)&g_crateCarriedSteps, sizeof(g_crateCarriedSteps)},
    {"DAT/ST4AT.BIN", (void *)&g_crateLaunchedSteps, sizeof(g_crateLaunchedSteps)},
    {"DAT/ST4AT.BIN", (void *)&g_crateStates, sizeof(g_crateStates)},
    {0},
};

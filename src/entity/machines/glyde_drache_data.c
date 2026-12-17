#include "effect_functions.h"
#include "glyde_drache_ace_hover_spots.h"
#include "glyde_drache_ace_states.h"
#include "glyde_drache_cruise_states.h"
#include "glyde_drache_defense_states.h"
#include "state_tables.h"
#include "game_functions.h"
#include "glyde_drache_state1.h"
#include "glyde_drache_wandering.h"

#include "game_globals.h"
#include "collision_shape.h"
#include "glyde_drache_nino_roof_variant2.h"
#include "glyde_drache_defense_cruise.h"
void GlydeDracheAce_Variant3_VeerAside(Model *self);
void GlydeDracheAce_Variant3_DescendAndDropBirdbots(Model *self);
void GlydeDracheAce_Variant3_FlyAway(Model *self);
void GlydeDrache_DefensePlatform_TurnFromWall(Model *self);
void GlydeDrache_DefensePlatform_FlyAway(Model *self);

/* 0x80102838 in DAT/ST3001T.BIN */
ModelFunc g_glydeDracheAceVariant3Steps[] = {
    GlydeDracheAce_Variant3_StartWandering,         GlydeDrache_WanderAndWatchPlayer, GlydeDracheAce_Variant3_VeerAside,
    GlydeDracheAce_Variant3_DescendAndDropBirdbots, GlydeDracheAce_Variant3_FlyAway,  GlydeDrache_SwingInPlace,
    GlydeDracheAce_Variant3_TakeOffFromSpot,
};

/* 0x80104EA0 */
ModelFunc g_glydeDracheDefensePlatformSteps[] = {
    GlydeDrache_DefensePlatform_StartCruise,  GlydeDrache_DefensePlatform_Cruise,
    GlydeDrache_DefensePlatform_TurnFromWall, GlydeDracheAce_Variant3_DescendAndDropBirdbots,
    GlydeDrache_DefensePlatform_FlyAway,      GlydeDrache_SwingInPlace,
};

void GlydeDrache_DefensePlatform_Init(Model *self);
void GlydeDrache_DefensePlatform_Fight(Model *self);
void GlydeDracheAce_Init(Model *self);
void GlydeDracheAce_Fight(Model *self);

/* 0x80104E90 */
ModelFunc g_glydeDracheDefensePlatformStates[] = {
    GlydeDrache_DefensePlatform_Init,
    GlydeDrache_DefensePlatform_Fight,
    GlydeDrache_Destroy,
    RemoveModelState,
};

/* 0x801078E8 in DAT/ST1802T.BIN */
ModelFunc g_glydeDracheAceStates[] = {
    GlydeDracheAce_Init,
    GlydeDracheAce_Fight,
    GlydeDrache_Destroy,
    GlydeDracheAce_RetreatSmoking,
};

void GlydeDracheAce_Variant2_StartDescent(Model *self);
void GlydeDracheAce_Variant2_Descend(Model *self);
void GlydeDracheAce_Variant2_Hover(Model *self);

/* 0x801028BC in DAT/ST3001T.BIN */
ModelFunc g_glydeDracheAceVariant2Steps[] = {
    GlydeDracheAce_Variant2_StartDescent,
    GlydeDracheAce_Variant2_Descend,
    GlydeDracheAce_Variant2_Hover,
};

void GlydeDrache_InitByVariant(Model *self);
void GlydeDrache_AccelerateForward(Model *self);
void GlydeDrache_BankingTurn(Model *self);
void GlydeDrache_WeaveAndSpawnRisingSmokeTrail(Model *self);

/* 0x80107978 in DAT/ST1802T.BIN */
ModelFunc g_glydeDracheNinoRoofVariant2Steps[4] = {
    GlydeDrache_InitByVariant,
    GlydeDrache_AccelerateForward,
    GlydeDrache_BankingTurn,
    GlydeDrache_WeaveAndSpawnRisingSmokeTrail,
};

/* 0x80104EC8 */
GlydeDracheTurnLimit g_glydeDracheTurnLimits[8] = {
    { 0, 0 }, { 16, 0 }, { 32, 0 }, { 0, 0 }, { 0, 0 }, { 240, 255 }, { 224, 255 }, { 0, 0 },
};

/* 0x80107840 */
CollisionShape g_glydeDracheNinoRoofCollisionShape[2] = {
    { -128, 128, -240, 240, -250, 250 },
    { -64, 64, -64, 64, -64, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_drache_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_glydeDracheDefensePlatformStates, sizeof(g_glydeDracheDefensePlatformStates)},
    {"DAT/ST15T.BIN", (void *)&g_glydeDracheDefensePlatformSteps, sizeof(g_glydeDracheDefensePlatformSteps)},
    {"DAT/ST15T.BIN", (void *)&g_glydeDracheTurnLimits, sizeof(g_glydeDracheTurnLimits)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeDracheAceStates, sizeof(g_glydeDracheAceStates)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeDracheNinoRoofCollisionShape, sizeof(g_glydeDracheNinoRoofCollisionShape)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeDracheNinoRoofVariant2Steps, sizeof(g_glydeDracheNinoRoofVariant2Steps)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeDracheAceStates, sizeof(g_glydeDracheAceStates)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeDracheNinoRoofCollisionShape, sizeof(g_glydeDracheNinoRoofCollisionShape)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeDracheNinoRoofVariant2Steps, sizeof(g_glydeDracheNinoRoofVariant2Steps)},
    {"DAT/ST18T.BIN", (void *)&g_glydeDracheAceStates, sizeof(g_glydeDracheAceStates)},
    {"DAT/ST18T.BIN", (void *)&g_glydeDracheNinoRoofCollisionShape, sizeof(g_glydeDracheNinoRoofCollisionShape)},
    {"DAT/ST18T.BIN", (void *)&g_glydeDracheNinoRoofVariant2Steps, sizeof(g_glydeDracheNinoRoofVariant2Steps)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeDracheAceStates, sizeof(g_glydeDracheAceStates)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeDracheAceVariant2Steps, sizeof(g_glydeDracheAceVariant2Steps)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeDracheAceVariant3Steps, sizeof(g_glydeDracheAceVariant3Steps)},
    {"DAT/ST30T.BIN", (void *)&g_glydeDracheAceStates, sizeof(g_glydeDracheAceStates)},
    {"DAT/ST30T.BIN", (void *)&g_glydeDracheAceVariant2Steps, sizeof(g_glydeDracheAceVariant2Steps)},
    {"DAT/ST30T.BIN", (void *)&g_glydeDracheAceVariant3Steps, sizeof(g_glydeDracheAceVariant3Steps)},
    {0},
};

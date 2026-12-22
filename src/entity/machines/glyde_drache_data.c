#include "collision_shape.h"
#include "effect_functions.h"
#include "entity_pool_updates.h"
#include "game_functions.h"
#include "game_globals.h"
#include "glyde_drache_ace_hover_spots.h"
#include "glyde_drache_ace_states.h"
#include "glyde_drache_cruise_states.h"
#include "glyde_drache_defense_cruise.h"
#include "glyde_drache_defense_states.h"
#include "glyde_drache_nino_roof_variant2.h"
#include "glyde_drache_platform_init.h"
#include "glyde_drache_scene_motion.h"
#include "glyde_drache_scene_steps.h"
#include "glyde_drache_state1.h"
#include "glyde_drache_steps.h"
#include "glyde_drache_wandering.h"
#include "handler_tables.h"
#include "machine_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

void GlydeDracheAce_Variant3_VeerAside(Model *self);
void GlydeDracheAce_Variant3_DescendAndDropBirdbots(Model *self);
void GlydeDracheAce_Variant3_FlyAway(Model *self);
void GlydeDrache_DefensePlatform_TurnFromWall(Model *self);
void GlydeDrache_DefensePlatform_FlyAway(Model *self);

/* 0x80102838 in DAT/ST3001T.BIN */
ModelFunc g_glydeDracheAceVariant3Steps[] = {
    GlydeDracheAce_Variant3_StartWandering,  GlydeDracheAce_Variant3_WanderAndWatchPlayer,
    GlydeDracheAce_Variant3_VeerAside,       GlydeDracheAce_Variant3_DescendAndDropBirdbots,
    GlydeDracheAce_Variant3_FlyAway,         GlydeDrache_SwingInPlace,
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

void NinoProtectedStructure_Init(Model *self);
void NinoProtectedStructure_TakeHits(Model *self);

/* 0x801050D4 in DAT/ST15T.BIN */
ModelFunc g_ninoProtectedStructureStates[] = {
    NinoProtectedStructure_Init,
    NinoProtectedStructure_TakeHits,
};

/* 0x80105034 in DAT/ST15T.BIN */
int16_t g_ninoProtectedStructureHitCapsules[7][8] = {
    { -1632, -2112, 1792, 72, -1632, -2304, 1792, 0 }, { 1600, -2112, 512, 128, 1600, -2432, 512, 0 },
    { 1600, -2112, 704, 128, 1600, -2432, 704, 0 },    { 1600, -2112, 320, 128, 1600, -2432, 320, 0 },
    { -2464, -2112, 3040, 72, -2464, -2304, 3040, 0 }, { 320, -2368, -320, 400, 320, -2368, 320, 0 },
    { -320, -2368, -320, 400, -320, -2368, 320, 0 },
};

void GlydeDracheAce_RuminoaCity_StartFlight(Model *self);

/* 0x800FFD4C in DAT/ST1902T.BIN */
ModelFunc g_glydeDracheAceRuminoaCitySteps[] = {
    GlydeDracheAce_RuminoaCity_StartFlight,
    GlydeDracheAce_RuminoaCity_MoveForward,
    GlydeDracheAce_RuminoaCity_FollowSceneCues,
};

/* 0x80104F20 */
ModelFunc g_glydeDracheDefensePlatformVariant1Steps[] = {
    GlydeDrache_DefensePlatform_Variant1_StartFlight,
    GlydeDrache_FlyToFixedPoint,
};

void GlydeDracheAce_RuminoaCity_RunStep(Model *self);
void GlydeDracheAce_RuminoaCity_Defeated(Model *self);
void GlydeDrache_NinoRoof_Variant2_Init(Model *self);
void GlydeDrache_NinoRoof_Variant2_FlyAndBank(Model *self);

/* 0x800FFD3C in DAT/ST1902T.BIN */
ModelFunc g_glydeDracheAceRuminoaCityStates[] = {
    GlydeDracheAce_RuminoaCity_Init,
    GlydeDracheAce_RuminoaCity_RunStep,
    GlydeDracheAce_RuminoaCity_Defeated,
    RemoveModelState,
};

/* 0x80107950 in DAT/ST18T.BIN */
CollisionShape g_glydeDracheNinoRoofVariant2CollisionShape[2] = {
    { -128, 128, -240, 240, -250, 250 },
    { -64, 64, -64, 64, -64, 64 },
};

/* 0x80107968 in DAT/ST1802T.BIN */
ModelFunc g_glydeDracheNinoRoofVariant2States[] = {
    GlydeDrache_NinoRoof_Variant2_Init,
    GlydeDrache_NinoRoof_Variant2_FlyAndBank,
    DoNothing,
    RemoveModelState,
};

void GlydeDrache_DefensePlatform_Variant1_RunStep(Model *self);

/* 0x80104F10 */
ModelFunc g_glydeDracheDefensePlatformVariant1States[] = {
    GlydeDrache_DefensePlatform_Variant1_Init,
    GlydeDrache_DefensePlatform_Variant1_RunStep,
    GlydeDrache_Destroy,
    RemoveModelState,
};

/* 0x80104F28 */
EntityPosition g_glydeDracheDestination = { { -67108864 }, { -218103808 }, { 83886080 } };

/* 0x80104F34 */
EntityPosition g_glydeDracheUnusedDestination = { { 100663296 }, { -218103808 }, { -201326592 } };

void GlydeDrache_NinoRoof_ClimbAroundCenter(Model *self);
void GlydeDrache_NinoRoof_CircleAndDropBirdbots(Model *self);
void GlydeDrache_NinoRoof_FireWhileFlyingOut(Model *self);

/* 0x80107868 in DAT/ST1802T.BIN */
ModelFunc g_glydeDracheNinoRoofSteps[] = {
    GlydeDrache_NinoRoof_StartCruise,           GlydeDrache_NinoRoof_Cruise,    GlydeDrache_NinoRoof_ClimbAroundCenter,
    GlydeDrache_NinoRoof_CircleAndDropBirdbots, GlydeDrache_NinoRoof_LeaveArea, GlydeDrache_NinoRoof_FireWhileFlyingOut,
};

/* 0x800FFD24 */
CollisionShape g_glydeDracheAceRuminoaCityCollisionShape[2] = {
    { -128, 128, -240, 240, -250, 250 },
    { -64, 64, -64, 64, -64, 64 },
};

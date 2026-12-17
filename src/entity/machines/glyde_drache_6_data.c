#include "collision_shape.h"
#include "entity_pool_updates.h"
#include "glyde_drache_cruise_states.h"
#include "glyde_drache_scene_motion.h"
#include "glyde_drache_scene_steps.h"
#include "glyde_drache_steps.h"
#include "state_tables.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "glyde_drache_platform_init.h"
#include "glyde_drache_state1.h"

void GlydeDracheAce_RuminoaCity_StartFlight(Model *self);

/* 0x800FFD4C in DAT/ST1902T.BIN */
ModelFunc g_glydeDracheAceRuminoaCitySteps[] = {
    GlydeDracheAce_RuminoaCity_StartFlight,
    GlydeDrache_MoveForward,
    GlydeDrache_FollowSceneCues,
};

/* 0x80104F20 */
ModelFunc g_glydeDracheDefensePlatformVariant1Steps[] = {
    GlydeDrache_DefensePlatform_Variant1_StartFlight,
    GlydeDrache_FlyToFixedPoint,
};

void GlydeDracheAce_RuminoaCity_RunStep(Model *self);
void GlydeDrache_Defeated(Model *self);
void GlydeDrache_NinoRoof_Variant2_Init(Model *self);
void GlydeDrache_NinoRoof_Variant2_FlyAndBank(Model *self);

/* 0x800FFD3C in DAT/ST1902T.BIN */
ModelFunc g_glydeDracheAceRuminoaCityStates[] = {
    GlydeDracheAce_RuminoaCity_Init,
    GlydeDracheAce_RuminoaCity_RunStep,
    GlydeDrache_Defeated,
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_drache_6_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_glydeDracheDefensePlatformVariant1States, sizeof(g_glydeDracheDefensePlatformVariant1States)},
    {"DAT/ST15T.BIN", (void *)&g_glydeDracheDefensePlatformVariant1Steps, sizeof(g_glydeDracheDefensePlatformVariant1Steps)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeDracheNinoRoofVariant2CollisionShape, sizeof(g_glydeDracheNinoRoofVariant2CollisionShape)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeDracheNinoRoofVariant2States, sizeof(g_glydeDracheNinoRoofVariant2States)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeDracheNinoRoofVariant2CollisionShape, sizeof(g_glydeDracheNinoRoofVariant2CollisionShape)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeDracheNinoRoofVariant2States, sizeof(g_glydeDracheNinoRoofVariant2States)},
    {"DAT/ST18T.BIN", (void *)&g_glydeDracheNinoRoofVariant2CollisionShape, sizeof(g_glydeDracheNinoRoofVariant2CollisionShape)},
    {"DAT/ST18T.BIN", (void *)&g_glydeDracheNinoRoofVariant2States, sizeof(g_glydeDracheNinoRoofVariant2States)},
    {"DAT/ST1902T.BIN", (void *)&g_glydeDracheAceRuminoaCityStates, sizeof(g_glydeDracheAceRuminoaCityStates)},
    {"DAT/ST1902T.BIN", (void *)&g_glydeDracheAceRuminoaCitySteps, sizeof(g_glydeDracheAceRuminoaCitySteps)},
    {"DAT/ST19T.BIN", (void *)&g_glydeDracheAceRuminoaCityStates, sizeof(g_glydeDracheAceRuminoaCityStates)},
    {"DAT/ST19T.BIN", (void *)&g_glydeDracheAceRuminoaCitySteps, sizeof(g_glydeDracheAceRuminoaCitySteps)},
    {0},
};

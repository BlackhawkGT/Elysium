#include "collision_shape.h"
#include "effect_functions.h"
#include "flag_names.h"
#include "game_functions.h"
#include "glyde_drache_ace_states.h"
#include "glyde_drache_cruise_states.h"
#include "glyde_drache_defense_cruise.h"
#include "glyde_drache_drops.h"
#include "glyde_drache_nino_defeat.h"
#include "glyde_drache_nino_states.h"
#include "glyde_drache_variant3.h"
#include "handler_tables.h"
#include "machine_functions.h"
#include "state_tables.h"

void GlydeDrache_NinoRoof_Init(Model *self);

/* 0x80107858 in DAT/ST1802T.BIN */
ModelFunc g_glydeDracheNinoRoofStates[] = {
    GlydeDrache_NinoRoof_Init,
    GlydeDrache_NinoRoof_Fight,
    GlydeDrache_NinoRoof_SpinAndCrash,
    RemoveModelState,
};

void GlydeDracheAce_Variant2_InitAndRaiseDust(Model *self);
void GlydeDracheAce_Variant2_DescendAndHover(Model *self);

/* 0x801028AC in DAT/ST3001T.BIN */
ModelFunc g_glydeDracheAceVariant2States[] = {
    GlydeDracheAce_Variant2_InitAndRaiseDust,
    GlydeDracheAce_Variant2_DescendAndHover,
    DoNothing,
    RemoveModelState,
};

/* 0x801078D0 in DAT/ST1802T.BIN */
CollisionShape g_glydeDracheAceCollisionShape[2] = {
    { -128, 128, -240, 240, -250, 250 },
    { -64, 64, -64, 64, -64, 64 },
};

/* 0x80102824 in DAT/ST3001T.BIN */
signed char g_dracheAceTakenSpotCount = 0;

/* 0x80102825 in DAT/ST3001T.BIN */
uint8_t g_dracheAceTakenSpots = 0;

/* 0x80102826 in DAT/ST3001T.BIN */
uint8_t g_glydesBaseDracheAceCount = 8;

/* 0x80102827 in DAT/ST3001T.BIN - unused bytes */
uint8_t g_glydesBaseDracheAceCountPadding = 0;

/* 0x80102828 in DAT/ST3001T.BIN */
ModelFunc g_glydeDracheAceVariant3States[] = {
    GlydeDracheAce_Variant3_Init,
    GlydeDracheAce_Variant3_Fight,
    GlydeDracheAce_Variant3_DefeatSequence,
    RemoveModelState,
};

/* 0x80102874 */
GlydeDracheTurnLimit g_wanderingDracheTurnLimits[8] = {
    { 0, 0 }, { 16, 0 }, { 32, 0 }, { 0, 0 }, { 0, 0 }, { 240, 255 }, { 224, 255 }, { 0, 0 },
};

/* 0x80104E50 in DAT/ST15T.BIN */
PilotSetup g_glydeDracheAceBirdbotDrops[5] = {
    { 2, 0, STAGE_FLAG_DEFENSE_PLATFORM_A_GATE_PILOT_SLOT_1_FREE, -1568, 1792 },
    { 2, 1, STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_1_FREE, 2048, -2560 },
    { 2, 2, STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_1_FREE, 2048, 0 },
    { 2, 3, STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_1_FREE, 2048, 2560 },
    { 0, 0, 24, 0, 0 },
};

void GlydeDracheAce_DiveAtPlayer(Model *self);
void GlydeDracheAce_DoNothing(Model *self);
void GlydeDracheAce_DoNothing2(Model *self);
void GlydeDracheAce_DoNothing3(Model *self);

/* 0x801078F8 in DAT/ST1802T.BIN */
ModelFunc g_glydeDracheAceFightSteps[] = {
    GlydeDracheAce_StartCruise, GlydeDracheAce_Cruise,     GlydeDracheAce_DiveAtPlayer,
    GlydeDracheAce_DoNothing,   GlydeDracheAce_DoNothing2, GlydeDracheAce_DoNothing3,
};

/* 0x80107910 in DAT/ST1802T.BIN */
uint8_t g_unusedGlydeDracheAceWanderTimes[16] = {
    60, 30, 60, 30, 60, 30, 60, 75, 60, 30, 60, 30, 60, 30, 60, 75,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_drache_ace_data[] = {
    {"DAT/ST3001T.BIN", &g_dracheAceTakenSpotCount, sizeof(g_dracheAceTakenSpotCount)},
    {"DAT/ST3001T.BIN", &g_dracheAceTakenSpots, sizeof(g_dracheAceTakenSpots)},
    {"DAT/ST3001T.BIN", &g_glydesBaseDracheAceCount, sizeof(g_glydesBaseDracheAceCount)},
    {"DAT/ST30T.BIN", &g_dracheAceTakenSpotCount, sizeof(g_dracheAceTakenSpotCount)},
    {"DAT/ST30T.BIN", &g_dracheAceTakenSpots, sizeof(g_dracheAceTakenSpots)},
    {"DAT/ST30T.BIN", &g_glydesBaseDracheAceCount, sizeof(g_glydesBaseDracheAceCount)},
    {0},
};

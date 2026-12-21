#include "effect_functions.h"
#include "game_functions.h"
#include "glyde_drache_ace_states.h"
#include "glyde_drache_cruise_states.h"
#include "glyde_drache_nino_states.h"
#include "glyde_drache_variant3.h"
#include "machine_functions.h"
#include "state_tables.h"
#include "glyde_drache_defense_cruise.h"

void GlydeDrache_NinoRoof_ClimbAroundCenter(Model *self);
void GlydeDrache_NinoRoof_CircleAndDropBirdbots(Model *self);
void GlydeDrache_NinoRoof_FireWhileFlyingOut(Model *self);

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
    GlydeDrache_DefeatSequence,
    RemoveModelState,
};

/* 0x80107868 in DAT/ST1802T.BIN */
ModelFunc g_glydeDracheNinoRoofSteps[] = {
    GlydeDrache_NinoRoof_StartCruise,           GlydeDrache_NinoRoof_Cruise,    GlydeDrache_NinoRoof_ClimbAroundCenter,
    GlydeDrache_NinoRoof_CircleAndDropBirdbots, GlydeDrache_NinoRoof_LeaveArea, GlydeDrache_NinoRoof_FireWhileFlyingOut,
};

/* 0x80102874 */
GlydeDracheTurnLimit g_wanderingDracheTurnLimits[8] = {
    { 0, 0 }, { 16, 0 }, { 32, 0 }, { 0, 0 }, { 0, 0 }, { 240, 255 }, { 224, 255 }, { 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_drache_ace_2_data[] = {
    {"DAT/ST3001T.BIN", &g_dracheAceTakenSpotCount, sizeof(g_dracheAceTakenSpotCount)},
    {"DAT/ST3001T.BIN", &g_dracheAceTakenSpots, sizeof(g_dracheAceTakenSpots)},
    {"DAT/ST3001T.BIN", &g_glydesBaseDracheAceCount, sizeof(g_glydesBaseDracheAceCount)},
    {"DAT/ST30T.BIN", &g_dracheAceTakenSpotCount, sizeof(g_dracheAceTakenSpotCount)},
    {"DAT/ST30T.BIN", &g_dracheAceTakenSpots, sizeof(g_dracheAceTakenSpots)},
    {"DAT/ST30T.BIN", &g_glydesBaseDracheAceCount, sizeof(g_glydesBaseDracheAceCount)},
    {0},
};

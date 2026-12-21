#include "glyde_drache_drops.h"
#include "flag_names.h"
#include "state_tables.h"

/* 0x80104E50 in DAT/ST15T.BIN */
PilotSetup g_glydeDracheAceBirdbotDrops[5] = {
    { 2, 0, STAGE_FLAG_DEFENSE_PLATFORM_A_GATE_PILOT_SLOT_1_FREE, -1568, 1792 },
    { 2, 1, STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_1_FREE, 2048, -2560 },
    { 2, 2, STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_1_FREE, 2048, 0 },
    { 2, 3, STAGE_FLAG_DEFENSE_PLATFORM_A_GUN_PILOT_SLOT_1_FREE, 2048, 2560 },
    { 0, 0, 24, 0, 0 },
};

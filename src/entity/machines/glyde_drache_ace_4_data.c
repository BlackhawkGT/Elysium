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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_drache_ace_4_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_glydeDracheAceBirdbotDrops, sizeof(g_glydeDracheAceBirdbotDrops)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeDracheAceBirdbotDrops, sizeof(g_glydeDracheAceBirdbotDrops)},
    {"DAT/ST30T.BIN", (void *)&g_glydeDracheAceBirdbotDrops, sizeof(g_glydeDracheAceBirdbotDrops)},
    {0},
};

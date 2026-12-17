#include "game_functions.h"
#include "state_tables.h"
#include "scalar_types.h"

void GlydesBaseGateKey_Init(Model *self);
void GlydesBaseGateKey_HoverUntilPickedUp(Model *self);

/* 0x80102908 in DAT/ST3001T.BIN */
ModelFunc g_glydesBaseGateKeyStates[] = {
    GlydesBaseGateKey_Init,
    GlydesBaseGateKey_HoverUntilPickedUp,
    RemoveModelState,
};

/* 0x80102914 in DAT/ST3001T.BIN */
uint16_t g_glydeBaseItemFlags[3] = {
    0x3E5,
    0x3E6,
    0x3E7,
};

/* 0x8010291A in DAT/ST3001T.BIN */
/* Unused. The two versions have different values here. */
#if MML2_REGION_JP
uint16_t g_glydeBaseItemFlagsPadding = 0x1040;
#else
uint16_t g_glydeBaseItemFlagsPadding = 0;
#endif

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_pickups_glydes_base_gate_key_2_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_glydeBaseItemFlags, sizeof(g_glydeBaseItemFlags)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeBaseItemFlagsPadding, sizeof(g_glydeBaseItemFlagsPadding)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseGateKeyStates, sizeof(g_glydesBaseGateKeyStates)},
    {"DAT/ST30T.BIN", (void *)&g_glydeBaseItemFlags, sizeof(g_glydeBaseItemFlags)},
    {"DAT/ST30T.BIN", (void *)&g_glydeBaseItemFlagsPadding, sizeof(g_glydeBaseItemFlagsPadding)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseGateKeyStates, sizeof(g_glydesBaseGateKeyStates)},
    {0},
};

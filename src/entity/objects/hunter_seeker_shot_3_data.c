#include "scalar_types.h"
#include "scaled_sprite.h"
#include "state_tables.h"

/* 0x8010B1A4 */
uint32_t g_pl00r0fScaledSpriteColors[4] = {
    0x2020ff,
    0x20c020,
    0x20a0a0,
    0xff2020,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_hunter_seeker_shot_3_data[] = {
    {"COMMON/PL00R0F.BIN", (void *)&g_pl00r0fScaledSpriteColors, sizeof(g_pl00r0fScaledSpriteColors)},
    {0},
};

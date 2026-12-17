#include "state_tables.h"
#include "ground_debris.h"

void GroundDebris_FallFar(Unit *self);
void GroundDebris_FallShort(Unit *self);

/* 0x800FA10C in DAT/ST1001T.BIN */
UnitFunc g_groundDebrisSteps[] = {
    GroundDebris_FallFar,
    GroundDebris_FallShort,
};

/* 0x800FA04C in DAT/ST1001T.BIN */
GroundDebrisStyle g_groundDebrisStyles[3] = {
    { 0, 1, -640, 128, 2, 2 },
    { 1, 1, -512, 64, 2, 1 },
    { 0, 2, -768, 256, 4, 4 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_triangle_shards_3_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST10T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST10T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST1F01T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST1F02T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST1FT.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST20T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST20T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST21T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST21T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST22T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST22T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST40T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST40T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST48T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST48T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST4ET.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {"DAT/ST50T.BIN", (void *)&g_groundDebrisSteps, sizeof(g_groundDebrisSteps)},
    {"DAT/ST50T.BIN", (void *)&g_groundDebrisStyles, sizeof(g_groundDebrisStyles)},
    {0},
};

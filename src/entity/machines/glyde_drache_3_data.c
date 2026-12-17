#include "state_tables.h"
#include "scalar_types.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_drache_3_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_ninoProtectedStructureHitCapsules, sizeof(g_ninoProtectedStructureHitCapsules)},
    {"DAT/ST15T.BIN", (void *)&g_ninoProtectedStructureStates, sizeof(g_ninoProtectedStructureStates)},
    {"DAT/ST16T.BIN", (void *)&g_ninoProtectedStructureHitCapsules, sizeof(g_ninoProtectedStructureHitCapsules)},
    {"DAT/ST16T.BIN", (void *)&g_ninoProtectedStructureStates, sizeof(g_ninoProtectedStructureStates)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoProtectedStructureHitCapsules, sizeof(g_ninoProtectedStructureHitCapsules)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoProtectedStructureStates, sizeof(g_ninoProtectedStructureStates)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoProtectedStructureHitCapsules, sizeof(g_ninoProtectedStructureHitCapsules)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoProtectedStructureStates, sizeof(g_ninoProtectedStructureStates)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoProtectedStructureHitCapsules, sizeof(g_ninoProtectedStructureHitCapsules)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoProtectedStructureStates, sizeof(g_ninoProtectedStructureStates)},
    {"DAT/ST17T.BIN", (void *)&g_ninoProtectedStructureHitCapsules, sizeof(g_ninoProtectedStructureHitCapsules)},
    {"DAT/ST17T.BIN", (void *)&g_ninoProtectedStructureStates, sizeof(g_ninoProtectedStructureStates)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoProtectedStructureHitCapsules, sizeof(g_ninoProtectedStructureHitCapsules)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoProtectedStructureStates, sizeof(g_ninoProtectedStructureStates)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoProtectedStructureHitCapsules, sizeof(g_ninoProtectedStructureHitCapsules)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoProtectedStructureStates, sizeof(g_ninoProtectedStructureStates)},
    {"DAT/ST18T.BIN", (void *)&g_ninoProtectedStructureHitCapsules, sizeof(g_ninoProtectedStructureHitCapsules)},
    {"DAT/ST18T.BIN", (void *)&g_ninoProtectedStructureStates, sizeof(g_ninoProtectedStructureStates)},
    {0},
};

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

#include "skovorod.h"
#include "game_functions.h"

void Skovorod_RockAfterHit(Model *self);

/* 0x800714DC */
ModelFunc g_skovorodRockSteps[] = {
    DoNothing,
    Skovorod_RockAfterHit,
};

/* 0x800714E4 */
int16_t g_skovorodDamagedShipSmokeSpots[3][4] = {
    { 256, -512, -106, 0 },
    { 640, 256, -106, 0 },
    { 384, 2048, -140, 0 },
};

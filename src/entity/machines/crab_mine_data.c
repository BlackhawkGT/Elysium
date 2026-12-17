#include "crab_mine.h"
#include "effect_functions.h"
#include "state_tables.h"
#include "scalar_types.h"

void CrabMine_Init(Model *self);
void CrabMine_FollowPlayer(Model *self);

/* 0x800EF9D4 */
ModelFunc g_crabMineStates[] = {
    CrabMine_Init,
    CrabMine_FollowPlayer,
    CrabMine_Explode,
};

/* 0x800EF9A4 */
int16_t g_crabMineMovingSway[12] = {
    0, 64, 128, 64, 0, -64, -128, -64, 0, 0, 0, 0,
};

/* 0x800EF9BC */
int16_t g_crabMineIdleSway[12] = {
    0, 48, 0, -48, 0, 48, 0, -48, 0, 0, 0, 0,
};

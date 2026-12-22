#include "scalar_types.h"
#include "sera.h"
#include "sera_first_form_states.h"
#include "sera_light_trail_spawns.h"
#include "state_tables.h"

/* 0x800FB074 */
SeraFirstFormStateFunc g_seraFirstFormStates[] = {
    SeraFirstForm_Init,
    SeraFirstForm_Fight,
    SeraFirstForm_PlayDefeatAnimation,
};

/* 0x800FB180 */
signed char g_seraFirstFormCutscenePartFadeDelays[12] = {
    28, 16, 28, 30, 32, 28, 30, 32, 40, 48, 48, 0,
};

/* 0x800FB18C */
SeraLightTrailSpawn g_seraLightTrailSpawns[18] = {
    { 1, 5, 22, 31 },  { 2, 6, 22, 32 },  { 3, 6, 12, 33 },      { 4, 3, 32, 0 },   { 5, 5, 10, 31 },
    { 6, 3, 20, 2 },   { 7, 9, 50, 16 },  { 8, 9, 60, 16 },      { 9, 10, 40, 32 }, { 10, 10, 60, 32 },
    { 13, 5, 32, 32 }, { 18, 6, 22, 31 }, { 40, 6, 32, 32 },     { 41, 3, 20, 1 },  { 43, 5, 52, 32 },
    { 49, 3, 36, 4 },  { 74, 6, 22, 32 }, { -1, 255, 255, 255 },
};

/* 0x800FB23C */
int16_t g_seraFirstFormSparkSpawns[180] = {
    5,   5,  0, 0,    7,   6, 0, 0,    10,  6,  0,  0,    13,  7, 0, 0,    14,  8, 0, 0,    25,  2, 0, 2080,
    30,  3,  0, 2000, 40,  4, 0, 2048, 50,  7,  0,  0,    60,  9, 0, 0,    70,  9, 0, 0,    81,  7, 0, 0,
    90,  10, 0, 0,    100, 3, 0, 2048, 105, 3,  0,  1792, 110, 6, 0, 0,    150, 5, 0, 0,    180, 4, 0, 1792,
    190, 5,  0, 1792, 250, 5, 0, 0,    300, 4,  0,  2048, 350, 2, 0, 2176, 351, 8, 0, 1280, 352, 2, 0, 2160,
    400, 2,  0, 1792, 450, 8, 0, 0,    500, 3,  0,  2048, 510, 8, 0, 768,  520, 8, 0, 1280, 580, 8, 0, 1280,
    600, 5,  0, 256,  606, 5, 0, 0,    650, 5,  0,  256,  660, 7, 0, 256,  670, 7, 0, 256,  700, 6, 0, 256,
    710, 6,  0, 256,  720, 7, 0, 0,    780, 7,  0,  0,    800, 8, 0, 0,    810, 8, 0, 256,  820, 8, 0, 128,
    850, 8,  0, 512,  880, 7, 0, 0,    -1,  -1, -1, -1,
};

void SeraFirstForm_Hover(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_TeleportInAndChooseAttack(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_TeleportAway(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_FireHomingShots(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_DashAttack(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_SlamWithCirclingOrbs(Actor *self, SeraFirstFormData *data);
void SeraFirstForm_FireExplodingShots(Actor *self, SeraFirstFormData *data);

/* 0x800FB080 */
SeraFirstFormStateFunc g_seraFirstFormFightSteps[] = {
    SeraFirstForm_Hover,
    SeraFirstForm_TeleportInAndChooseAttack,
    SeraFirstForm_TeleportAway,
    SeraFirstForm_FireHomingShots,
    SeraFirstForm_DashAttack,
    SeraFirstForm_SlamWithCirclingOrbs,
    SeraFirstForm_FireExplodingShots,
};

/* 0x800FB068 */
signed char g_seraFirstFormPartFadeDelays[12] = {
    18, 16, 18, 19, 20, 18, 19, 20, 22, 24, 24, 0,
};

/* 0x800FB1D4 */
int16_t g_seraRandomUnitSpots[52] = {
    -96, -320, -504, -92, -320, -504, -16, -384, -456, 56,   -432, -472, -24, -288, -456, 48,  -208, -400,
    -32, -168, -472, -32, -208, -432, -96, -336, -568, -80,  -400, -552, -24, -400, -552, -24, -480, -544,
    0,   -352, -528, -16, -448, -560, 32,  -472, -552, -104, -472, -552, -1,  -1,   -1,   0,
};

#include "colors.h"
#include "damaged_ship_smoke_work.h"
#include "effect_functions.h"
#include "entity_state_dispatch.h"
#include "state_tables.h"

void DamagedShipSmoke_Init(Model *self);
void DamagedShipSmoke_UpdateAndDrawTrail(Model *self);

/* 0x8010502C in DAT/ST15T.BIN */
ModelFunc g_damagedShipSmokeStates[] = {
    DamagedShipSmoke_Init,
    DamagedShipSmoke_UpdateAndDrawTrail,
};

/* JP 0x800EEE04; US 0x800EEE18 in DAT/ST5301T.BIN */
int16_t g_unusedCalincaTrainHalfwords[6] = { -32, 32, -192, 0, -32, 32 };

/* 0x80104F8C in DAT/ST15T.BIN */
DamagedShipSmokeFrame g_damagedShipSmokeFrames[8] = {
    { 0x2F, 0x7CD2, 128, 64, 31, 56, 0x404040 },     { 0xE, 0x7C91, 48, 0, 47, 68, 0x404040 },
    { 0x4E, 0x7C91, 96, 0, 47, 72, COLOR_NEUTRAL },  { 0x4E, 0x7C91, 144, 0, 47, 76, COLOR_NEUTRAL },
    { 0x4E, 0x7C91, 0, 48, 47, 80, COLOR_NEUTRAL },  { 0x4E, 0x7C91, 48, 48, 47, 84, COLOR_NEUTRAL },
    { 0x4E, 0x7C91, 96, 48, 47, 88, COLOR_NEUTRAL }, { 0x4E, 0x7C91, 144, 48, 47, 92, COLOR_NEUTRAL },
};

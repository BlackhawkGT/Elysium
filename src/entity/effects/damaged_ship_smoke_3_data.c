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

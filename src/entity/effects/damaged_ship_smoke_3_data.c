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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_damaged_ship_smoke_3_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST16T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST1703T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST1704T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST1706T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST17T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST1802T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST1804T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST18T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST3BT.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST5301T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST5301T.BIN", (void *)&g_unusedCalincaTrainHalfwords, sizeof(g_unusedCalincaTrainHalfwords)},
    {"DAT/ST5302T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST5302T.BIN", (void *)&g_unusedCalincaTrainHalfwords, sizeof(g_unusedCalincaTrainHalfwords)},
    {"DAT/ST53T.BIN", (void *)&g_damagedShipSmokeStates, sizeof(g_damagedShipSmokeStates)},
    {"DAT/ST53T.BIN", (void *)&g_unusedCalincaTrainHalfwords, sizeof(g_unusedCalincaTrainHalfwords)},
    {0},
};

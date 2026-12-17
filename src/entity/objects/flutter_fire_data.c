#include "flutter_fire_model.h"
#include "state_tables.h"

void FlutterFire_Init(Model *self);
void FlutterFire_Burn(Model *self);
void FlutterFire_PutOut(Model *self);

/* 0x800E719C */
const PaddedShortVector g_flutterFireEmberTarget = { 168, 0, 144, 0 };

/* 0x800EF45C */
ModelFunc g_flutterFireStates[] = {
    FlutterFire_Init,
    FlutterFire_Burn,
    FlutterFire_PutOut,
};

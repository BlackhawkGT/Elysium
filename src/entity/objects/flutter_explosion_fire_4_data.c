#include "state_tables.h"

void FlutterExplosionFire_Init(Model *self);
void FlutterExplosionFire_TakeHitsAndSmoke(Model *self);
void FlutterExplosionFire_PutOutAndSmoke(Model *self);

/* 0x800EF688 */
ModelFunc g_flutterExplosionFireStates[] = {
    FlutterExplosionFire_Init,
    FlutterExplosionFire_TakeHitsAndSmoke,
    FlutterExplosionFire_PutOutAndSmoke,
};

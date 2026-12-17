#include "state_tables.h"

void RecoillessBattery_SweepGun(Actor *self);
void RecoillessBattery_TrackPlayer(Actor *self);
void RecoillessBattery_FireShells(Actor *self);

/* 0x800FE840 */
ActorFunc g_recoillessBatterySteps[] = {
    RecoillessBattery_SweepGun,
    RecoillessBattery_TrackPlayer,
    RecoillessBattery_FireShells,
};

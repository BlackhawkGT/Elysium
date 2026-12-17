#include "cannon_fish_snowlbit.h"
#include "state_tables.h"

void MachineGunCannon_Init(Actor *self, MachineGunCannonData *data);
void MachineGunCannon_RunStep(Actor *self, MachineGunCannonData *data);
void MachineGunCannon_ExplodeAndReleaseServbot(Actor *self, MachineGunCannonData *data);
void MachineGunCannon_WaitForPlayer(Actor *self, MachineGunCannonData *data);
void MachineGunCannon_TrackPlayer(Actor *self, MachineGunCannonData *data);
void MachineGunCannon_SwivelWhileIdle(Actor *self, MachineGunCannonData *data);
void MachineGunCannon_FireBursts(Actor *self, MachineGunCannonData *data);
void MachineGunCannon_FlinchFromHit(Actor *self, MachineGunCannonData *data);

/* 0x800F94C4 in DAT/ST2901T.BIN */
void (*g_machineGunCannonStates[])(Actor *self, MachineGunCannonData *data) = {
    MachineGunCannon_Init,
    MachineGunCannon_RunStep,
    MachineGunCannon_ExplodeAndReleaseServbot,
};

/* 0x800F94D0 in DAT/ST2901T.BIN */
void (*g_machineGunCannonSteps[])(Actor *self, MachineGunCannonData *data) = {
    MachineGunCannon_WaitForPlayer, MachineGunCannon_TrackPlayer,   MachineGunCannon_SwivelWhileIdle,
    MachineGunCannon_FireBursts,    MachineGunCannon_FlinchFromHit,
};

#include "state_tables.h"

void NinoGunCrewman_Init(Actor *self);
void NinoGunCrewman_RunStep(Actor *self);
void NinoGunCrewman_Carried(Actor *self);

/* 0x80104AB8 in DAT/ST15T.BIN */
ActorFunc g_ninoGunCrewmanStates[] = {
    NinoGunCrewman_Init,
    NinoGunCrewman_RunStep,
    NinoGunCrewman_Carried,
};

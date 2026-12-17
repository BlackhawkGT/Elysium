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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_nino_gun_crewman_2_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_ninoGunCrewmanStates, sizeof(g_ninoGunCrewmanStates)},
    {"DAT/ST16T.BIN", (void *)&g_ninoGunCrewmanStates, sizeof(g_ninoGunCrewmanStates)},
    {0},
};

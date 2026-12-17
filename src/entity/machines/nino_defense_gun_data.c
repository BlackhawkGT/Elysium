#include "state_tables.h"

void NinoDefenseGun_TrackAndFireAtTarget(Actor *self);
void NinoDefenseGun_PickNewTarget(Actor *self);
void NinoDefenseGun_CenterAimAndWait(Actor *self);
void NinoDefenseGun_ShakeFromHit(Actor *self);

/* 0x80104B08 in DAT/ST15T.BIN */
ActorFunc g_ninoDefenseGunSteps[] = {
    NinoDefenseGun_TrackAndFireAtTarget,
    NinoDefenseGun_PickNewTarget,
    NinoDefenseGun_CenterAimAndWait,
    NinoDefenseGun_ShakeFromHit,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_nino_defense_gun_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_ninoDefenseGunSteps, sizeof(g_ninoDefenseGunSteps)},
    {"DAT/ST16T.BIN", (void *)&g_ninoDefenseGunSteps, sizeof(g_ninoDefenseGunSteps)},
    {0},
};

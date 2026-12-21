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

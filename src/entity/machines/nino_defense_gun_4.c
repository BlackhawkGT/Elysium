#include "entity_views.h"
#include "machine_functions.h"
#include "nino_defense_gun_calls.h"
#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "small_actors.h"

/* 0x800ED0B0 */
void NinoDefenseGun_PickNewTarget(Actor *self)
{
    NinoDefenseGunData *data = NINO_DEFENSE_GUN_DATA(self);
    uint32_t areaSignal;
    data->flags = 0;
    areaSignal = ReadAreaSignal(data->areaSignal, 0);
    if ((areaSignal & 1) == 0) {
        RaiseAreaSignal(data->areaSignal, 1);
        data->foundEntity = NinoDefenseGun_FindNearbyFacingEntity(self, 4320, 1024);
        data->trackTimerData.tracking.trackTimer = 150;
        if (data->foundEntity != 0) {
            self->step = 0;
        } else {
            self->step = 2;
        }
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED13C */
void NinoDefenseGun_CenterAimAndWait(Actor *self)
{
    char timer;
    NinoDefenseGunData *data = NINO_DEFENSE_GUN_DATA(self);
    if (self->phase == 0) {
        data->timer = 90;
        data->flags = 0;
        ENTITY_START_PHASE(self, 1);
    }
    NinoDefenseGun_TurnAimToward(self, 0, 128);
    timer = data->timer - 1;
    data->timer = timer;
    if (timer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

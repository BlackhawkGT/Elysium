#include "actor_animation_status.h"
#include "angles.h"
#include "entity.h"
#include "entity_views.h"
#include "game_functions.h"
#include "machine_functions.h"
#include "nino_defense_gun_states.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "small_actors.h"

/* 0x800ECC58 */
void NinoDefenseGun_TrackAndFireAtTarget(Actor *self)
{
    EntityBody *target;
    EntityPosition *position;
    NinoDefenseGunData *data;
    int d;
    unsigned leadShift;
    unsigned targetPool;
    EntityPosition aimPoint;
    data = NINO_DEFENSE_GUN_DATA(self);
    if (self->phase == 0) {
        data->flags = 0;
        NEXT_RANDOM2();
        data->leadShift =
            g_ninoDefenseGunLeadShifts[(g_randomSeed & 7) + (signed char)self->spawn.settings.spawnSetting4 * 8];
        ENTITY_START_PHASE(self, 1);
    }
    if (data->foundEntity != 0) {
        target = GetEntityByHandle(data->foundEntity);
        targetPool = GetEntityPool(data->foundEntity);
        if ((target->flags & ENTITY_ACTIVE) == 0 || (signed char)self->spawn.settings.spawnSetting != targetPool ||
            target->type != (signed char)self->spawn.settings.spawnSetting2) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        }
        d = GetDistance3D(&self->position.coordinates, &target->position.coordinates);
        if (data->trackTimerData.tracking.trackTimer != 0) {
            data->trackTimerData.tracking.trackTimer--;
        } else if (d > 5760) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        }
        leadShift = data->leadShift;
        aimPoint.x.value = target->position.components.x.value - target->previousPosition.x.value;
        aimPoint.y.value = target->position.components.y.value - target->previousPosition.y.value;
        aimPoint.z.value = target->position.components.z.value - target->previousPosition.z.value;
        aimPoint.x.value = target->position.components.x.value + (aimPoint.x.value << leadShift);
        aimPoint.y.value = target->position.components.y.value;
        aimPoint.z.value = target->position.components.z.value + (aimPoint.z.value << leadShift);
        position = &self->position.coordinates;
        ORIGINAL_STACK_PAIR(0x1F800370, (uint32_t)aimPoint.x.value, (uint32_t)aimPoint.z.value); /* original stack */
        d = GetHeadingTo(&aimPoint, position);
        TurnEntityToward((EntityBody *)self, d, 48);
        d = ShortestAngleDelta12(self->moveHeading, GetPitchTo(position, &target->position.coordinates) + ANGLE_180);
        if ((unsigned)(d + 64) < 128) {
            self->moveHeading += d;
        } else {
            self->moveHeading += d > 0 ? 64 : -64;
        }
        if (self->moveHeading > 0) {
            self->moveHeading = 0;
        }
        if (self->moveHeading < -ANGLE_45) {
            self->moveHeading = -ANGLE_45;
        }
        switch (self->subPhase) {
            case 0:
                self->animation = 0;
                self->subPhase = 1;
            case 1:
                d = GetDistance3D(&self->position.coordinates, &target->position.coordinates);
                if ((uint8_t)data->timer == 0 && d < 2880 && (ReadAreaSignal(data->areaSignal, 0) & 2) == 0) {
                    self->subPhase = 2;
                    RaiseAreaSignal(data->areaSignal, 2);
                }
                break;
            case 2:
                NEXT_RANDOM2();
                data->fireTimer = g_ninoDefenseGunFireTimes[(g_randomSeed & 0xf) +
                                                            (signed char)self->spawn.settings.spawnSetting4 * 16];
                self->animation = 1;
                data->flags = 1;
                self->subPhase = 3;
                RaiseAreaSignal(data->areaSignal, 2);
                break;
            case 3:
                RaiseAreaSignal(data->areaSignal, 2);
                if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                    data->flags = 1;
                }
                if (--data->fireTimer == 0) {
                    NEXT_RANDOM2();
                    data->leadShift = g_ninoDefenseGunLeadShifts[(g_randomSeed & 7) +
                                                                 (signed char)self->spawn.settings.spawnSetting4 * 8];
                    NEXT_RANDOM2();
                    data->timer =
                        g_ninoDefenseGunFiringData
                            .cooldowns[(g_randomSeed & 0xf) + (signed char)self->spawn.settings.spawnSetting4 * 16];
                    self->subPhase = 0;
                }
                break;
        }
        if ((uint8_t)data->timer != 0) {
            data->timer--;
        }
    } else {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
        return;
    }
    NinoDefenseGun_TurnAimToward(self, self->moveHeading >> 1, 32);
}

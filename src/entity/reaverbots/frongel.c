#include "angles.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "face_animation.h"
#include "event_scene.h"
#include "frongel.h"
#include "galgalfummi_step_calls.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "player_struct.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "world_units.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frongel_manda_steps.h"
#include "galgalfummi.h"
#include "game_macros.h"
#include "menu_data.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"

/* 0x800E9814 */
void Yuna_PickMotionTracks(Actor *self, FaceCue *primaryKeys, FaceCue *secondaryKeys)
{
    SceneActorData *motion = (SceneActorData *)&self->data;
    FaceCue *primaryKey;
    FaceCue *key;
    int i;
    FaceCue *nextKeys[2];
    if (g_eventSceneFrame == 0) {
        motion->shadowXData.keys = 0;
    }
    primaryKey = primaryKeys + motion->shadowXData.key.primaryKey;
    nextKeys[0] = primaryKey;
    nextKeys[1] = secondaryKeys + motion->shadowXData.key.secondaryKey;
    for (i = 0; i < 2; i++) {
        key = nextKeys[i];
        if (key->frame != FACE_CUES_END && key->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(motion, key->animation, key->step);
            } else {
                SetEyeAnimation(motion, nextKeys[0]->animation, nextKeys[0]->step);
            }
            motion->shadowXData.keyIndices[i]++;
        }
    }
}

/* 0x800F6668 */
void Frongel_MandaRuins_JumpToLinkedActor(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    EntityPosition *selfPosition;
    uint32_t landed;
    uint32_t jumpHeading;
    int distance;
    EntityPosition target;
    switch ((uint8_t)self->phase) {
        case 0:
            data->behaviorFlags = 0x4e;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->animation = 1;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->phase++;
        case 2:
            selfPosition = &self->position.coordinates;
            PlaySoundAt(SOUND_FRONGEL_JUMP, selfPosition);
            target = g_actors[(signed char)self->spawn.settings.spawnSetting].position.coordinates;
            target.x.parts.units += g_sinTable64[(signed char)self->spawn.settings.spawnSetting2 * 16] >> 5;
            target.z.parts.units += g_cosTable64[(signed char)self->spawn.settings.spawnSetting2 * 16] >> 5;
            jumpHeading = GetHeadingTo(&target, selfPosition);
            data->swingHeight = jumpHeading;
            distance = GetDistanceXZ(&target, selfPosition);
            self->velocity.z = -384;
            self->velocity.y = -((distance / 24) * 0x20 >> 1);
            self->acceleration.y = 32;
            self->phase++;
            self->airborne = 1;
            self->animation = 2;
            return;
        case 3:
            self->rotation.heading += ANGLE_45;
            landed = Frongel_MandaRuins_FallAndBounce(self, (int)data->swingHeight);
            if (landed != 0) {
                self->airborne = 0;
                self->phase++;
                self->velocity.z = 0;
                self->velocity.y = 0;
                self->animation = 3;
                self->rotation.heading = (signed char)self->spawn.settings.spawnSetting2 * ANGLE_90 + ANGLE_180;
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 14;
                self->phase++;
                return;
            }
            break;
        case 5:
            if (((*(volatile uint8_t *)&data->movement.signals.mode & 4) == 0) &&
                ((data->movement.signals.signalBits & 1) == 0)) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* The waiting byte is unsigned here; the other variant uses it as a signed direction. */
/* 0x800F73EC */
uint32_t Frongel_MandaRuins_TakeDamage(Actor *self)
{
    short halfDamage;
    uint32_t damage;
    int died;
    uint32_t lifeLost;
    FrongelData *data = FRONGEL_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->swingHeight = data->timer;
            lifeLost = damage;
            self->tint = ENTITY_TINT_FLASH;
            halfDamage = (short)((int)damage >> 1);
            data->movement.signals.damageWorkByte = 8;
            data->hurtTimer = halfDamage;
            if (halfDamage > 255) {
                data->hurtTimer = 255;
            }
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            data->hurtTimer = 0;
            data->swingHeight = data->timer;
            if ((signed char)self->airborne != 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            } else if ((uint8_t)data->waitingData.waiting == 0) {
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            } else {
                ENTITY_START_STATE(self, 3);
            }
            return 0xffffffff;
        }
        if (((data->movement.signals.mode & 1) != 0) && (self->life < (short)self->maxLife >> 2)) {
            data->swingHeight = data->timer;
            if ((signed char)self->airborne != 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            } else if ((uint8_t)data->waitingData.waiting == 0) {
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
        }
    }
    return 0;
}

/* JP 0x800F430C; US 0x800F420C */
void Galgalfummi_FlinchAndRecover(Actor *self)
{
    GalgalfummiData *work = (GalgalfummiData *)&self->data;
    GalgalfummiMove *data;
    uint32_t newStatus;
    EntityPosition *landing;
    data = work->moveData;
    switch (self->phase) {
        case 0:
            self->velocity.z = 80;
            self->animation = 25;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            work->statusData.status = (work->statusData.status | GALGALFUMMI_BODY_EXPOSED) & ~GALGALFUMMI_FRONT_EXPOSED;
            data->nextSpot = data->spot;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->velocity.z = 0;
                self->animation = 26;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                work->timer = 8;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                work->timer--;
            }
            if (work->timer == 0) {
                self->velocity.z = -208;
                self->animation = 27;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                work->statusData.status &= ~GALGALFUMMI_BODY_EXPOSED;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                landing = &g_galgalfummiJumpSpots[data->nextSpot];
                self->position.coordinates.x.value = landing->x.value;
                self->position.coordinates.y.value = landing->y.value;
                self->position.coordinates.z.value = landing->z.value;
                self->velocity.z = 0;
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                newStatus = work->statusData.status;
                work->timer = 30;
                work->statusData.status = newStatus & ~GALGALFUMMI_HURT;
                if (self->statsRow != 0 && (newStatus & GALGALFUMMI_DEFEATED) != 0) {
                    self->step = 10;
                    self->phase = 0;
                }
            }
            break;
    }
}

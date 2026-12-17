#include "recoilless_battery_states.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "machines_small.h"
#include "player.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "sound_names.h"

/* 0x800F1C88 */
uint32_t RecoillessBattery_CheckFacingPlayer(Actor *self)
{
    int angleDiff;
    uint32_t heading;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    angleDiff = ShortestAngleDelta12(self->rotation.heading + RECOILLESS_BATTERY_DATA(self)->gunTurn, heading);
    if (angleDiff + 16U <= 32) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
        return 1;
    }
    return 0;
}

/* 0x800F2128 */
uint32_t ClampRecoillessBatteryPositionX(RecoillessBatteryData *data)
{
    if (data->gunTurn >= 640) {
        data->gunTurn = 640;
        return 1;
    }
    if (data->gunTurn <= -640) {
        data->gunTurn = -640;
        return 0xffffffff;
    }
    return 0;
}

/* 0x800F1A5C */
void RecoillessBattery_SweepGun(Actor *self)
{
    int result;
    uint32_t heading;
    int distance;
    RecoillessBatteryData *data = RECOILLESS_BATTERY_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            self->turnSpeed = 16;
            self->phase = 1;
        case 1:
            data->timer = 45;
            self->phase = 2;
        case 2:
            if (--data->timer != 0) {
                break;
            }
            self->phase = 3;
        case 3:
            data->gunTurn += self->turnSpeed;
            result = ClampRecoillessBatteryPositionX(data);
            if (result != 0) {
                self->phase = 1;
                self->turnSpeed = -self->turnSpeed;
            }
    }
    heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    result = ShortestAngleDelta12(self->rotation.heading + data->gunTurn, heading);
    if (result + 1024U <= 2048) {
        distance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
        if (distance <= 1600) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            RecoillessBattery_CheckFacingPlayer(self);
        }
    }
}

/* 0x800F1BAC */
void RecoillessBattery_TrackPlayer(Actor *self)
{
    int result;
    uint32_t heading;
    int distance;
    Player *player = &g_player;
    RecoillessBatteryData *data = RECOILLESS_BATTERY_DATA(self);
    heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    result = ShortestAngleDelta12(self->rotation.heading + data->gunTurn, heading);
    if (result > 0) {
        data->gunTurn += 32;
    }
    if (result < 0) {
        data->gunTurn -= 32;
    }
    distance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    if (distance > 2500) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    result = ClampRecoillessBatteryPositionX(data);
    if (result != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    RecoillessBattery_CheckFacingPlayer(self);
}

/* 0x800F1750 */
void UpdateRecoillessBattery(Actor *self)
{
    RecoillessBatteryData *data;
    EntityStats *stats;
    int16_t hitCenter[3];
    self->previousAnimation = self->animation;
    data = RECOILLESS_BATTERY_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_recoillessBatteryStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        g_poseParts[2].heading += data->gunTurn;
        UpdateAnimationRootTransform(self);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        hitCenter[0] = self->position.components.x.parts.units;
        hitCenter[1] = self->position.components.y.parts.units - 180;
        hitCenter[2] = self->position.components.z.parts.units;
        AddHitSphere(hitCenter, &data->hit, (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x400020),
                     stats->contactDamage | HIT_BODY);
        AddShadow((struct EntityBody *)self, 64, 256, 0);
    }
}

extern ActorFunc g_recoillessBatterySteps[3];

/* 0x800F19B4 */
void RecoillessBattery_RunStep(Actor *self)
{
    uint32_t hit = RECOILLESS_BATTERY_DATA(self)->hit.flags;
    int damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if ((hit & HIT_HEAVY) != 0) {
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
        if (AddEntityLife(self, -damage) != 0) {
            ENTITY_START_STATE(self, 2);
            RecoillessBattery_ExplodeAndDropPickups(self);
            return;
        }
    }
    g_recoillessBatterySteps[self->step](self);
}

ActorFunc g_recoillessBatteryStates[] = {
    RecoillessBattery_Init,
    RecoillessBattery_RunStep,
    RecoillessBattery_ExplodeAndDropPickups,
};

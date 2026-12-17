#include "ps1_libgte.h"
#include "sound_names.h"
#include "entity_animation_functions.h"

#include "ps1_libc.h"
#include "entity.h"
#include "event_scene.h"
#include "fingerii.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "fixed_point.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "struct_copies.h"
#include "wrapped_weapon_updates.h"
#include "fingerii_calbania_controller.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_record.h"

/* 0x800EE6F0 */
int Fingerii_CountDownWatchTimer(Actor *self, FingeriiRisingData *data)
{
    int16_t timer;
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 2;
        data->watching = 1;
        data->extra.timer = 128;
    }
    if (((uint16_t)data->extra.timer & 0x7f) == 0) {
        data->statusData.status |= FINGERII_THROW;
    }
    timer = (uint16_t)data->extra.timer - 1;
    data->extra.timer = timer;
    if (timer == 0 ||
        (Fingerii_IsPlayerInZone(self, data, g_fingeriiAttackZones[self->variant]) != 0 &&
         ((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) & 2) == 0) ||
        Fingerii_GetDistanceToPlayer(self) >= 1536) {
        data->watching = 0;
        data->statusData.status |= FINGERII_RELEASE;
        return 1;
    }
    return 0;
}

/* 0x800EBA5C */
void Fingerii_CalbaniaPlains_RiseFromGround(Actor *self)
{
    uint32_t mapCellZone;
    int nextStep;
    FingeriiData *data = FINGERII_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        data->extra.timer = 0;
        PlaySoundAt(SOUND_RISE_FROM_GROUND, &self->position.coordinates);
    }
    self->position.components.y.parts.units -= 32;
    if (((uint16_t)data->extra.timer & 3) == 0) {
        mapCellZone = GetMapCellZone(&self->position.coordinates);
        SpawnSmokePuffVariant5At(self->position.components.x.parts.units, data->groundY,
                                 self->position.components.z.parts.units, mapCellZone);
        if (data->extra.timer == 0) {
            SpawnEffectUnitByKind(self->position.components.x.parts.units, data->groundY,
                                  self->position.components.z.parts.units, mapCellZone);
            SpawnEffectUnitByKind(self->position.components.x.parts.units, data->groundY,
                                  self->position.components.z.parts.units, mapCellZone);
        }
    }
    data->extra.timer++;
    if (self->position.components.y.parts.units <= data->groundY) {
        nextStep = 2;
        if (self->variant == 0)
            nextStep = 1;
        self->step = nextStep;
        ENTITY_RESET_PHASE(self);
        data->statusData.status &= ~(FINGERII_STILL | FINGERII_INVULNERABLE);
        data->extra.timer = 0;
        data->groundY = 0;
    }
}

/* 0x800EBB88 */
void Fingerii_CalbaniaPlains_FacePlayer(Actor *self)
{
    short headingToPlayer;
    int distance;
    int deltaX;
    int angleGap;
    int absoluteAngle;
    int deltaZ;
    uint32_t heading;
    FingeriiData *data = FINGERII_DATA(self);
    Player *player;
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 1;
        data->extra.timer = 0;
    }
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    headingToPlayer = (short)heading;
    data->targetHeading = headingToPlayer;
    angleGap = (uint32_t)self->rotation.heading - (int)headingToPlayer & ANGLE_MASK;
    if (ANGLE_180 < angleGap) {
        angleGap -= ANGLE_360;
    }
    absoluteAngle = abs(angleGap);
    if (absoluteAngle > 32) {
        TurnEntityTowardNoSnap((struct EntityBody *)self, (int)headingToPlayer, 32);
        self->animation = 4;
    } else {
        self->rotation.heading = headingToPlayer;
        self->animation = 1;
    }
    data->extra.timer++;
    player = &g_player;
    deltaX = (int)player->position.components.x.parts.units - (int)self->position.components.x.parts.units;
    deltaZ = (int)player->position.components.z.parts.units - (int)self->position.components.z.parts.units;
    distance = SquareRoot0(deltaX * deltaX + deltaZ * deltaZ);
    if ((self->variant == 0) && (3072 <= distance)) {
        ENTITY_START_STATE(self, 2);
        self->step = 0;
        return;
    }
    /* The low and high halves of the attack claim flags are next to each other. */
    if ((distance < 1024) &&
        (((g_attackClaimFlagsStorage.frames.current | g_attackClaimFlagsStorage.frames.previous) & 2) == 0)) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        data->statusData.status |= FINGERII_GLOW;
        return;
    }
    if (((uint16_t)data->extra.timer & 0xf) == 0) {
        if (Fingerii_RollRandomAction(self) != 0) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800EB6BC */
void UpdateFingerii_CalbaniaPlains(Actor *self)
{
    FingeriiData *data = FINGERII_DATA(self);
    int floorHeight;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->previousAnimation = self->animation;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_fingeriiCalbaniaPlainsStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if ((data->statusData.status & FINGERII_STILL) == 0) {
        if (TestEntityMapCollision(self) < 0) {
            data->mapCollision = MoveEntityWithMapCollision((struct EntityBody *)self);
        } else {
            data->mapCollision = 0;
        }
        floorHeight = GetEntityFloorHeight(self);
        if (self->position.components.y.parts.units < floorHeight - 32) {
            self->velocity.y += 3;
            self->position.components.y.parts.units += self->velocity.y;
            if (self->position.components.y.parts.units > floorHeight - 32) {
                self->position.components.y.parts.units = (short)floorHeight;
                self->velocity.y = 0;
            }
        } else {
            self->position.components.y.parts.units = (short)floorHeight;
            self->velocity.y = 0;
        }
    }
    Fingerii_CalbaniaPlains_TakeDamage(self);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    } else {
        StepPrimaryAnimation(self);
    }
    Fingerii_CalbaniaPlains_UpdatePartEffects(self);
    AddShadow((struct EntityBody *)self, 64, 256, 0);
    switch (self->animation) {
        case 0:
            if ((signed char)self->animationPose == 15 || (signed char)self->animationPose == 31) {
                PlaySoundAt(SOUND_FINGERII_STEP, &self->position.coordinates);
            }
            break;
        case 4:
            if ((signed char)self->animationPose == 3 || (signed char)self->animationPose == 9) {
                PlaySoundAt(SOUND_FINGERII_STEP, &self->position.coordinates);
            }
            break;
    }
}

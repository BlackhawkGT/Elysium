#include "frame_counter.h"
#include "ps1_libc.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "poh.h"
#include "poh_states.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F04B4 */
void Poh_ChasePlayer(Actor *self)
{
    PohData *data = POH_DATA(self);
    uint8_t phase;
    uint32_t distance;
    uint32_t found;
    int result;
    int heading;
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    phase = self->phase;
    switch (phase) {
        case 0:
            Poh_PickHeadingTowardPlayer(self, distance);
            found = FindEntityInNearbyCells((EntityBody *)self, &data->partnerLink, 0);
            if (found != 0) {
                self->phase++;
            }
            break;
        case 1:
            Poh_PickMoveDirection(self, distance);
            self->phase++;
        case 2:
            Poh_ApplyMoveFlags(self, distance);
            break;
    }
    if (((signed char)self->animationFrame - 2U & 7) == 0) {
        PlaySoundAt(SOUND_POH_LARGE_STEP, &self->position.coordinates);
    }
    TurnEntityToward((struct EntityBody *)self, (uint16_t)data->goalHeading, self->turnSpeed);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    result = Poh_FollowFloorWithCellCheck(self);
    if (result == 1) {
        self->step = 3;
        self->phase = 0;
        self->animation = 0;
        data->status |= POH_FALLING;
    } else {
        if (result == 2) {
            if (data->timer == 0) {
                g_workPoint.angles.roll = 0;
                g_workPoint.angles.pitch = 0;
                g_workPoint.angles.heading = self->rotation.heading;
                ReflectAnglesOnCollision(&g_workPoint.angles, data->mapCollision);
                data->goalHeading = g_workPoint.angles.heading;
                result = rand();
                data->timer = ((uint16_t)result & 0xf) + 16;
            }
        } else {
            if ((data->hit.flags & HIT_TOUCH) != 0) {
                self->step = 2;
                self->phase = 0;
                self->animation = 1;
                self->velocity.z = 128;
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                self->rotation.heading = (short)heading;
            }
            if (distance >= 3072) {
                self->spawn.values.spawnValue2++;
                if (self->spawn.values.spawnValue2 > 120) {
                    self->step = 6;
                    self->phase = 0;
                    self->animation = 2;
                    data->status = 2;
                }
            } else {
                self->spawn.values.spawnValue2 = 0;
            }
        }
    }
    if (distance < 64) {
        data->status |= POH_PASSING_PLAYER;
    }
    if (self->headTurnData.counter == 600) {
        self->step = 6;
        self->phase = 0;
        self->animation = 2;
        data->status = 2;
    }
}

/* 0x800ED110 */
void Poh_Variant1_ChasePlayer(Actor *self)
{
    uint8_t phase;
    uint32_t distance;
    int result;
    int heading;
    PohData *data = POH_DATA(self);
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    phase = self->phase;
    switch (phase) {
        case 0:
            Poh_PickHeadingTowardPlayer(self, distance);
            break;
        case 1:
            Poh_PickMoveDirection(self, distance);
            self->phase++;
        case 2:
            Poh_ApplyMoveFlags(self, distance);
            break;
    }
    if (((signed char)self->animationFrame - 2U & 7) == 0) {
        PlaySoundAt(SOUND_POH_LARGE_STEP, &self->position.coordinates);
    }
    TurnEntityToward((struct EntityBody *)self, (uint16_t)data->goalHeading, self->turnSpeed);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    result = Poh_FollowFloor(self);
    if (result == 1) {
        self->step = 3;
        self->phase = 0;
        self->animation = 0;
        data->status |= POH_FALLING;
    } else {
        if (result == 2) {
            if (data->timer == 0) {
                g_workPoint.angles.roll = 0;
                g_workPoint.angles.pitch = 0;
                g_workPoint.angles.heading = self->rotation.heading;
                ReflectAnglesOnCollision(&g_workPoint.angles, data->mapCollision);
                data->goalHeading = g_workPoint.angles.heading;
                result = rand();
                data->timer = ((uint16_t)result & 0xf) + 16;
            }
        } else {
            if ((data->hit.flags & HIT_TOUCH) != 0) {
                self->step = 2;
                self->phase = 0;
                self->animation = 1;
                self->velocity.z = 128;
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                self->rotation.heading = (short)heading;
            }
        }
    }
    if (distance < 64) {
        data->status |= POH_PASSING_PLAYER;
    }
    if (self->headTurnData.counter == 600) {
        self->step = 6;
        self->phase = 0;
        self->animation = 2;
        data->status = 2;
    }
}

/* 0x800F133C */
void Poh_ApplyMoveFlags(Actor *self, int distance)
{
    PohData *data = POH_DATA(self);
    int moveFlags;
    int lostPartner;
    EntityBody *partner;
    int result;
    partner = (EntityBody *)GetEntityFromLink(data->partnerLink);
    moveFlags = data->partnerLink;
    lostPartner = 0;
    if ((moveFlags & RELATIVE_MOVE_FLANK) != 0) {
        result = GetFlankHeading(self, partner, &data->partnerLink, 256);
        data->goalHeading = (short)result;
    }
    if ((moveFlags & RELATIVE_MOVE_SPEED_UP) != 0) {
        result = ApproachMagnitude(&self->velocity.z, -16, 384);
        if (result != 0) {
            self->velocity.z = -384;
        }
    }
    if ((moveFlags & RELATIVE_MOVE_SLOW_DOWN) != 0) {
        result = ApproachMagnitude(&self->velocity.z, -16, 128);
        if (result != 0) {
            self->velocity.z = -128;
        }
    }
    if (((signed char)partner->flags == 0) ||
        ((512 <
              ((int)partner->position.components.x.parts.units - (int)self->position.components.x.parts.units) + 256U &&
          (512 <
           ((int)partner->position.components.z.parts.units - (int)self->position.components.z.parts.units) + 256U)))) {
        lostPartner = 1;
    }
    data->timer--;
    if (data->timer == 0) {
        lostPartner = 1;
    }
    if (lostPartner) {
        data->timer = 0;
        data->status &= ~POH_PASSING_PLAYER;
        self->velocity.z = -256;
        self->phase = 0;
    }
}

/* 0x800ECF88 */
/* The fade level goes straight into each five-bit tint component. */
void Poh_PlayMotion1ThenFinish(Actor *self)
{
    uint16_t fade;
    PohData *data = POH_DATA(self);
    switch (self->phase) {
        case 0:
            SetPrimaryMotionModeBits(self, 1, 1);
            data->timer = 16;
            data->status |= POH_NO_SHADOW;
            self->phase++;
            break;
        case 1:
            if (--data->timer == 0) {
                ENTITY_START_STATE(self, 4);
                self->flags &= ~ENTITY_VISIBLE;
            }
            break;
    }
    fade = data->timer;
    self->tint = fade | fade << 5 | fade << 10;
}

/* 0x800ECC24 */
void Poh_Variant1_HoldPose(Actor *self)
{
    self->subPhase = 6;
    self->previousAnimation = ANIMATION_NONE;
}

/* 0x800F0B34 */
void Poh_WalkOnAfterBump(Actor *self)
{
    PohData *data = POH_DATA(self);
    int footing;
    uint32_t random;
    int distance;
    TurnEntityToward((struct EntityBody *)self, (uint16_t)data->goalHeading, self->turnSpeed);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    footing = Poh_FollowFloorWithCellCheck(self);
    if (footing == 1) {
        self->step = 3;
        self->phase = 0;
        self->animation = 0;
        data->status |= POH_FALLING;
    } else if (footing == 2) {
        int heading = self->rotation.heading;
        if (heading == (uint16_t)data->goalHeading) {
            data->goalHeading = heading + ((rand() & 1) ? -512 : 512);
        }
    } else {
        if ((data->hit.flags & HIT_TOUCH) != 0) {
            self->step = 2;
            self->phase = 0;
            self->animation = 1;
            self->velocity.z = 128;
        }
        if ((uint32_t)distance >= 3072) {
            self->spawn.values.spawnValue2++;
            if (self->spawn.values.spawnValue2 > 120) {
                self->step = 6;
                self->phase = 0;
                self->animation = 2;
                data->status = 2;
            }
        } else {
            self->spawn.values.spawnValue2 = 0;
        }
    }
    if ((uint32_t)distance >= 640 || ++data->timer > 90) {
        random = rand();
        if ((random & 3) != 0) {
            self->animation = 0;
            self->step = 1;
            self->phase = 0;
            data->timer = 0;
            return;
        }
        self->step = 6;
        self->phase = 0;
        self->animation = 2;
        data->status = 2;
    }
}

/* 0x800EFA44 */
void Poh_SwitchToLargeModel(Actor *self)
{
    PohData *data = POH_DATA(self);
    uint8_t variant = 1;
    FreeModelPartGroups(self);
    if (AttachEntityModelVariant(self, &variant) == 0) {
        RemoveActor(self);
        return;
    }
    self->collisionShape = &g_pohCollisionShape;
    self->scale.z = 342;
    self->scale.y = 342;
    self->scale.x = 342;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->animation = 2;
    self->previousAnimation = 2;
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, rand() & 0xf);
    data->hitCount = 0;
    data->hitCapsuleStep = 1;
    data->timer = 0;
    data->hit.flags = 0;
    ENTITY_START_STATE(self, 3);
    AddShadow((struct EntityBody *)self, 96, 256, 0);
}

/* 0x800EC574 */
void Poh_SwitchToVariant3(Actor *self)
{
    PohData *data = POH_DATA(self);
    uint8_t variant = 3;
    FreeModelPartGroups(self);
    if (AttachEntityModelVariant(self, &variant) == 0) {
        RemoveActor(self);
        return;
    }
    self->collisionShape = &g_pohVariant2CollisionShape;
    self->scale.z = 342;
    self->scale.y = 342;
    self->scale.x = 342;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->animation = 2;
    self->previousAnimation = 2;
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, rand() & 0xf);
    data->hitCount = 0;
    data->hitCapsuleStep = 1;
    data->timer = 0;
    data->hit.flags = 0;
    ENTITY_START_STATE(self, 3);
    AddShadow((struct EntityBody *)self, 96, 256, 0);
}

/* 0x800ED3C4 */
void Poh_Variant1_FallWhileLarge(Actor *self)
{
    PohData *data = POH_DATA(self);
    self->velocity.y += 48;
    if (self->velocity.y > 8192) {
        self->velocity.y = 8192;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    Poh_FollowFloor(self);
    if ((signed char)self->airborne == 0) {
        self->step = 1;
        self->phase = 0;
        self->animation = 0;
        self->velocity.z = -256;
        self->velocity.y = 0;
        data->status &= ~POH_FALLING;
    }
}

/* 0x800F0874 */
void Poh_Stagger(Actor *self)
{
    int footing;
    PohData *data = POH_DATA(self);
    uint8_t *animation = &self->animation;
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        *animation = 0;
        self->step = 1;
        self->phase = 0;
    }
    footing = Poh_FollowFloorWithCellCheck(self);
    if (footing == 1) {
        self->step = 3;
        self->phase = 0;
        *animation = 0;
        data->status |= POH_FALLING;
    }
}

/* 0x800ED46C */
void Poh_Variant1_Stagger(Actor *self)
{
    int footing;
    PohData *data = POH_DATA(self);
    uint8_t *animation = &self->animation;
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        *animation = 0;
        self->step = 1;
        self->phase = 0;
    }
    footing = Poh_FollowFloor(self);
    if (footing == 1) {
        self->step = 3;
        self->phase = 0;
        *animation = 0;
        data->status |= POH_FALLING;
    }
}

/* 0x800EC3CC */
void Poh_Variant1_RunSmallFormStep(Actor *self)
{
    short triggered;
    PohData *data = POH_DATA(self);
    if (data->signalBits == 0) {
        triggered = ReadAreaSignal(data->areaSignal, 0) != 0;
        if ((data->status & POH_NO_HIT_CAPSULES) == 0) {
            if (Poh_ApplyDamage(self) != 0 || (data->hit.flags & HIT_TOUCH) != 0) {
                triggered = 1;
            }
        }
        if (triggered != 0) {
            self->animation = 3;
            self->step = 4;
            self->phase = 0;
            data->signalBits = 1U << (signed char)self->spawn.settings.spawnSetting2;
        }
    }
    g_pohVariant1SmallFormSteps[self->step](self);
    if ((data->signalBits == 0) && (self->step != 4)) {
        data->countdown--;
        if (data->countdown == 0) {
            data->countdown = 55;
            PlaySoundAt(SOUND_POH_IDLE, &self->position.coordinates);
        }
    }
    if ((data->status & POH_NO_HIT_CAPSULES) == 0) {
        SetPohHitCapsules(self, (uint32_t)data->hitCapsuleStep);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (uint32_t)self->subPhase);
        self->subPhase = 0;
    }
    if ((data->status & POH_NO_SHADOW) == 0) {
        AddShadow((struct EntityBody *)self, 64, 256, 0);
    }
}

/* 0x800ECC40 */
void Poh_Variant1_WaitWhilePlayerClose(Actor *self)
{
    int footing;
    int distance;
    PohData *data = POH_DATA(self);
    uint8_t *animation = &self->animation;
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if ((uint32_t)distance > 205) {
        self->step = 1;
        self->phase = 0;
        *animation = 0;
    }
    footing = Poh_FollowFloor(self);
    if (footing == 1) {
        self->step = 3;
        self->phase = 0;
        *animation = 0;
        data->status |= POH_FALLING;
    }
}

/* 0x800ECCC4 */
void Poh_Variant1_FallWhileSmall(Actor *self)
{
    PohData *data = POH_DATA(self);
    self->velocity.y += 48;
    if (self->velocity.y > 8192) {
        self->velocity.y = 8192;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    Poh_FollowFloor(self);
    if ((signed char)self->airborne == 0) {
        self->velocity.y = 0;
        if (self->animation == 3) {
            self->step = 4;
            self->phase = 0;
            return;
        }
        self->step = 1;
        self->phase = 0;
        data->status &= ~POH_FALLING;
    }
}

/* 0x800ED324 */
void Poh_Variant1_BumpBack(Actor *self)
{
    int footing;
    PohData *data;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    data = POH_DATA(self);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 7;
        self->phase = 0;
        self->animation = 0;
        self->velocity.z = -256;
        data->goalHeading = self->rotation.heading;
        data->timer = 0;
    }
    footing = Poh_FollowFloor(self);
    if (footing == 1) {
        self->step = 3;
        self->phase = 0;
        *(volatile uint8_t *)&self->animation = 0;
        data->status |= POH_FALLING;
    }
}

/* 0x800EC188 */
void UpdatePoh_Variant1(Actor *self)
{
    PohData *data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data = POH_DATA(self);
    g_pohVariant1States[self->state](self);
    if (data->hitCount < 0) {
        data->hitCount++;
    }
    RaiseAreaSignal((uint32_t)data->areaSignal, (uint16_t)data->signalBits);
}

/* 0x800EF630 */
void UpdatePoh(Actor *self)
{
    PohData *data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data = POH_DATA(self);
    g_pohStates[self->state](self);
    if (data->hitCount < 0) {
        data->hitCount++;
    }
    if (self->variant == 0) {
        RaiseAreaSignal((uint32_t)data->areaSignal, (uint16_t)data->signalBits);
    }
}

/* 0x800EF888 */
void Poh_RunSmallFormStep(Actor *self)
{
    short triggered;
    uint32_t signal;
    int damaged;
    PohData *data = POH_DATA(self);
    if (data->signalBits == 0) {
        triggered = 0;
        if (self->variant == 0) {
            signal = ReadAreaSignal((uint32_t)data->areaSignal, 0);
            if (signal != 0) {
                triggered = 1;
            }
        }
        if ((data->status & POH_NO_HIT_CAPSULES) == 0) {
            damaged = Poh_ApplyDamage(self);
            if ((damaged != 0) || ((data->hit.flags & HIT_TOUCH) != 0)) {
                triggered = 1;
            }
        }
        if (triggered) {
            self->animation = 3;
            self->step = 4;
            self->phase = 0;
            data->signalBits = 1U << (signed char)self->spawn.settings.spawnSetting2;
        }
    }
    g_pohSmallFormSteps[self->step](self);
    if ((data->signalBits == 0) && (self->step != 4)) {
        data->countdown--;
        if (data->countdown == 0) {
            data->countdown = 55;
            PlaySoundAt(SOUND_POH_IDLE, &self->position.coordinates);
        }
    }
    if ((data->status & POH_NO_HIT_CAPSULES) == 0) {
        SetPohHitCapsules(self, (uint32_t)data->hitCapsuleStep);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (uint32_t)self->subPhase);
        self->subPhase = 0;
    }
    if ((data->status & POH_NO_SHADOW) == 0) {
        AddShadow((struct EntityBody *)self, 64, 256, 0);
    }
}

/* 0x800EFF44 */
void Poh_WaitWhilePlayerClose(Actor *self)
{
    int footing;
    int distance;
    PohData *data = POH_DATA(self);
    uint8_t *animation = &self->animation;
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if ((uint32_t)distance > 205) {
        self->step = 1;
        self->phase = 0;
        *animation = 0;
    }
    footing = Poh_FollowFloorWithCellCheck(self);
    if (footing == 1) {
        self->step = 3;
        self->phase = 0;
        *animation = 0;
        data->status |= POH_FALLING;
    }
}

/* 0x800EFFC8 */
void Poh_FallWhileSmall(Actor *self)
{
    PohData *data = POH_DATA(self);
    self->velocity.y += 48;
    if (self->velocity.y > 8192) {
        self->velocity.y = 8192;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    Poh_FollowFloorWithCellCheck(self);
    if ((signed char)self->airborne == 0) {
        self->velocity.y = 0;
        if (self->animation == 3) {
            self->step = 4;
            self->phase = 0;
            return;
        }
        self->step = 1;
        self->phase = 0;
        data->status &= ~POH_FALLING;
    }
}

/* 0x800F0738 */
void Poh_BumpBack(Actor *self)
{
    int footing;
    PohData *data;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    data = POH_DATA(self);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 7;
        self->phase = 0;
        self->animation = 0;
        self->velocity.z = -256;
        data->goalHeading = self->rotation.heading;
        data->timer = 0;
    }
    footing = Poh_FollowFloorWithCellCheck(self);
    if (footing == 1) {
        self->step = 3;
        self->phase = 0;
        *(volatile uint8_t *)&self->animation = 0;
        data->status |= POH_FALLING;
    }
}

/* 0x800F07D8 */
void Poh_FallWhileLarge(Actor *self)
{
    PohData *data = POH_DATA(self);
    self->velocity.y += 48;
    if (self->velocity.y > 8192) {
        self->velocity.y = 8192;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    Poh_FollowFloorWithCellCheck(self);
    if ((signed char)self->airborne == 0) {
        self->step = 1;
        self->phase = 0;
        self->velocity.y = 0;
        data->status &= ~POH_FALLING;
    }
}

/* 0x800F03A0 */
void Poh_WaitUnderground(Actor *self)
{
    int distance;
    self->flags &= ~ENTITY_VISIBLE;
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if ((uint32_t)distance <= 1024) {
        self->step = 0;
        self->flags |= ENTITY_VISIBLE;
    }
}

/* 0x800ECF2C */
void Poh_Variant1_SinkIntoGround(Actor *self)
{
    self->scale.y -= 16;
    if (self->scale.y <= 0) {
        self->scale.y = 0;
        ENTITY_START_STATE(self, 4);
    }
    if ((g_frameCounter & 4) != 0) {
        Poh_SpawnSmokePuffRandomly(self);
    }
}

/* 0x800F0230 */
void Poh_SinkIntoGround(Actor *self)
{
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_SINK_INTO_GROUND, &self->position.coordinates);
            self->phase++;
        case 1:
            self->scale.y -= 16;
            if (self->scale.y <= 0) {
                self->scale.y = 0;
                ENTITY_START_STATE(self, 4);
            }
            if ((g_frameCounter & 4) != 0) {
                Poh_SpawnSmokePuffRandomly(self);
            }
    }
}

/* 0x800EABA4 */
void Poh_SinkIntoGroundWhileLarge(Actor *self)
{
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_SINK_INTO_GROUND, &self->position.coordinates);
            self->phase++;
        case 1:
            self->scale.y -= 16;
            if (self->scale.y <= 0) {
                self->scale.y = 0;
                ENTITY_START_STATE(self, 4);
            }
            if ((g_frameCounter & 4) != 0) {
                Poh_SpawnSmokePuffRandomly(self);
            }
    }
}

/* 0x800F03F8 */
void Poh_GrowToFullSize(Actor *self)
{
    int random;
    short scale;
    PohData *data = POH_DATA(self);
    scale = self->scale.x + 10;
    self->scale.x = scale;
    self->scale.z = scale;
    self->scale.y = scale;
    data->timer++;
    if (data->timer == 17) {
        self->scale.z = 512;
        self->scale.y = 512;
        self->scale.x = 512;
        self->step = 1;
        self->phase = 0;
        random = rand();
        self->animation = 0;
        self->subPhase = (uint8_t)random & 0x1f;
        self->velocity.z = -256;
        data->status = 0;
        data->timer = 0;
        self->spawn.values.spawnValue2 = 0;
    }
    if ((g_frameCounter & 4) != 0) {
        Poh_SpawnSmokePuffRandomly(self);
    }
}

/* 0x800F08F0 */
void Poh_Explode(Actor *self)
{
    Model *deathEffect;
    PohData *data = POH_DATA(self);
    if (self->airborne != 0) {
        self->velocity.y += 48;
        if (self->velocity.y > 8192) {
            self->velocity.y = 8192;
        }
        MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
        Poh_FollowFloorWithCellCheck(self);
    } else {
        data->status &= ~POH_FALLING;
        self->velocity.y = 0;
    }
    if (self->phase == 0) {
        deathEffect = CreateCommonModel();
        if (deathEffect != 0) {
            deathEffect->flags = 1;
            deathEffect->type = 8;
            deathEffect->variant = 0;
            deathEffect->spawnFlags |= 2;
            deathEffect->position.components.x.parts.units = self->position.components.x.parts.units;
            deathEffect->position.components.y.parts.units = self->position.components.y.parts.units - 256;
            deathEffect->position.components.z.parts.units = self->position.components.z.parts.units;
            deathEffect->spawn.values.spawnValue = 0x80;
            deathEffect->spawn.values.spawnValue2 = 0x20;
        }
        data->timer = 0;
        self->phase++;
        return;
    }
    data->timer++;
    if (data->timer == 32) {
        data->timer = 0;
        ENTITY_START_STATE(self, 4);
        DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type][self->statsRow].dropTable);
        return;
    }
    if (data->timer == 15) {
        data->status |= POH_NO_HIT_CAPSULES;
    }
}

/* 0x800EFE44 */
void Poh_WanderInZigzag(Actor *self)
{
    int footing;
    int distance;
    PohData *data = POH_DATA(self);
    MovePohInZigzag(self);
    if ((self->animationFrame == 15) || (self->animationFrame == 37)) {
        PlaySoundAt(SOUND_POH_STEP, &self->position.coordinates);
    }
    footing = Poh_FollowFloorWithCellCheck(self);
    if (footing == 2) {
        self->step = 6;
        self->phase = 0;
        data->status = 2;
    }
    if (footing == 1) {
        self->step = 3;
        self->phase = 0;
        data->status |= POH_FALLING;
        return;
    }
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if ((uint32_t)distance >= 3072) {
        self->spawn.values.spawnValue2++;
        if (self->spawn.values.spawnValue2 > 120) {
            self->step = 5;
            self->phase = 0;
            data->status = 2;
            return;
        }
    } else {
        self->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800ECA7C */
void Poh_RunMoveSequence(Actor *self)
{
    PohData *data = POH_DATA(self);
    switch (self->phase) {
        case 0:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            data->timer++;
            if (data->timer == 455) {
                data->timer = 0;
                self->phase++;
            }
            break;
        case 1:
            self->rotation.heading += 32;
            data->timer++;
            if (data->timer == 64) {
                data->timer = 0;
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            data->timer++;
            if (data->timer == 455) {
                self->position.components.x.value = (int)self->acceleration.x << 16;
                self->position.components.y.value = (int)self->acceleration.y << 16;
                self->position.components.z.value = (int)self->acceleration.z << 16;
                data->timer = 0;
                self->phase++;
            }
            break;
        case 3:
            self->rotation.heading += 32;
            data->timer++;
            if (data->timer == 64) {
                data->timer = 0;
                self->phase = 0;
            }
            break;
    }
    if ((self->animationFrame == 15) || (self->animationFrame == 37)) {
        PlaySoundAt(SOUND_POH_STEP, &self->position.coordinates);
    }
}

/* 0x800F0D1C */
uint32_t Poh_FollowFloorWithCellCheck(Actor *self)
{
    int floorHeight;
    int wallCollision;
    PohData *data = (PohData *)&self->data;
    MapCell *cell;
    uint32_t collision;
    data->mapCollision = 0;
    if ((signed char)self->airborne == 0) {
        floorHeight = GetEntityFloorHeight(self);
        if ((floorHeight - self->position.components.y.parts.units) + 60U <= 120) {
            cell = GetMapCellAt(&self->position.coordinates);
            if (((int16_t)cell->attribute & 0xc000) != 0) {
                self->position.components.y.value = floorHeight << 16;
            } else {
                self->position.coordinates = self->previousPosition;
                return 2;
            }
        } else if (self->position.components.y.parts.units > floorHeight) {
            wallCollision = MoveEntityWithMapCollision((struct EntityBody *)self);
            data->mapCollision = wallCollision;
            if (wallCollision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            return 1;
        }
    } else {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        data->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
            return 2;
        }
        if ((collision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
            return 0;
        }
        if (collision != 0) {
            return 2;
        }
    }
    return 0;
}

/* 0x800ED854 */
int Poh_FollowFloor(Actor *self)
{
    int floorHeight;
    int height;
    int wallCollision;
    int collision;
    PohData *data = (PohData *)&self->data;
    data->mapCollision = 0;
    if ((signed char)self->airborne == 0) {
        floorHeight = GetEntityFloorHeight(self);
        height = self->position.components.y.parts.units;
        if ((uint32_t)(floorHeight - height + 60) <= 120) {
            if ((signed char)self->onEntity == 0 || floorHeight < height) {
                self->position.components.y.value = floorHeight << 16;
            }
        } else if (height > floorHeight) {
            wallCollision = MoveEntityWithMapCollision((struct EntityBody *)self);
            data->mapCollision = wallCollision;
            if (wallCollision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else if ((signed char)self->onEntity == 0) {
            self->airborne = 1;
            return 1;
        }
    } else {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        data->mapCollision = collision;
        if (collision < 0) {
            self->position.coordinates = self->previousPosition;
            return 2;
        }
        if (((collision | self->entityCollision) & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
        }
        return 2;
    }
    return 0;
}

/* 0x800ED4E8 */
void Poh_Variant1_Explode(Actor *self)
{
    Model *deathEffect;
    PohData *data = POH_DATA(self);
    if (self->airborne != 0) {
        self->velocity.y += 48;
        if (self->velocity.y > 8192) {
            self->velocity.y = 8192;
        }
        MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
        Poh_FollowFloor(self);
    } else {
        data->status &= ~POH_FALLING;
        self->velocity.y = 0;
    }
    if (self->phase == 0) {
        deathEffect = CreateCommonModel();
        if (deathEffect != 0) {
            deathEffect->flags = 1;
            deathEffect->type = 8;
            deathEffect->variant = 0;
            deathEffect->spawnFlags |= 2;
            deathEffect->position.components.x.parts.units = self->position.components.x.parts.units;
            deathEffect->position.components.y.parts.units = self->position.components.y.parts.units - 256;
            deathEffect->position.components.z.parts.units = self->position.components.z.parts.units;
            deathEffect->spawn.values.spawnValue = 0x80;
            deathEffect->spawn.values.spawnValue2 = 0x20;
        }
        data->timer = 0;
        self->phase++;
        return;
    }
    data->timer++;
    if (data->timer == 32) {
        data->timer = 0;
        ENTITY_START_STATE(self, 4);
        DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type][self->statsRow].dropTable);
        return;
    }
    if (data->timer == 15) {
        data->status |= POH_NO_HIT_CAPSULES;
    }
}

/* 0x800F0E2C */
void SetPohHitCapsules(Actor *self, int form)
{
    short size;
    short radius;
    uint16_t damage;
    uint32_t hitKind;
    uint32_t immuneClasses;
    short capsuleTop[3];
    PohData *data = (PohData *)&self->data;
    short capsuleBottom[3];
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    capsuleTop[0] = capsuleBottom[0] = self->position.components.x.parts.units;
    capsuleTop[2] = capsuleBottom[2] = self->position.components.z.parts.units;
    switch (form) {
        case 0:
            capsuleTop[1] = self->position.components.y.parts.units - 192;
            capsuleBottom[1] = self->position.components.y.parts.units - 48;
            size = 60;
            damage = g_entityStats[self->type][self->statsRow].contactDamage;
            hitKind = HIT_BODY;
            immuneClasses = 0x80000000;
            break;
        case 1:
            capsuleTop[1] = self->position.components.y.parts.units - 228;
            capsuleBottom[1] = self->position.components.y.parts.units - 64;
            size = 96;
            damage = g_entityStats[self->type][self->statsRow].attackDamage;
            hitKind = HIT_KNOCKDOWN | HIT_BODY;
            immuneClasses = 0x80000000;
            break;
        case 2:
            size = 96;
            damage = 0;
            capsuleTop[1] = self->position.components.y.parts.units - 228;
            hitKind = HIT_TOUCH;
            capsuleBottom[1] = self->position.components.y.parts.units - 64;
            immuneClasses = 0xff000000;
            break;
        default:
            return;
    }
    radius = size >> 2;
    AddHitCapsule(capsuleTop, radius, capsuleBottom, radius, &data->hit,
                  (uint32_t)self->index << 24 | (HIT_COMPARE_STRENGTH | 0x401000),
                  (int)(short)damage | (immuneClasses | hitKind));
}

/* JP 0x800F02D0; US 0x800F01A8 */
void Poh_FadeOut(Actor *self)
{
    uint8_t oldFlags;
    uint16_t fade;
    PohData *data = POH_DATA(self);
    MovePohInZigzag(self);
    switch (self->phase) {
        case 0:
            SetPrimaryMotionModeBits(self, 1, 1);
            oldFlags = data->status | POH_NO_SHADOW;
            data->timer = 16;
            data->status = oldFlags;
            self->phase++;
            break;
        case 1:
            if (--data->timer == 0) {
                oldFlags = self->flags;
                ENTITY_START_STATE(self, 4);
                oldFlags &= ~ENTITY_VISIBLE;
                self->flags = oldFlags;
            }
            break;
    }
    fade = data->timer;
    self->tint = fade | (fade << 5) | (fade << 10);
}

/* 0x800ED6E8 */
void Poh_Variant1_WalkOnAfterBump(Actor *self)
{
    PohData *data = POH_DATA(self);
    int footing;
    uint32_t random;
    int distance;
    TurnEntityToward((struct EntityBody *)self, (uint16_t)data->goalHeading, self->turnSpeed);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    footing = Poh_FollowFloor(self);
    if (footing == 1) {
        self->step = 3;
        self->phase = 0;
        self->animation = 0;
        data->status |= POH_FALLING;
    } else if (footing == 2) {
        int heading = self->rotation.heading;
        if (heading == (uint16_t)data->goalHeading) {
            int nextHeading;
            random = rand();
            if ((random & 1) != 0) {
                nextHeading = heading - 512;
            } else {
                nextHeading = heading + 512;
            }
            data->goalHeading = nextHeading;
        }
    } else if ((data->hit.flags & HIT_TOUCH) != 0) {
        self->step = 2;
        self->phase = 0;
        self->animation = 1;
        self->velocity.z = 128;
    }
    if ((uint32_t)distance >= 640 || ++data->timer > 90) {
        self->animation = 0;
        self->step = 1;
        self->phase = 0;
        data->timer = 0;
    }
}

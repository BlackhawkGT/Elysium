#include "ps1_libgte.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "life_and_energy.h"
#include "position_math_functions.h"

#include "ps1_libc.h"
#include "angles.h"
#include "jakko_manda_ruins_states.h"
#include "libgte.h"
#include "long_vector_views.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "controller.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "jakko.h"
#include "jakko_carried.h"
#include "jakko_stage00.h"
#include "jakko_states.h"
#include "main_flow_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "spawn_track.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"
#include "jakko_hover_tables.h"
#include "pose.h"
#include "entity_dispatch.h"
#include "player.h"
#include "save_state_views.h"
void SetJakkoHitSphere();


/* 0x800E83F8 */
void Jakko_MandaRuins_RiseToHeight(Actor *self)
{
    int brakingDistance;
    int heightLeft;
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    heightLeft = (int)data->homeY - (int)self->position.components.y.parts.units;
    switch (self->phase) {
        case 0:
            self->animation = 0;
            self->velocity.y = 512;
            ENTITY_START_PHASE(self, 1);
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
            brakingDistance = ComputeFixedPointProjectionTerm((int)self->velocity.y, -32);
            if (brakingDistance >= heightLeft * 0x10000) {
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
            self->velocity.y -= 32;
            if ((heightLeft <= 0) || (self->velocity.y <= 0)) {
                self->animation = 1;
                self->position.components.y.parts.units = data->homeY;
                ENTITY_START_PHASE(self, 3);
                return;
            }
            break;
        case 3:
            if ((self->animationEvents & 1) != 0) {
                ENTITY_START_STATE(self, 2);
            }
    }
}

/* 0x800E7C7C */
void Jakko_Appear(Actor *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    g_jakkoAppearVariants[self->variant](self);
}

/* 0x800E8000 */
void Jakko_StartRiseFromGround(Actor *self)
{
    EntityPosition *position;
    int floorHeight;
    uint32_t mapCellZone;
    position = &self->position.coordinates;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    self->animation = 0;
    self->velocity.x = 0;
    self->velocity.y = -512;
    self->velocity.z = 0;
    self->acceleration.y = 128;
    JAKKO_DATA(self)->extra.timer = 9;
    mapCellZone = GetMapCellZone(position);
    floorHeight = GetEntityFloorHeight(self);
    SpawnSmokePuffVariant5At(self->position.components.x.parts.units, floorHeight - 10,
                             self->position.components.z.parts.units, mapCellZone);
    SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight, self->position.components.z.parts.units,
                          mapCellZone);
    SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight, self->position.components.z.parts.units,
                          mapCellZone);
    PlaySoundAt(SOUND_JAKKO_APPEAR, position);
    PlaySoundAt(SOUND_RISE_FROM_GROUND, position);
    Jakko_RiseFromGround(self);
}

/* 0x800E96FC */
void Jakko_TurnPitchToward(Actor *self, const EntityPosition *target, int step)
{
    unsigned angle = GetPitchTo(&self->position.coordinates, target);
    ApproachAngleByStep((int16_t *)&self->rotation, angle + ANGLE_180, step);
}

/* 0x800E9648 */
void Stage00Miniature_PickAnimationWithPad(Actor *self)
{
    self->spawn.values.spawnValue++;
    if ((self->spawn.values.spawnValue == 0x96) || (self->spawn.values.spawnValue == 0x9c)) {
        SetEyesFrame(self, 1);
    }
    if ((self->spawn.values.spawnValue == 0x97) || (self->spawn.values.spawnValue == 0x9b)) {
        SetEyesFrame(self, 2);
    }
    if (self->spawn.values.spawnValue == 0x98) {
        SetEyesFrame(self, 3);
    }
    if (self->spawn.values.spawnValue == 0x9d) {
        SetEyesFrame(self, 0);
        self->spawn.values.spawnValue = 0;
    }
    if ((*(uint16_t *)&g_controller1PressedLow8 & PAD_RIGHT) != 0) {
        if (self->animation < 17) {
            self->animation++;
        } else {
            self->animation = 0;
        }
    } else if ((*(uint16_t *)&g_controller1PressedLow8 & PAD_LEFT) != 0) {
        if (self->animation > 0) {
            self->animation -= 1;
        } else {
            self->animation = 17;
        }
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        return;
    }
    StepPrimaryAnimation(self);
}

/* 0x800E7D88 */
void Jakko_StartSwoopIn(Actor *self)
{
    uint8_t oldEngineFlags;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    g_randomSeed = NEXT_RANDOM_SEED2(g_randomSeed);
    SetPrimaryAnimationFrameAndUpdate(self, 2, g_randomSeed & 3);
    oldEngineFlags = self->engineFlags;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -1024;
    self->engineFlags = oldEngineFlags | ENGINE_ALWAYS_IN_VIEW;
    JAKKO_DATA(self)->moveFlags = 0;
    Jakko_SwoopIn(self);
}

/* 0x800E95BC */
void Stage00Miniature_CycleFaceTexture(Actor *self)
{
    SetPackedMotionTrackFields(self->faceTextures, (int)(signed char)self->spawn.settings.spawnSetting, 0, 0);
    self->spawn.settings.spawnSetting++;
    if ((signed char)self->spawn.settings.spawnSetting >= 0x40) {
        self->spawn.settings.spawnSetting = 0;
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        return;
    }
    StepPrimaryAnimation(self);
}

/* 0x800E94C8 */
void Stage00Miniature_ReactToHits(Actor *self)
{
    JakkoData *data;
    ShortVector position;
    data = (JakkoData *)&self->data;
    self->previousPosition = self->position.coordinates;
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->animation = 0;
    }
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        self->animation = 1;
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    } else {
        StepPrimaryAnimation(self);
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddHitSphere(&position.x, &data->hit, (uint32_t)self->index << 24 | 0x400030, HIT_ARMOR | 1);
}

/* 0x800E9324 */
void Stage00Miniature_PlayRandomAnimations(Actor *self)
{
    if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
        self->animation = NEXT_RANDOM2() % 6 + 1;
    }
    if (self->animation == 4 && (signed char)self->animationPose == 7) {
        switch (NEXT_RANDOM2() % 3) {
            case 0:
                self->parts[3].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[11].display |= PART_HIDDEN;
                *(signed char *)&self->parts[12].display |= PART_HIDDEN;
                break;
            case 1:
                *(signed char *)&self->parts[3].display |= PART_HIDDEN;
                self->parts[11].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[12].display |= PART_HIDDEN;
                break;
            case 2:
                *(signed char *)&self->parts[3].display |= PART_HIDDEN;
                *(signed char *)&self->parts[11].display |= PART_HIDDEN;
                self->parts[12].display &= ~PART_HIDDEN;
                break;
        }
    }
    if ((uint8_t)self->animation != (uint8_t)self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint8_t)self->animation, 0);
    } else {
        StepPrimaryAnimation(self);
    }
}

/* 0x800E8E8C */
void Stage00Miniature_Init(Actor *self)
{
    signed char part11Display;
    signed char part3Display;
    int attached;
    switch (self->variant) {
        case 0:
            self->type = 9;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 1024;
            self->scale.y = 1024;
            self->scale.x = 1024;
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
            self->state++;
            break;
        case 1:
            self->type = 0xb;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 1024;
            self->scale.y = 1024;
            self->scale.x = 1024;
            SetPrimaryAnimationFrameAndUpdate(self, 0xe, 0);
            SetEyesFrame(self, 3);
            self->state += 2;
            break;
        case 2:
            self->type = 0x60;
            self->flags |= ENTITY_DRAWN_OFF_SCREEN;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            part3Display = self->parts[3].display;
            part11Display = self->parts[11].display;
            self->scale.z = 2048;
            self->scale.y = 2048;
            self->scale.x = 2048;
            self->mediumDetailDistance = 4095;
            self->lowDetailDistance = 4095;
            self->parts[3].display = part3Display & ~PART_HIDDEN;
            self->parts[11].display = part11Display | PART_HIDDEN;
            self->parts[12].display = (signed char)self->parts[12].display | PART_HIDDEN;
            SetPrimaryAnimationFrameAndUpdate(self, 1, 0);
            self->state += 3;
            break;
        case 3:
            self->type = 0x4f;
            self->flags |= ENTITY_DRAWN_OFF_SCREEN;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 512;
            self->scale.y = 512;
            self->scale.x = 512;
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
            self->state += 4;
            break;
        case 4:
            self->type = 0x52;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 512;
            self->scale.y = 512;
            self->scale.x = 512;
            SetPrimaryMotionModeBits(self, 1, 0);
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
            self->state += 5;
            break;
        case 5:
            self->type = 0x5d;
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                return;
            }
            self->type = 2;
            self->scale.z = 1024;
            self->scale.y = 1024;
            self->scale.x = 1024;
            self->animation = 15;
            SetPrimaryAnimationFrameAndUpdate(self, 0xf, 0);
            self->state += 6;
            break;
    }
    self->step = 0;
    self->spawn.settings.spawnSetting = 0;
    self->spawn.settings.spawnSetting2 = 0;
    self->spawn.settings.spawnSetting3 = 0;
    self->spawn.settings.spawnSetting4 = 0;
}

/* 0x800E7AF8 */
void Jakko_Init(Actor *self)
{
    JakkoData *data;
    EntityStats *stats;
    short *distance;
    int statsRow;
    int variant;
    int life;
    short heading;
    data = (JakkoData *)&self->data;
    if (AttachEntityModelVariant(self, g_jakkoModels + self->statsRow) == 0) {
        RemoveActor(self);
    } else {
        distance = &data->circleDistance;
        statsRow = self->statsRow;
        variant = self->variant;
        self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->scale.x = self->scale.y = self->scale.z = 768;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        stats = g_entityStats[self->type];
        life = stats[statsRow * 3 + variant].life;
        self->life = life;
        self->maxLife = life;
        self->collisionShape = &g_jakkoCollisionShape;
        self->extraCollisionShapes = g_jakkoExtraCollisionShapes;
        self->extraCollisionShapeCount = 2;
        self->airborne = 1;
        self->onEntity = 0;
        ZeroWordRange(data, distance);
        MarkEntityCell(self->index, 0);
        switch (self->variant) {
            case 0:
                heading = GetAnglesAndDistanceToPlayer(self, distance, &data->circleHeight);
                data->circleHeading = heading;
                TransformPlayerRelativePoint(self, heading, data->circleDistance, data->circleHeight);
                break;
            case 1:
                self->position.components.y.parts.units = GetEntityFloorHeight(self) + 200;
                data->dropSpeed = 0;
                break;
        }
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800E854C */
void Jakko_FlankTarget(Actor *self)
{
    JakkoData *data = JAKKO_DATA(self);
    uint32_t moveFlags;
    EntityBody *target;
    int angle;
    target = (EntityBody *)GetEntityFromLink(data->circleDirection);
    angle = 0;
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            ChooseRelativeMoveDirection(self, &data->circleDirection);
            data->moveFlags = 0;
            self->acceleration.z = -64;
        case 1:
            moveFlags = data->circleDirection;
            if ((moveFlags & RELATIVE_MOVE_FLANK) != 0) {
                angle = GetFlankHeading(self, target, &data->circleDirection, 400);
            }
            if ((moveFlags & RELATIVE_MOVE_SPEED_UP) != 0) {
                AccelerateToSpeedXZ((EntityBody *)self, 640);
            }
            if ((moveFlags & RELATIVE_MOVE_SLOW_DOWN) != 0) {
                DecelerateToSpeedXZ(self, 384);
            }
            if ((signed char)target->flags == 0) {
                ENTITY_START_PHASE(self, 2);
            } else {
                int targetX = target->position.components.x.parts.units >> 8;
                int targetZ = target->position.components.z.parts.units >> 8;
                if ((self->position.components.x.parts.units >> 8) != targetX ||
                    (self->position.components.z.parts.units >> 8) != targetZ) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            if (ApproachHorizontalSpeed((struct EntityBody *)self, 512) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    TurnEntityToward((struct EntityBody *)self, angle, 64);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
}

/* 0x800E80E0 */
void Jakko_RiseFromGround(Actor *self)
{
    JakkoData *data = JAKKO_DATA(self);
    switch (self->phase) {
        case 0:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->phase = 1;
                return;
            }
            break;
        case 1:
            self->velocity.y += self->acceleration.y;
            if (0 <= self->velocity.y) {
                self->phase = 2;
                return;
            }
            break;
        case 2:
            self->phase = 3;
            self->animation = 1;
        case 3:
            if ((signed char)self->animationEvents != 0) {
                ENTITY_START_STATE(self, 2);
            }
    }
}

/* 0x800E9368 */
uint32_t Jakko_ClampAboveFloor(Actor *self, int height)
{
    int floorHeight;
    floorHeight = GetEntityFloorHeight(self);
    if (floorHeight - height < (int)self->position.components.y.parts.units) {
        self->position.components.y.parts.units = (short)floorHeight - (short)height;
        return 1;
    }
    return 0;
}

/* 0x800E7EFC */
void Jakko_PauseThenAttack(Actor *self)
{
    JakkoData *data = JAKKO_DATA(self);
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->extra.timer = 30;
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800E97BC */
int ComputeSquaredRatio(int divisor, int amount)
{
    if (divisor == 0) {
        return 0;
    }
    return (amount * amount) / (divisor << 5);
}

/* 0x800E9598 */
uint32_t Jakko_MoveWithCollision(Actor *self)
{
    int collision;
    uint32_t mapHits;
    int bounced;
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    data->contact = 0;
    collision = TestEntityMapCollision(self);
    if ((collision & COLLISION_OFF_MAP) != 0) {
        data->contact |= 8;
    }
    if (collision < 0) {
        mapHits = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)mapHits < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((mapHits & COLLISION_WALL) != 0) {
            data->contact |= JAKKO_MANDA_RUINS_HIT_WALL;
        }
        if ((mapHits & 0x3000) != 0) {
            data->contact |= 0x10;
        }
        if ((data->mode & 4) != 0) {
            bounced = ReflectAnglesOnCollision(&self->rotation, mapHits);
            if (bounced != 0) {
                data->contact |= 2;
            }
        }
    }
    return 0;
}

/* 0x800E92E0 */
void Stage00Miniature_PlayAnimation(Actor *self)
{
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        return;
    }
    StepPrimaryAnimation(self);
}

/* 0x800E8DD4 */
void UpdateStage00Miniature(Actor *self)
{
    uint16_t entityFloorHeight;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (self->variant != 3) {
        entityFloorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = entityFloorHeight;
    }
    g_jakkoStage00States[self->state](self);
    AddShadow((struct EntityBody *)self, 96, 352, 0);
}

/* 0x800E819C */
void Jakko_Attack(Actor *self)
{
    int result;
    self->tint = ENTITY_TINT_NORMAL;
    result = Jakko_ApplyDamage(self);
    if (result != 0) {
        ENTITY_START_STATE(self, 4);
        Jakko_RunDefeatSequence(self);
        return;
    }
    g_jakkoAttackVariants[(uint8_t)self->variant](self);
    result = TryPlayerLiftEntity(self, 1);
    if (result != 0) {
        ENTITY_START_STATE(self, 3);
        self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
        return;
    }
    SetJakkoHitSphere(self, HIT_BODY, 0);
}

/* 0x800E79FC */
void UpdateJakko(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_jakkoStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->previousAnimation != self->animation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        } else {
            StepPrimaryAnimation(self);
        }
        if (*(uint16_t *)&self->state != 3) {
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
    }
}

/* 0x800E86D8 */
void Jakko_SpinInPlace(Actor *self)
{
    JakkoData *data = JAKKO_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            self->animation = 3;
            data->extra.timer = 16;
            data->moveFlags = 0;
        case 1:
            self->rotation.heading += 128;
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            ENTITY_START_PHASE(self, 3);
            self->animation = 1;
        case 3:
            if ((signed char)self->animationEvents != 0) {
                data->circleDirection = (data->circleDirection & 0xffbf) ^ 1;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800E8B28 */
void Jakko_Carried(Actor *self)
{
    int release;
    LongVectorHalves orientation;
    JakkoData *data = JAKKO_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 2;
        UntrackSpawn(self);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        self->moveHeading = g_playerRotY;
        JAKKO_DATA(self)->hit.flags = 0;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        if (release == 1) {
            BuildOrientationFromVector(&orientation.vector, 0, 0xffffff00, 0xfffffb00);
            self->velocity.x = 0;
            self->velocity.y = orientation.halves.y.low;
            self->velocity.z = orientation.halves.z.low;
            data->moveFlags = 1;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -128;
            data->moveFlags = 0;
        }
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        Jakko_FlyAfterThrow(self);
    }
}

/* 0x800E95D8 */
uint32_t Jakko_MoveAndBounceOffWalls(Actor *self)
{
    int collision;
    uint32_t mapHits;
    int bounced;
    JakkoData *data = JAKKO_DATA(self);
    data->wallHits = 0;
    collision = TestEntityMapCollision(self);
    if ((collision & COLLISION_OFF_MAP) != 0) {
        data->wallHits |= 8;
    }
    if (collision < 0) {
        mapHits = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)mapHits < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((mapHits & COLLISION_WALL) != 0) {
            data->wallHits |= 1;
        }
        if ((mapHits & 0x3000) != 0) {
            data->wallHits |= 0x10;
        }
        if ((data->moveFlags & 4) != 0) {
            bounced = ReflectAnglesOnCollision(&self->rotation, mapHits);
            if (bounced != 0) {
                data->wallHits |= 2;
            }
        }
    }
    return 0;
}

/* 0x800E8530 */
void Jakko_MandaRuins_Attack(Actor *self)
{
    int damageResult;
    uint32_t lifted;
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    if ((data->mode & 0x10) == 0) {
        damageResult = Jakko_TakeDamage(self);
        switch (damageResult) {
            case 2:
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                break;
            case 3:
                ENTITY_START_STATE(self, 4);
                Jakko_Die(self);
                return;
        }
        data->damageResult = (char)damageResult;
    } else {
        data->damageResult = 0;
    }
    g_jakkoMandaRuinsAttackSteps[(uint8_t)self->step](self);
    Jakko_MoveWithCollision(self);
    lifted = TryPlayerLiftEntity(self, 1);
    if (lifted != 0) {
        *(volatile uint32_t *)&self->state = 3;
        data->mode |= 8;
    }
}

/* 0x800E915C */
void Jakko_MandaRuins_Carried(Actor *self)
{
    int release;
    LongVectorHalves orientation;
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    if (self->phase == 0) {
        data->mode = 8;
        self->phase = 1;
        self->animation = 2;
        self->rotation.pitch = 0;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        if (release == 1) {
            BuildOrientationFromVector(&orientation.vector, 0, 0xffffff00, 0xfffffb00);
            self->velocity.x = 0;
            self->velocity.y = orientation.halves.y.low;
            self->velocity.z = orientation.halves.z.low;
            data->mode = 5;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -128;
            data->mode = 4;
        }
        self->rotation.heading = g_playerRotY;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        Jakko_FallAfterThrow(self);
    }
}

/* 0x800E8ACC */
void Jakko_MandaRuins_DiveAtPlayer(Actor *self)
{
    int result;
    uint16_t *facing;
    EntityPosition target;
    EntityRotation rotation;
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    Player *player = &PLAYER_DATA(&g_player)->player;
    switch (self->phase) {
        case 0:
            data->mode = 2;
            self->animation = 1;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = 0;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->targetX = player->position.components.x.parts.units;
                data->targetY = player->position.components.y.parts.units - 160;
                data->targetZ = player->position.components.z.parts.units;
                result = IsOffScreenAndFar(&self->position.coordinates, 0);
                if (result != 0) {
                    data->targetY = player->position.components.y.parts.units;
                }
                self->animation = 2;
                self->rotation.pitch = ANGLE_90;
                PlaySoundAt(SOUND_JAKKO_DROP, &self->position.coordinates);
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (self->velocity.z >= -1024) {
                self->velocity.z -= 32;
            } else {
                self->velocity.z = -1024;
            }
            target.x.parts.units = data->targetX;
            target.y.parts.units = data->targetY;
            target.z.parts.units = data->targetZ;
            TurnToFacePoint(self, &target, 64);
            Jakko_TurnPitchToward(self, &target, 64);
            if ((-(int)self->velocity.z > ((self->position.components.y.parts.units - data->targetY) < 0
                                               ? data->targetY - self->position.components.y.parts.units
                                               : self->position.components.y.parts.units - data->targetY) *
                                              16) ||
                ((data->contact & 0x11) != 0)) {
                data->targetY = data->homeY;
                ENTITY_START_PHASE(self, 3);
            }
            facing = (uint16_t *)&self->rotation;
            data->savedPitch = facing[0];
            data->savedHeading = facing[1];
            break;
        case 3:
            if (self->velocity.z < -512) {
                self->velocity.z += 32;
            } else {
                self->velocity.z = -512;
            }
            target.x.value = self->position.components.x.value;
            target.y.parts.units = self->position.components.y.parts.units - 100;
            target.z.value = self->position.components.z.value;
            Jakko_TurnPitchToward(self, &target, 128);
            if ((-(int)self->velocity.z > ((self->position.components.y.parts.units - data->targetY) < 0
                                               ? data->targetY - self->position.components.y.parts.units
                                               : self->position.components.y.parts.units - data->targetY) *
                                              16) ||
                ((data->contact & 0x11) != 0)) {
                data->shotTimer = 60;
                ENTITY_START_PHASE(self, 4);
            }
            facing = (uint16_t *)&self->rotation;
            data->savedPitch = facing[0];
            data->savedHeading = facing[1];
            break;
        case 4:
            if (self->velocity.z < 0) {
                self->velocity.z += 48;
            } else {
                self->velocity.z = 0;
            }
            ApproachAngleByStep((short *)&self->rotation, 0, 64);
            if ((self->velocity.z == 0) && (self->rotation.pitch == 0)) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
    rotation.pitch = data->savedPitch;
    rotation.heading = data->savedHeading;
    rotation.roll = 0;
    MovePositionByRotation(&self->position.coordinates, &rotation, 0, 0, (int)self->velocity.z);
}

/* 0x800E932C */
void Jakko_Die(Actor *self)
{
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    Model *debris;
    int matrix[8];
    LongVector in;
    LongVectorHalves out;
    switch (self->step) {
        case 0:
            data->mode = 0x10;
            self->animation = 4;
            self->rotation.pitch = data->savedPitch;
            self->rotation.heading = data->savedHeading;
            matrix[0] = 4096;
            matrix[1] = 0;
            matrix[2] = 4096;
            matrix[3] = 0;
            matrix[4] = 4096;
            matrix[5] = 0;
            matrix[6] = 0;
            matrix[7] = 0;
            RotMatrixX(self->rotation.pitch, (MATRIX *)matrix);
            in.x = 0;
            in.y = 0;
            in.z = self->velocity.z;
            ApplyMatrixLV((MATRIX *)matrix, &in, &out.vector);
            self->rotation.pitch = 0;
            self->velocity.y = -256;
            self->velocity.z = out.halves.z.low;
            self->step = 1;
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            CountEnemyDefeat();
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += 32;
            if ((data->contact & 0x11) != 0) {
                debris = CreateCommonModel();
                if (debris != 0) {
                    debris->flags = 1;
                    debris->type = 8;
                    debris->variant = 0;
                    debris->spawnFlags |= 2;
                    debris->position.components.x.parts.units = self->position.components.x.parts.units;
                    debris->position.components.y.parts.units = self->position.components.y.parts.units - 96;
                    debris->position.components.z.parts.units = self->position.components.z.parts.units;
                    debris->spawn.values.spawnValue = 0x40;
                    debris->spawn.values.spawnValue2 = 4;
                }
                DropPickups(&self->position.coordinates, g_entityStats[self->type][self->statsRow * 3 + 2].dropTable);
                RemoveActor(self);
                return;
            }
            break;
    }
    if ((data->hoverTimeData.hoverTime & 1) == 0) {
        debris = CreateStageModel();
        if (debris != 0) {
            debris->flags = 1;
            debris->type = 3;
            debris->variant = 8;
            debris->spawnFlags |= 2;
            debris->position.components.x.parts.units = self->position.components.x.parts.units;
            debris->position.components.y.parts.units = self->position.components.y.parts.units;
            debris->position.components.z.parts.units = self->position.components.z.parts.units;
            debris->spawn.settings.spawnSetting = 0;
            debris->spawn.settings.spawnSetting2 = 0;
            debris->spawn.values.spawnValue2 = 4;
        }
    }
    data->hoverTimeData.hoverTime++;
    Jakko_MoveWithCollision(self);
}

/* 0x800E8C20 */
void Jakko_FlyAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int mapResult;
    uint32_t mapHits;
    JakkoData *data = (JakkoData *)&self->data;
    PartPosition *modelPartPosition;
    if ((data->hit.flags & HIT_BODY) != 0) {
        ENTITY_START_STATE(self, 4);
        self->velocity.z = 0;
        self->velocity.x = 0;
        self->life = 65535;
        Jakko_RunDefeatSequence(self);
        return;
    }
    if (self->phase == 0) {
        self->phase = 1;
        self->rotation.heading = self->moveHeading;
        self->animation = 4;
        self->engineFlags = self->engineFlags & ~ENGINE_ALWAYS_IN_VIEW;
    }
    self->velocity.y += 64;
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    mapResult = TestEntityMapCollision((EntityBody *)self);
    if (mapResult < 0) {
        mapHits = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)mapHits < 0) {
            self->position.coordinates = self->previousPosition;
        } else {
            mapResult = ReflectAnglesOnCollision(&self->rotation, mapHits);
            if (mapResult != 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
        }
    }
    if ((data->moveFlags & 1) != 0) {
        modelPartPosition = GetModelPartPosition(self, 0);
        AddHitSphere(&modelPartPosition->x, &data->hit,
                     (uint32_t)(uint8_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200010),
                     HIT_FROM_PLAYER | 0xff);
        data->hit.flags = 0;
        data->hit.x = modelPartPosition->x;
        data->hit.z = modelPartPosition->z;
    }
}

/* 0x800FD324 */
CollisionShape g_jakkoCollisionShape = { -96, 96, -64, 64, -96, 96 };

/* 0x800E861C */
void Jakko_MandaRuins_HoverInCircles(Actor *self)
{
    short verticalSpeed;
    int swayAmount;
    uint32_t random;
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    Player *player = &PLAYER_DATA(&g_player)->player;
    switch (self->phase) {
        case 0:
            data->mode = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->turnSpeed = (signed char)self->spawn.settings.spawnSetting2 != 0 ? 32 : -32;
            self->animation = 2;
            *(short *)&self->phase = 1;
        case 1:
            random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            g_randomSeed = random;
            data->hoverTimeData.hoverTime = g_jakkoHoverWaits[random & 0xf];
            *(short *)&self->phase = 2;
        case 2:
            data->hoverTimeData.hoverTime--;
            if (data->hoverTimeData.hoverTime == 0) {
                *(short *)&self->phase = 3;
            }
            break;
        case 3:
            self->velocity.y = 0;
            swayAmount = ComputeSquaredRatio(64, 256);
            random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            g_randomSeed = random;
            if ((random & 1) != 0) {
                swayAmount = -swayAmount;
            }
            self->acceleration.y = swayAmount;
            *(short *)&self->phase = 4;
        case 4:
        case 5:
            self->velocity.y += self->acceleration.y;
            verticalSpeed = self->velocity.y;
            if (self->subPhase == 0) {
                if ((verticalSpeed < 0 ? -verticalSpeed : verticalSpeed) >= 256) {
                    self->acceleration.y = -self->acceleration.y;
                    self->velocity.y = self->velocity.y > 0 ? 256 : -256;
                    self->subPhase = 1;
                }
            } else {
                swayAmount = abs(self->acceleration.y);
                if ((uint32_t)(verticalSpeed + swayAmount) < (uint32_t)(swayAmount * 2)) {
                    self->velocity.y = 0;
                    self->velocity.x = 0;
                    if (self->phase == 4) {
                        self->phase++;
                        self->subPhase = 0;
                    } else {
                        *(short *)&self->phase = 1;
                    }
                }
            }
            break;
    }
    ApproachMagnitude(&self->velocity.z, -8, -(int)self->headPitchData.speedLimit);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    self->rotation.heading += self->turnSpeed;
    if (self->rotation.pitch != 0) {
        ApproachAngleByStep(&self->rotation.pitch, 0, 32);
    }
    if ((signed char)data->shotTimer != 0) {
        data->shotTimer--;
    }
    if ((signed char)data->shotTimer == 0 &&
        GetDistanceXZ(&self->position.coordinates, &player->position.coordinates) <
            JAKKO_MANDA_ATTACK_RANGE((signed char)self->spawn.settings.spawnSetting3)) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    if ((uint8_t)data->damageResult != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    data->savedPitch = self->rotation.pitch;
    data->savedHeading = self->rotation.heading;
}

/* 0x800E9114 */
void Stage00Miniature_AimAtPlayer(Actor *self)
{
    PartPosition *partPosition;
    Stage00MiniatureData *data;
    EntityPosition target;
    EntityPosition partPoint;
    Player *player;
    player = &g_player;
    data = STAGE00_MINIATURE_DATA(self);
    partPosition = GetModelPartPosition(self, 1);
    target.x.value = player->position.components.x.value;
    target.y.value = player->position.components.y.value - 0x800000;
    target.z.value = player->position.components.z.value;
    partPoint.x.value = partPosition->x << 16;
    partPoint.y.value = partPosition->y << 16;
    partPoint.z.value = partPosition->z << 16;
    data->aimHeading = GetHeadingTo(&target, &partPoint);
    data->aimPitch = ANGLE_180 - GetPitchTo(&target, &partPoint);
    if (data->aimHeading >= ANGLE_180) {
        data->aimHeading -= ANGLE_360;
    }
    if (data->aimHeading < -ANGLE_45) {
        data->aimHeading = -ANGLE_45;
    }
    if (data->aimHeading >= ANGLE_45) {
        data->aimHeading = ANGLE_45;
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    g_poseParts[1].pitch += data->aimPitch;
    g_poseParts[1].heading += data->aimHeading;
    UpdateAnimationRootTransform(self);
    if ((++self->spawn.settings.spawnSetting & 0xf) == 0) {
        self->spawn.settings.spawnSetting2++;
        self->spawn.settings.spawnSetting2 = (signed char)self->spawn.settings.spawnSetting2 % 16;
        SetEyesFrame(self, (signed char)self->spawn.settings.spawnSetting2);
        SetMouthFrame(self, (signed char)self->spawn.settings.spawnSetting2);
    }
}

/* 0x800E8DB8 */
void Jakko_MandaRuins_ReturnHome(Actor *self)
{
    int turn;
    uint32_t heading;
    int distance;
    EntityPosition target = {0}; /* original stack */
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    switch (self->phase) {
        case 0:
            data->mode = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->animation = 2;
            ENTITY_START_PHASE(self, 1);
        case 1:
            target.x.parts.units = data->homeX;
            target.y.parts.units = data->homeY;
            target.z.parts.units = data->homeZ;
            if ((data->contact & JAKKO_MANDA_RUINS_HIT_WALL) != 0) {
                distance = GetDistance3D(&self->position.coordinates, &target);
                heading = GetHeadingTo(&target, &self->position.coordinates);
                turn = ShortestAngleDelta12(self->rotation.heading, heading);
                if (turn + 1024U < 2048) {
                    turn = (((signed char)self->spawn.settings.spawnSetting2 != 0 ? 1024 : -1024) +
                            self->rotation.heading) >>
                           11;
                    target.x.parts.units =
                        (short)(distance * g_cosTable64[turn >> 6] >> 11) + self->position.components.x.parts.units;
                    target.z.parts.units =
                        (short)(distance * g_sinTable64[turn >> 6] >> 11) + self->position.components.z.parts.units;
                }
            }
            TurnToFacePoint(self, &target, 32);
            Jakko_TurnPitchToward(self, &target, 32);
            break;
        /* Any number above 1 compiles the same here. */
        case 2:
            break;
    }
    ApproachMagnitude(&self->velocity.z, -8, -self->headPitchData.speedLimit);
    MoveEntityByRotation((EntityBody *)self, 0, 0, self->velocity.z);
    distance = GetDistance3D(&self->position.coordinates, &target);
    if (distance < -self->headPitchData.speedLimit) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    if ((uint8_t)data->damageResult != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    data->savedPitch = self->rotation.pitch;
    data->savedHeading = self->rotation.heading;
}

extern ActorFunc g_jakkoMandaRuinsRiseSteps[];

/* 0x800E83BC */
void Jakko_MandaRuins_Rise(Actor *self)
{
    ENTITY_HANDLER(self, g_jakkoMandaRuinsRiseSteps, step)(self);
}

extern ActorFunc g_jakkoMandaRuinsCarriedSteps[];

/* 0x800E9120 */
void Jakko_MandaRuins_RunCarriedSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_jakkoMandaRuinsCarriedSteps, step)(self);
}

extern ActorFunc g_jakkoCarriedSteps[];

/* 0x800E8AEC */
void Jakko_RunCarriedSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_jakkoCarriedSteps, step)(self);
}

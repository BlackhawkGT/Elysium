#include "angles.h"
#include "appo_and_dah.h"
#include "appo_and_dah_carried.h"
#include "appo_and_dah_front_steps.h"
#include "appo_and_dah_scene_updates.h"
#include "appo_collision_flags.h"
#include "appo_front_of_base_motion.h"
#include "cached_player_position.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "jagd_krabbe.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "spawn_track.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "townsperson_city_scene.h"
#include "townsperson_route_callbacks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

void AppoAndDah_SpawnDustPuffAtPart(Actor *self);

/* 0x800ECF2C */
void AppoAndDah_Carried(Actor *self)
{
    int release;
    LongVector velocity;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (self->phase == 0) {
        data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_BOUNCES;
        self->phase = 1;
        if (self->life < 0) {
            self->animation = 4;
        } else {
            self->animation = 3;
        }
        ResetScale(self);
        UntrackSpawn(self);
        self->tint = ENTITY_TINT_NORMAL;
        data->timer = 0;
    }
    if (data->timer == 0) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 0xf) == 0) {
            if (self->variant == 0) {
                PlaySoundAt(SOUND_APPO_LAUGH, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_DAH_LAUGH, &self->position.coordinates);
            }
            data->timer = 40;
        }
    } else {
        data->timer--;
    }
    PlaceLiftedEntity((EntityBody *)self, 0, -24, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->frontOfBaseData.calbania.fallFlags &= ~APPO_AND_DAH_NO_HIT_SPHERE;
        data->hitHeading = (uint16_t)g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&velocity, 0, -256, -896);
            self->velocity.y = (short)velocity.y;
            self->velocity.z = (short)velocity.z;
            data->frontOfBaseData.calbania.fallFlags |= APPO_AND_DAH_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = -768;
            self->velocity.z = -64;
        }
        self->velocity.x = 0;
        self->acceleration.x = 0;
        self->acceleration.y = 64;
        self->rotation.heading = data->hitHeading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        AppoAndDah_FallAfterThrow(self);
    }
}

/* 0x800ECA14 */
void AppoAndDah_CalbaniaPlains_RunAtEndStep(Actor *self)
{
    int wasHit;
    uint16_t *tint = &self->tint;
    *tint = ENTITY_TINT_NORMAL;
    if ((APPO_AND_DAH_DATA(self)->frontOfBaseData.calbania.fallFlags & 2) == 0) {
        wasHit = CheckAppoAndDahHit(self);
        if (wasHit != 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_appoAndDahCalbaniaAtEndSteps[self->step](self);
}

/* 0x800EC8D8 */
void AppoAndDah_CalbaniaPlains_HopAtWall(Actor *self)
{
    uint32_t landed;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_IGNORES_WALLS | APPO_AND_DAH_NO_FALL;
            ENTITY_START_PHASE(self, 1);
            self->animation = 32;
            self->velocity.z = 0;
            self->velocity.x = 0;
            ResetScale(self);
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 33;
                self->phase = 2;
                self->velocity.z = -256;
                self->airborne = 1;
                self->velocity.y = -512;
                self->acceleration.y = 64;
                return;
            }
            break;
        case 2:
            landed = AppoAndDah_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->animation = 33;
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase = 3;
                data->frontOfBaseData.calbania.fallFlags |= APPO_AND_DAH_BOUNCES;
                return;
            }
            break;
        case 3:
            MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F6668 */
void AppoAndDah_FrontOfBase_Variant4_CyclePartsOnFlag(Actor *self, EventScene *scene)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->state) {
        case 0:
            if (self->step == 0) {
                if (AttachEntityModelVariant(self, &self->variant) == 0) {
                    RemoveActor(self);
                    return;
                }
                self->collisionShape = &g_appoAndDahEvent20CollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                self->previousAnimation = ANIMATION_NONE;
                data->hitData.animation.animationFlags |= APPO_AND_DAH_HOLD_POSE;
                AppoAndDah_ResetFace(self);
                if (*(signed char *)&self->spawn.settings.spawnSetting2 == 0) {
                    self->animation = 28;
                } else {
                    self->animation = 29;
                }
                if (IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_DOWN)) {
                    self->tint = ENTITY_TINT_HALF;
                }
                self->step = 1;
            } else if (scene->step != 0) {
                ENTITY_START_STATE(self, 1);
            }
            break;
        case 1:
            if (self->phase == 0) {
                data->hitData.animation.animationFlags &= ~APPO_AND_DAH_HOLD_POSE;
                self->phase = 1;
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            switch (self->phase) {
                case 0:
                    if (self->variant == IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST)) {
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = 5472;
                        self->position.components.z.parts.units = -190;
                        self->rotation.heading = 568;
                        self->animation = 31;
                        self->phase = 3;
                    } else {
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = 5019;
                        self->position.components.z.parts.units = -38;
                        self->rotation.heading = ANGLE_315;
                        self->animation = 30;
                        self->phase = 1;
                    }
                    break;
                case 1:
                    MoveEntityLocal((EntityBody *)self, 0, 0, -64);
                    if (scene->cueTime == 53) {
                        self->phase = 2;
                    }
                    break;
                case 2:
                    if (scene->cueTime == 55) {
                        data->hitData.animation.animationFrame = 15;
                        data->hitData.animation.animationFlags |= APPO_AND_DAH_HOLD_POSE;
                        self->phase = 3;
                    }
                    break;
                case 3:
                    if (scene->cueTime == 60) {
                        self->phase = 4;
                    }
                    break;
                case 4:
                    AppoAndDah_Variant4_CycleFaceParts(self);
                    if (scene->cueTime == 140) {
                        AppoAndDah_ResetFace(self);
                        self->phase = 5;
                    }
                    break;
                case 5:
                    return;
            }
            break;
    }
}

/* 0x800F4B68 */
uint32_t AppoAndDah_FrontOfBase_FallAndBounce(Actor *self, uint32_t heading)
{
    if ((APPO_AND_DAH_DATA(self)->routeData.frontOfBase.contact & APPO_AND_DAH_CONTACT_FLOOR) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        PlaySoundAt(SOUND_APPO_DAH_BOUNCE, &self->position.coordinates);
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800ED440 */
uint32_t AppoAndDah_FallAndBounce(Actor *self, uint32_t heading)
{
    if ((APPO_AND_DAH_DATA(self)->frontOfBaseData.calbania.moveEvents & APPO_AND_DAH_CONTACT_FLOOR) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        PlaySoundAt(SOUND_APPO_DAH_BOUNCE, &self->position.coordinates);
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800F372C */
void AppoAndDah_FrontOfBase_KnockDown(Actor *self)
{
    uint16_t hitHeading;
    int damage;
    Unit *dust;
    int headingGap;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->routeData.frontOfBase.behavior =
                APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_IGNORES_WALLS | APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES;
            self->animation = 7;
            hitHeading = data->hitHeading;
            headingGap = (self->rotation.heading & ANGLE_MASK) - (hitHeading & ANGLE_MASK);
            if (ANGLE_360 < headingGap + 2048U) {
                headingGap = (-headingGap ^ 0xfffU) + 1;
            }
            if (headingGap + 1024U < ANGLE_180) {
                self->rotation.heading = hitHeading;
                data->hitHeading = 0;
                self->animation = 5;
            } else {
                self->rotation.heading = hitHeading - ANGLE_180;
                data->hitHeading = ANGLE_180;
                self->animation = 6;
            }
            damage = data->hitData.hit.flags & HIT_DAMAGE;
            if (damage > 48) {
                damage = 48;
            }
            if (damage < 16) {
                damage = 16;
            }
            damage <<= 4;
            damage = -damage;
            self->velocity.z = damage;
            self->velocity.y = damage;
            self->acceleration.z = 32;
            self->velocity.x = 0;
            self->airborne = 1;
            self->acceleration.y = 64;
            if (self->variant == 0) {
                PlaySoundAt(SOUND_APPO_HURT, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_DAH_HURT, &self->position.coordinates);
            }
        case 1:
            damage = AppoAndDah_FrontOfBase_FallAndBounce(self, (int)self->rotation.heading - (int)data->hitHeading);
            if (damage != 0) {
                self->airborne = 0;
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->velocity.y = 0;
                self->phase++;
                data->routeData.frontOfBase.behavior &=
                    ~(APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES);
                PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading - (int)data->hitHeading, 0,
                                  0, (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (((g_frameCounter & 1) != 0) && (dust = CreateCommonUnit(), dust != 0)) {
                dust->flags = 1;
                dust->type = 0;
                dust->variant = 3;
                dust->spawnFlags |= 6;
                dust->position.x = self->position.components.x.parts.units;
                dust->position.y = self->position.components.y.parts.units;
                dust->position.z = self->position.components.z.parts.units;
                dust->spawn.values.spawnValue = 0x40;
            }
            if (0 <= self->velocity.z) {
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 5) {
                    self->animation = 7;
                } else {
                    self->animation = 8;
                }
                self->phase++;
                return;
            }
            break;
        case 4:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                headingGap = IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
                if (headingGap != 0) {
                    ENTITY_START_STATE(self, 0x203);
                    return;
                }
                if (self->animation == 7) {
                    self->animation = 0xe;
                } else {
                    self->animation = 0xf;
                }
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F5A40 */
void AppoAndDah_FrontOfBase_Variant2_CyclePartsOnFlag(Actor *self, EventScene *scene)
{
    AppoAndDahData *data;
    int result;
    data = APPO_AND_DAH_DATA(self);
    switch (self->state) {
        case 0:
            result = AttachEntityModelVariant(self, &self->variant);
            if (result == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_appoAndDahEvent1ECollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->hitData.animation.animationFlags |= APPO_AND_DAH_HOLD_POSE;
            AppoAndDah_ResetFace(self);
            result = IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_DOWN);
            if (result != 0) {
                self->tint = ENTITY_TINT_HALF;
                return;
            }
            break;
        case 1:
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            switch (self->phase) {
                case 0:
                    if (scene->cueTime == 30) {
                        self->animation = 2;
                        data->hitData.animation.animationFlags &= ~APPO_AND_DAH_HOLD_POSE;
                        self->phase = 1;
                    }
                    break;
                case 1:
                    if (MoveEntityLocal((EntityBody *)self, 0, 0, -256), scene->cueTime == 90) {
                        self->phase = 2;
                    }
                    break;
                case 2:
                    break;
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            switch (self->phase) {
                case 0:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = 5414;
                    self->position.components.y.parts.units = -486;
                    self->position.components.z.parts.units = 713;
                    self->animation = 2;
                    self->previousAnimation = ANIMATION_NONE;
                    data->hitData.animation.animationFrame = 27;
                    data->hitData.animation.animationFlags &= ~APPO_AND_DAH_HOLD_POSE;
                    self->phase = 1;
                case 1:
                    MoveEntityLocal((EntityBody *)self, 0, 0, -256);
                    if (scene->cueTime == 5) {
                        self->animation = 23;
                        data->hitData.animation.animationFrame = 0;
                        self->phase = 2;
                        return;
                    }
                    break;
                case 2:
                    MoveEntityLocal((EntityBody *)self, 0, 0, -256);
                    if (scene->cueTime == 10) {
                        self->phase = 3;
                        return;
                    }
                    break;
                case 3:
                    if (scene->cueTime == 20) {
                        AppoAndDah_ResetFace(self);
                        self->phase = 4;
                        return;
                    }
                    break;
                case 4:
                    AppoAndDah_Variant2_CycleFaceParts(self);
                    if (scene->cueTime == 33) {
                        self->parts[3].display |= PART_HIDDEN;
                        self->parts[10].display &= ~PART_HIDDEN;
                        self->phase = 5;
                        return;
                    }
                    break;
                case 5:
                    AppoAndDah_Variant2_CycleFaceParts(self);
                    if (scene->cueTime == 75) {
                        AppoAndDah_ResetFace(self);
                        self->phase = 6;
                        return;
                    }
                    break;
                case 6:
                    if (scene->cueTime == 90) {
                        self->animation = 24;
                        self->phase = 7;
                        return;
                    }
                    break;
                case 7:
                    AppoAndDah_Variant2_CycleFaceParts(self);
                    if (scene->cueTime == 235) {
                        AppoAndDah_ResetFace(self);
                        data->hitData.animation.animationFlags &= ~APPO_AND_DAH_HOLD_POSE;
                        self->phase = 8;
                    }
                    break;
                case 8:
                    break;
            }
    }
}

/* 0x800F33E4 */
void AppoAndDah_FrontOfBase_RunDownedStep(Actor *self)
{
    uint32_t brightness;
    uint32_t result;
    int value;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    brightness = (uint32_t)(uint8_t)data->frontOfBaseData.frontOfBase.brightness << 24;
    self->tint = ((int32_t)brightness >> 24) | ((int32_t)brightness >> 19) | ((int32_t)brightness >> 14);
    if ((data->routeData.frontOfBase.behavior & APPO_AND_DAH_IGNORES_DAMAGE) == 0) {
        result = AppoAndDah_ApplyDamage(self);
        if ((result & 1) != 0) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_appoAndDahFrontOfBaseDownedSteps[self->step](self);
    value = AppoAndDah_FrontOfBase_MoveWithCollision(self);
    if ((value != 0) &&
        (self->airborne = 1, (data->routeData.frontOfBase.behavior & APPO_AND_DAH_NO_FALL) == 0)) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    result = TryPlayerLiftEntity(self, 0);
    if (result != 0) {
        ENTITY_START_STATE(self, 4);
        data->routeData.frontOfBase.behavior |= APPO_AND_DAH_NO_HIT_SPHERE;
        return;
    }
    if (((self->airborne == 0) && (((uint32_t)(uint16_t)self->position.components.x.parts.units - 4864u) < 1024)) &&
        ((uint16_t)(self->position.components.z.parts.units + 768U) < 1104)) {
        SetGameFlag(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
        if (self->variant != 0) {
            value = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
            if (value == 0) {
                SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            }
        }
    }
}

/* 0x800EB898 */
void UpdateAppoAndDah_CalbaniaPlains(Actor *self)
{
    AppoAndDahData *data;
    int status;
    EntityStats *stats;
    PartPosition *modelPartPosition;

    self->previousAnimation = self->animation;
    data = APPO_AND_DAH_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data->frontOfBaseData.calbania.animationStartFrame = 0;
    g_appoAndDahCalbaniaStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        g_originalStackWriter = WRITER_ACTOR_ANIMATION; /* original stack */
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (int)(signed char)data->frontOfBaseData.calbania.animationStartFrame);
        }
        g_originalStackWriter = 0; /* original stack */
        status = (signed char)data->frontOfBaseData.calbania.fallFlags;
        stats = g_entityStats[self->type];
        modelPartPosition = GetModelPartPosition(self, 0);
        data->hitData.hit.flags = 0;
        data->hitData.hit.x = self->previousPosition.x.parts.units;
        data->hitData.hit.z = self->previousPosition.z.parts.units;
        if ((status & APPO_AND_DAH_NO_HIT_SPHERE) == 0) {
            if ((status & APPO_AND_DAH_HURTS_ON_TOUCH) == 0) {
                AddHitSphere(&modelPartPosition->x, &data->hitData.hit,
                             (uint32_t)self->index << 24 |
                                 (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | (HIT_CLASS_OBJECT | 0xa)),
                             (HIT_NO_DANGER_WARNING | HIT_BODY | HIT_TOUCH));
            } else {
                AddHitSphere(&modelPartPosition->x, &data->hitData.hit,
                             (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x20000a),
                             stats->stunDamage | (HIT_FROM_PLAYER | HIT_NO_DANGER_WARNING));
            }
        }
        if (*(uint16_t *)&self->state != 3) {
            AS_ORIGINAL_STACK_WRITER(WRITER_ACTOR_SHADOW, AddShadow((EntityBody *)self, 48, 352, 0)); /* original stack */
        }
    }
}

/* 0x800F136C */
void AppoAndDah_FrontOfBase_Init(Actor *self)
{
    AppoAndDahData *data;
    int oldEngineFlags;
    int type;
    EntityStats *stats;
    int entityFloorHeight;
    int result;
    int life;
    data = APPO_AND_DAH_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    result = AttachEntityModelVariant(self, &self->variant);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    oldEngineFlags = self->engineFlags;
    self->rotation.pitch = 0;
    type = self->type;
    self->rotation.roll = 0;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags = oldEngineFlags | ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(type);
    life = (uint16_t)stats->life;
    self->collisionShape = &g_appoAndDahFrontOfBaseCollisionShape;
    self->extraCollisionShapes = &g_appoAndDahFrontOfBaseExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life << 4;
    ZeroWordRange(data, &self->data.words[7]);
    data->hitData.hit.x = self->position.components.x.parts.units;
    data->hitData.hit.z = self->position.components.z.parts.units;
    data->hitData.hit.flags = 0;
    data->routeData.frontOfBase.routePoint = 0;
    data->routeData.frontOfBase.nextRoutePoint = 0;
    data->frontOfBaseData.frontOfBase.previousRoutePoint = 0;
    data->frontOfBaseData.frontOfBase.blinkTimer = 0;
    data->frontOfBaseData.frontOfBase.brightness = 16;
    data->frontOfBaseData.frontOfBase.animationStartFrame = 0;
    data->frontOfBaseData.frontOfBase.checkCollision = 0;
    result = IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
    if (result != 0) {
        self->extraCollisionShapeCount = 0;
        ENTITY_START_STATE(self, 3);
    } else {
        ENTITY_START_STATE(self, 1);
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = entityFloorHeight;
    MarkEntityCell((uint32_t)self->index, 0);
    self->moveHeading = 0;
}

/* 0x800EBA54 */
void AppoAndDah_CalbaniaPlains_Init(Actor *self)
{
    AppoAndDahData *data;
    int oldEngineFlags;
    int type;
    EntityStats *stats;
    int entityFloorHeight;
    int result;
    int life;
    data = APPO_AND_DAH_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    result = AttachEntityModelVariant(self, &self->variant);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    oldEngineFlags = self->engineFlags;
    self->rotation.pitch = 0;
    type = self->type;
    self->rotation.roll = 0;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags = oldEngineFlags | ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(type);
    life = (uint16_t)stats->life;
    self->collisionShape = &g_appoAndDahCalbaniaCollisionShape;
    self->extraCollisionShapes = g_appoAndDahCalbaniaExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life << 4;
    ZeroWordRange(data, &self->data.words[7]);
    data->hitData.hit.x = self->position.components.x.parts.units;
    data->hitData.hit.z = self->position.components.z.parts.units;
    data->hitData.hit.flags = 0;
    data->frontOfBaseData.calbania.routePoint = 0;
    data->frontOfBaseData.calbania.nextRoutePoint = 0;
    data->frontOfBaseData.calbania.invincibilityTimer = 0;
    data->frontOfBaseData.calbania.animationStartFrame = 0;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        *(uint8_t **)&data->routeData.route = (uint8_t *)&g_appoAndDahCalbaniaShortRoute;
        data->frontOfBaseData.calbania.pointCount = 5;
    } else {
        *(uint8_t **)&data->routeData.route = (uint8_t *)&g_appoAndDahCalbaniaLongRoute;
        data->frontOfBaseData.calbania.pointCount = 9;
    }
    ENTITY_START_STATE(self, 1);
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = entityFloorHeight;
    MarkEntityCell((uint32_t)self->index, 0);
}

/* 0x800F1174 */
void UpdateAppoAndDah_FrontOfBase(Actor *self)
{
    AppoAndDahData *data;
    int status;
    EntityStats *stats;
    PartPosition *modelPartPosition;
    self->previousAnimation = self->animation;
    data = APPO_AND_DAH_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data->frontOfBaseData.frontOfBase.animationStartFrame = 0;
    data->frontOfBaseData.frontOfBase.effectRequest = 0;
    g_appoAndDahFrontOfBaseStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (int)(signed char)data->frontOfBaseData.frontOfBase.animationStartFrame);
        }
        if ((signed char)data->frontOfBaseData.frontOfBase.effectRequest != 0) {
            AppoAndDah_SpawnDustPuffAtPart(self);
        }
        status = (signed char)data->routeData.frontOfBase.behavior;
        stats = g_entityStats[self->type];
        modelPartPosition = GetModelPartPosition(self, 0);
        data->hitData.hit.flags = 0;
        data->hitData.hit.x = self->previousPosition.x.parts.units;
        data->hitData.hit.z = self->previousPosition.z.parts.units;
        if ((status & APPO_AND_DAH_NO_HIT_SPHERE) == 0) {
            if ((status & APPO_AND_DAH_HURTS_ON_TOUCH) == 0) {
                AddHitSphere(&modelPartPosition->x, &data->hitData.hit,
                             (uint32_t)self->index << 24 |
                                 (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | (HIT_CLASS_OBJECT | 0xa)),
                             (HIT_NO_DANGER_WARNING | HIT_BODY | HIT_TOUCH));
            } else {
                AddHitSphere(&modelPartPosition->x, &data->hitData.hit,
                             (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x20000a),
                             stats->stunDamage | (HIT_FROM_PLAYER | HIT_NO_DANGER_WARNING));
            }
        }
        if (*(uint16_t *)&self->state != 4) {
            AddShadow((EntityBody *)self, 48, 352, 0);
        }
        if ((signed char)data->frontOfBaseData.frontOfBase.checkCollision != 0) {
            QueueCollisionProbe(self, 1, -1, 0);
        }
    }
}

/* 0x800F14BC */
void AppoAndDah_FrontOfBase_RunEscortStep(Actor *self)
{
    signed char blinkTimer;
    uint16_t brightness;
    int hit;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    brightness = data->frontOfBaseData.frontOfBase.brightness;
    self->tint = (uint32_t)(int)(signed char)brightness | ((uint32_t)(int)(signed char)brightness << 5) |
                 ((uint32_t)(int)(signed char)brightness << 10);
    if ((signed char)data->frontOfBaseData.frontOfBase.blinkTimer != 0) {
        blinkTimer = --data->frontOfBaseData.frontOfBase.blinkTimer;
        if (blinkTimer != 0) {
            if ((blinkTimer & 3) != 0) {
                self->flags |= ENTITY_VISIBLE;
            } else {
                self->flags &= ~ENTITY_VISIBLE;
            }
        } else {
            self->flags |= ENTITY_VISIBLE;
            data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_NO_HIT_SPHERE;
        }
    } else if ((data->routeData.frontOfBase.behavior & APPO_AND_DAH_IGNORES_DAMAGE) == 0) {
        hit = AppoAndDah_ApplyDamage(self);
        if (hit != 0) {
            self->parts[2].display &= ~PART_HIDDEN;
            self->parts[6].display |= PART_HIDDEN;
            if (hit > 0) {
                if ((hit & 2) != 0) {
                    self->step = 10;
                    ENTITY_RESET_PHASE(self);
                } else {
                    self->step = 9;
                    ENTITY_RESET_PHASE(self);
                }
            } else {
                ENTITY_START_STATE(self, 0x202);
                AppoAndDah_FrontOfBase_RunDownedStep(self);
                return;
            }
        }
    }
    g_appoAndDahFrontOfBaseEscortSteps[self->step](self);
    if ((signed char)data->frontOfBaseData.frontOfBase.blinkTimer != 0) {
        data->routeData.frontOfBase.behavior |= APPO_AND_DAH_NO_HIT_SPHERE;
    }
    if (AppoAndDah_FrontOfBase_MoveWithCollision(self) != 0) {
        self->airborne = 1;
        if ((data->routeData.frontOfBase.behavior & APPO_AND_DAH_NO_FALL) == 0) {
            self->step = 8;
            ENTITY_RESET_PHASE(self);
        }
    } else if ((data->routeData.frontOfBase.contact &
                (APPO_AND_DAH_CONTACT_WALL_X | APPO_AND_DAH_CONTACT_WALL_Z)) != 0 &&
               (data->routeData.frontOfBase.behavior & APPO_AND_DAH_IGNORES_WALLS) == 0) {
        self->step = 11;
        ENTITY_RESET_PHASE(self);
    }
    if (TryPlayerLiftEntity(self, 0) != 0) {
        data->frontOfBaseData.frontOfBase.blinkTimer = 0;
        self->flags |= ENTITY_VISIBLE;
        self->parts[2].display &= ~PART_HIDDEN;
        self->parts[6].display |= PART_HIDDEN;
        ENTITY_START_STATE(self, 4);
        data->routeData.frontOfBase.behavior |= APPO_AND_DAH_NO_HIT_SPHERE;
        return;
    }
    if ((signed char)self->airborne == 0 && (uint16_t)(self->position.components.x.parts.units - 4864) < 1024 &&
        (uint16_t)(self->position.components.z.parts.units + 768) < 1104) {
        SetGameFlag(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
        if (self->variant != 0) {
            if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) == 0) {
                SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            }
        }
        if (self->step < 9) {
            ENTITY_START_STATE(self, 0x203);
        }
    }
}

/* 0x800F54F0 */
void AppoAndDah_FrontOfBase_RunPartsAnimation10(Actor *self, EventScene *scene)
{
    uint8_t *data;
    uint8_t phase;
    int attached;
    data = self->data.bytes;
    switch (self->state) {
        case 0:
            if (self->step == 0) {
                attached = AttachEntityModelVariant(self, &self->variant);
                if (attached == 0) {
                    RemoveActor(self);
                } else {
                    self->collisionShape = &g_appoAndDahEvent1DCollisionShape;
                    ZeroWordRange(&self->data, &self->data.words[7]);
                    self->animation = 16;
                    self->previousAnimation = ANIMATION_NONE;
                    ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                        ((AppoAndDahData *)data)->hitData.animation.animationFlags | 1;
                    AppoAndDah_ResetFace(self);
                    self->step = 1;
                }
                return;
            }
            if (scene->step != 0) {
                ENTITY_START_STATE(self, 1);
                return;
            }
            break;
        case 1:
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            phase = self->phase;
            switch (phase) {
                case 0:
                    if (scene->cueTime == 30) {
                        self->animation = 16;
                        ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                            ((AppoAndDahData *)data)->hitData.animation.animationFlags & ~APPO_AND_DAH_HOLD_POSE;
                        self->parts[2].display |= PART_HIDDEN;
                        self->parts[7].display &= ~PART_HIDDEN;
                        self->phase = 1;
                    }
                    break;
                case 1:
                    if (scene->cueTime == 32) {
                        AppoAndDah_ResetFace(self);
                        self->phase = 2;
                    }
                    break;
                case 2:
                    if (AnimateAppoAndDahParts(self), scene->cueTime == 122) {
                        AppoAndDah_ResetFace(self);
                        self->phase = 3;
                    }
                    break;
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            switch (self->phase) {
                case 0:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = -4334;
                    self->position.components.y.parts.units = -726;
                    self->position.components.z.parts.units = -1695;
                    self->phase = 1;
                case 1:
                    if (scene->cueTime == 2) {
                        self->animation = 17;
                        ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                            ((AppoAndDahData *)data)->hitData.animation.animationFlags & ~APPO_AND_DAH_HOLD_POSE;
                        self->parts[7].display |= PART_HIDDEN;
                        self->parts[2].display &= ~PART_HIDDEN;
                        self->phase = 2;
                    }
                    break;
                case 2:
                    break;
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
                return;
            }
            break;
        case 4:
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 5);
                return;
            }
            break;
        case 5:
            if (self->phase == 0) {
                self->rotation.heading = 3200;
                self->animation = 18;
                ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                    ((AppoAndDahData *)data)->hitData.animation.animationFlags & ~APPO_AND_DAH_HOLD_POSE;
                self->phase = 1;
            }
    }
}

/* 0x800F517C */
void AppoAndDah_FrontOfBase_RunPartsAnimation16(Actor *self, EventScene *scene)
{
    uint8_t *data;
    int attached;
    data = self->data.bytes;
    switch (self->state) {
        case 0:
            if (self->step == 0) {
                attached = AttachEntityModelVariant(self, &self->variant);
                if (attached == 0) {
                    RemoveActor(self);
                } else {
                    self->collisionShape = &g_appoAndDahEvent1DCollisionShape;
                    ZeroWordRange(&self->data, &self->data.words[7]);
                    self->animation = 22;
                    self->previousAnimation = ANIMATION_NONE;
                    ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                        ((AppoAndDahData *)data)->hitData.animation.animationFlags | 1;
                    AppoAndDah_ResetFace(self);
                    self->step = 1;
                }
                return;
            }
            if (scene->step != 0) {
                ENTITY_START_STATE(self, 1);
                return;
            }
            break;
        case 1:
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            switch (self->phase) {
                case 0:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = -4396;
                    self->position.components.y.parts.units = -735;
                    self->position.components.z.parts.units = -1772;
                    self->phase = 1;
                    break;
                case 1:
                    if (scene->cueTime == 60) {
                        self->animation = 22;
                        ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                            ((AppoAndDahData *)data)->hitData.animation.animationFlags & ~APPO_AND_DAH_HOLD_POSE;
                        self->phase = 2;
                    }
                    break;
                case 2:
                    break;
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            switch (self->phase) {
                case 0:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = -4396;
                    self->position.components.y.parts.units = -735;
                    self->position.components.z.parts.units = -1748;
                    self->phase = 1;
                    break;
                case 1:
                    if (scene->cueTime == 10) {
                        AppoAndDah_ResetFace(self);
                        self->animation = 19;
                        ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                            ((AppoAndDahData *)data)->hitData.animation.animationFlags & ~APPO_AND_DAH_HOLD_POSE;
                        self->phase++;
                    }
                    break;
                case 2:
                    AnimateAppoAndDahParts(self);
                    if (scene->cueTime == 155) {
                        AppoAndDah_ResetFace(self);
                        self->phase++;
                    }
                    break;
                case 3:
                    if (scene->cueTime == 158) {
                        self->animation = 20;
                        ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                            ((AppoAndDahData *)data)->hitData.animation.animationFlags & ~APPO_AND_DAH_HOLD_POSE;
                        self->phase++;
                    }
                    break;
                case 4:
                    AnimateAppoAndDahParts(self);
                    if (scene->cueTime == 340) {
                        AppoAndDah_ResetFace(self);
                        self->phase++;
                    }
                    break;
                case 5:
                    if (scene->cueTime == 350) {
                        self->phase++;
                    }
                    break;
                case 6:
                    AnimateAppoAndDahParts(self);
                    if (scene->cueTime == 430) {
                        AppoAndDah_ResetFace(self);
                        self->phase++;
                    }
                    break;
                case 7:
                    AnimateAppoAndDahParts(self);
                    if (scene->cueTime == 450) {
                        self->animation = 21;
                        ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                            ((AppoAndDahData *)data)->hitData.animation.animationFlags & ~APPO_AND_DAH_HOLD_POSE;
                        self->phase++;
                    }
                    break;
                case 8:
                    break;
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
                return;
            }
            break;
        case 4:
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 5);
                return;
            }
            break;
        case 5:
            switch (self->phase) {
                case 0:
                    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                        self->animation = 2;
                        ((AppoAndDahData *)data)->hitData.animation.animationFlags =
                            ((AppoAndDahData *)data)->hitData.animation.animationFlags & ~APPO_AND_DAH_HOLD_POSE;
                        self->phase = 1;
                    }
                    break;
                case 1:
                    MoveEntityLocal((EntityBody *)self, 0, 0, -384);
                    return;
                    break;
            }
    }
}

/* 0x800F28DC */
void AppoAndDah_FrontOfBase_FallToGround(Actor *self)
{
    uint32_t landed;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior =
                APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_IGNORES_WALLS | APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES;
            self->phase = 1;
            if (self->velocity.z < 0) {
                self->animation = 5;
            } else {
                self->animation = 6;
            }
            self->acceleration.y = 64;
        case 1:
            landed = AppoAndDah_FrontOfBase_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase = 2;
            }
        case 2:
            if (((signed char)self->airborne == 0) &&
                (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0)) {
                if (self->animation == 5) {
                    self->animation = 7;
                } else {
                    self->animation = 8;
                }
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 7) {
                    self->animation = 9;
                } else {
                    self->animation = 10;
                }
                self->phase = 4;
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F30C4 */
void AppoAndDah_FrontOfBase_BounceOffWall(Actor *self)
{
    short heading;
    Unit *dust;
    int routeIndex;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch ((uint8_t)(self->phase)) {
        case 0:
            data->routeData.frontOfBase.behavior = APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_IGNORES_WALLS;
            ENTITY_START_PHASE(self, 1);
            data->hitHeading = self->rotation.heading - ANGLE_180;
            self->animation = 6;
            self->velocity.z = -512;
            self->acceleration.z = 32;
            self->velocity.x = 0;
            if ((signed char)self->airborne != 0) {
                self->acceleration.y = 64;
            } else {
                self->velocity.y = 0;
            }
            PlaySoundAt(SOUND_APPO_DAH_BUMP, &self->position.coordinates);
            PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
        case 1:
            MovePositionAtHeading(&self->position.coordinates, (int)data->hitHeading, 0, (int)self->velocity.y,
                                  (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (((g_frameCounter & 1) != 0) && (dust = CreateCommonUnit(), dust != 0)) {
                dust->flags = 1;
                dust->type = 0;
                dust->variant = 3;
                dust->spawnFlags |= 6;
                dust->position.x = self->position.components.x.parts.units;
                dust->position.y = self->position.components.y.parts.units;
                dust->position.z = self->position.components.z.parts.units;
                dust->spawn.values.spawnValue = 0x40;
            }
            if (0 <= self->velocity.z) {
                self->phase++;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
                self->animation = 8;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 10;
                self->phase++;
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
                self->rotation.heading = heading;
                if (heading < ANGLE_45) {
                    self->rotation.heading = 0;
                } else {
                    if (heading < ANGLE_135) {
                        self->rotation.heading = ANGLE_90;
                    } else {
                        if (heading < 2560) {
                            self->rotation.heading = ANGLE_180;
                        } else {
                            self->rotation.heading = heading < ANGLE_315 ? 3072 : 0;
                        }
                    }
                }
                if (IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                    ENTITY_START_STATE(self, 0x203);
                    return;
                }
                if ((uint16_t)(self->position.components.x.parts.units - 2560U) < (uint16_t)1536) {
                    self->rotation.heading = ANGLE_90;
                    data->frontOfBaseData.frontOfBase.previousRoutePoint = 3;
                    data->routeData.frontOfBase.routePoint = 3;
                } else if (data->routeData.frontOfBase.routePoint !=
                           data->frontOfBaseData.frontOfBase.previousRoutePoint) {
                    data->routeData.frontOfBase.routePoint = data->frontOfBaseData.frontOfBase.previousRoutePoint;
                } else if (data->routeData.frontOfBase.routePoint != 3) {
                    data->frontOfBaseData.frontOfBase.previousRoutePoint = 3;
                    data->routeData.frontOfBase.routePoint = 3;
                } else {
                    for (routeIndex = 0; routeIndex < 11; routeIndex++) {
                        if (g_appoAndDahEscortRoute[routeIndex].x[self->variant] >
                            self->position.components.x.parts.units) {
                            data->routeData.frontOfBase.routePoint = (char)routeIndex;
                            data->frontOfBaseData.frontOfBase.previousRoutePoint = (char)routeIndex;
                            break;
                        }
                    }
                    if (routeIndex == 11) {
                        data->routeData.frontOfBase.routePoint = 5;
                        data->frontOfBaseData.frontOfBase.previousRoutePoint = 7;
                    }
                }
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F5FE8 */
void AppoAndDah_FrontOfBase_Variant3_CyclePartsOnFlag(Actor *self, EventScene *scene)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->state) {
        case 0:
            if (self->step == 0) {
                if (AttachEntityModelVariant(self, &self->variant) == 0) {
                    RemoveActor(self);
                    return;
                }
                self->collisionShape = &g_appoAndDahEvent1FCollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                self->animation = 0;
                self->previousAnimation = ANIMATION_NONE;
                data->hitData.animation.animationFlags |= APPO_AND_DAH_HOLD_POSE;
                AppoAndDah_ResetFace(self);
                if (IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_DOWN)) {
                    self->tint = ENTITY_TINT_HALF;
                }
                self->step = 1;
                return;
            }
            if (scene->step != 0) {
                ENTITY_START_STATE(self, 1);
            }
            break;
        case 1:
            switch (self->phase) {
                case 0:
                    self->animation = 0;
                    data->hitData.animation.animationFlags &= ~APPO_AND_DAH_HOLD_POSE;
                    if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                        self->phase = 1;
                    } else {
                        self->phase = 4;
                        break;
                    }
                case 1:
                    AppoAndDah_Variant3_CycleFaceParts(self);
                    if (scene->cueTime == 51) {
                        data->hitData.animation.animationFrame = 0;
                        self->animation = 1;
                        data->hitData.animation.animationFrame = 10;
                        self->phase++;
                    }
                    break;
                case 2:
                    MoveEntityLocal((EntityBody *)self, 0, 0, -128);
                    AppoAndDah_Variant3_CycleFaceParts(self);
                    if (scene->cueTime == 60) {
                        data->hitData.animation.animationFrame = 0;
                        self->animation = 25;
                        self->phase++;
                    }
                    break;
                case 3:
                    MoveEntityLocal((EntityBody *)self, 0, 0, -128);
                    AppoAndDah_Variant3_CycleFaceParts(self);
                    if (scene->cueTime == 70) {
                        AppoAndDah_ResetFace(self);
                        self->phase = 7;
                    }
                    break;
                case 4:
                    if (scene->cueTime == 55) {
                        self->animation = 26;
                        data->hitData.animation.animationFlags &= ~APPO_AND_DAH_HOLD_POSE;
                        self->phase++;
                    }
                    break;
                case 5:
                    AppoAndDah_Variant3_CycleFaceParts(self);
                    if (scene->cueTime == 73) {
                        AppoAndDah_ResetFace(self);
                        self->phase++;
                    }
                    break;
                case 6:
                    if (scene->cueTime == 80) {
                        self->animation = 27;
                        self->phase = 7;
                    }
                    break;
                case 7:
                    break;
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            switch (self->phase) {
                case 0:
                    if (scene->cueTime == 30) {
                        if (self->variant != 0) {
                            self->phase = 2;
                        } else {
                            self->phase = 1;
                        }
                    }
                    break;
                case 1:
                    AppoAndDah_Variant3_CycleFaceParts(self);
                    if (scene->cueTime == 100) {
                        AppoAndDah_ResetFace(self);
                        self->phase = 2;
                    }
                    break;
                case 2:
                    break;
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            switch (self->phase) {
                case 0:
                    if (scene->cueTime == 10) {
                        if (self->variant != 0) {
                            self->phase = 1;
                        } else {
                            self->phase = 2;
                        }
                    }
                    break;
                case 1:
                    AppoAndDah_Variant3_CycleFaceParts(self);
                    if (scene->cueTime == 60) {
                        AppoAndDah_ResetFace(self);
                        self->phase = 4;
                    }
                    break;
                case 2:
                    if (scene->cueTime == 80) {
                        self->phase = 3;
                    }
                    break;
                case 3:
                    AppoAndDah_Variant3_CycleFaceParts(self);
                    if (scene->cueTime == 150) {
                        AppoAndDah_ResetFace(self);
                        self->phase = 4;
                    }
                    break;
                case 4:
                    break;
            }
            break;
    }
}

/* 0x800F17C0 */
void StopAppoAndDahMovement(Actor *self)
{
    self->animation = 1;
    ACTOR_DATA(self)->velocity.xy = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
}

/* 0x800F3A10 */
void AppoAndDah_FrontOfBase_RunAtBaseStep(Actor *self)
{
    uint16_t brightness;
    int result;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    brightness = data->frontOfBaseData.frontOfBase.brightness;
    self->tint = (uint32_t)(int)(signed char)brightness | ((uint32_t)(int)(signed char)brightness << 5) |
                 ((uint32_t)(int)(signed char)brightness << 10);
    if ((data->routeData.frontOfBase.behavior & APPO_AND_DAH_IGNORES_DAMAGE) == 0) {
        result = AppoAndDah_ApplyDamage(self);
        if (result != 0) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_appoAndDahFrontOfBaseAtBaseSteps[self->step](self);
    result = AppoAndDah_FrontOfBase_MoveWithCollision(self);
    if ((result != 0) &&
        (self->airborne = 1, (data->routeData.frontOfBase.behavior & APPO_AND_DAH_NO_FALL) == 0)) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F35D8 */
void AppoAndDah_FrontOfBase_FallWhileDown(Actor *self)
{
    uint32_t landed;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior =
                APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_IGNORES_WALLS | APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES;
            self->phase = 1;
            if (self->velocity.z < 0) {
                self->animation = 5;
            } else {
                self->animation = 6;
            }
            self->acceleration.y = 64;
        case 1:
            landed = AppoAndDah_FrontOfBase_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase = 2;
                data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_IGNORES_DAMAGE;
            }
        case 2:
            if (((signed char)self->airborne == 0) &&
                (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0)) {
                if (self->animation == 5) {
                    self->animation = 7;
                } else {
                    self->animation = 8;
                }
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 7) {
                    self->animation = 0xe;
                } else {
                    self->animation = 0xf;
                }
                self->phase = 4;
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F355C */
void AppoAndDah_FrontOfBase_StayDown(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (self->phase == 0) {
        data->routeData.frontOfBase.behavior = 0;
        ENTITY_START_PHASE(self, 1);
    }
    g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
    if ((g_randomSeed & 0x1f) == 0) {
        if (self->animation == 0xe) {
            data->frontOfBaseData.frontOfBase.effectRequest = 1;
            return;
        }
        data->frontOfBaseData.frontOfBase.effectRequest = 2;
    }
}

/* 0x800EBD94 */
void AppoAndDah_CalbaniaPlains_StopMoving(Actor *self)
{
    self->animation = 1;
    ACTOR_DATA(self)->velocity.xy = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
    ResetScale(self);
}

/* 0x800ECA84 */
void AppoAndDah_CalbaniaPlains_StopAtEnd(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    AppoAndDah_CalbaniaPlains_StopMoving(self);
    data->frontOfBaseData.calbania.fallFlags = 0;
    self->animation = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F1780 */
void AppoAndDah_FrontOfBase_StopAndStartRoute(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    StopAppoAndDahMovement(self);
    data->routeData.frontOfBase.behavior = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F226C */
void AppoAndDah_FrontOfBase_StandStill(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (self->phase == 0) {
        data->routeData.frontOfBase.behavior = 0;
        self->animation = 0;
        ENTITY_START_PHASE(self, 1);
    }
}

/* 0x800F2890 */
void AppoAndDah_FrontOfBase_PauseOnRoute(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (self->phase == 0) {
        data->routeData.frontOfBase.behavior = 0;
        self->animation = 13;
        self->velocity.z = 0;
        ENTITY_START_PHASE(self, 1);
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC43C */
void AppoAndDah_CalbaniaPlains_PauseOnRoute(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (self->phase == 0) {
        data->frontOfBaseData.calbania.fallFlags = 0;
        self->animation = 13;
        self->velocity.z = 0;
        ENTITY_START_PHASE(self, 1);
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC488 */
void AppoAndDah_CalbaniaPlains_FallToGround(Actor *self)
{
    uint8_t phase;
    uint32_t landed;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            data->frontOfBaseData.calbania.fallFlags =
                APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_IGNORES_WALLS | APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES;
            self->phase = 1;
            self->animation = 2;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            landed = AppoAndDah_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase = 2;
            }
            break;
        case 2:
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800ECD54 */
void AppoAndDah_CalbaniaPlains_FlinchAtEnd(Actor *self)
{
    uint16_t hitHeading;
    int angleDifference;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_IGNORES_WALLS;
            ENTITY_START_PHASE(self, 1);
            hitHeading = data->hitHeading;
            angleDifference = (self->rotation.heading & ANGLE_MASK) - (hitHeading & ANGLE_MASK);
            if (ANGLE_360 < angleDifference + 2048U) {
                angleDifference = (-angleDifference ^ 0xfffU) + 1;
            }
            if (angleDifference + 1024U < ANGLE_180) {
                self->rotation.heading = hitHeading;
                self->animation = 5;
            } else {
                self->rotation.heading = hitHeading - ANGLE_180;
                self->animation = 6;
            }
            ACTOR_DATA(self)->velocity.xy = 0;
            ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
            *(uint32_t *)&self->acceleration = 0;
            *(uint32_t *)&self->acceleration.z = 0;
            if ((signed char)self->airborne != 0) {
                self->acceleration.y = 64;
            } else {
                self->velocity.y = 0;
            }
            if (self->variant == 0) {
                PlaySoundAt(SOUND_APPO_HURT, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_DAH_HURT, &self->position.coordinates);
            }
            ResetScale(self);
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 5) {
                    self->animation = 7;
                } else {
                    self->animation = 8;
                }
                self->phase++;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 7) {
                    self->animation = 9;
                } else {
                    self->animation = 10;
                }
                self->phase++;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EBD54 */
void AppoAndDah_CalbaniaPlains_StopAndStartRoute(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    AppoAndDah_CalbaniaPlains_StopMoving(self);
    data->frontOfBaseData.calbania.fallFlags = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F3F30 */
void AppoAndDah_FrontOfBase_FlinchAtBase(Actor *self)
{
    uint16_t hitHeading;
    int angleDifference;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_IGNORES_WALLS;
            ENTITY_START_PHASE(self, 1);
            hitHeading = data->hitHeading;
            angleDifference = (self->rotation.heading & ANGLE_MASK) - (hitHeading & ANGLE_MASK);
            if (ANGLE_360 < angleDifference + 2048U) {
                angleDifference = (-angleDifference ^ 0xfffU) + 1;
            }
            if (angleDifference + 1024U < ANGLE_180) {
                self->rotation.heading = hitHeading;
                self->animation = 5;
            } else {
                self->rotation.heading = hitHeading - ANGLE_180;
                self->animation = 6;
            }
            ACTOR_DATA(self)->velocity.xy = 0;
            ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
            *(uint32_t *)&self->acceleration = 0;
            *(uint32_t *)&self->acceleration.z = 0;
            if (self->airborne != 0) {
                self->acceleration.y = 64;
            } else {
                self->velocity.y = 0;
            }
            if (self->variant == 0) {
                PlaySoundAt(SOUND_APPO_HURT, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_DAH_HURT, &self->position.coordinates);
            }
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 5) {
                    self->animation = 7;
                } else {
                    self->animation = 8;
                }
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 7) {
                    self->animation = 9;
                } else {
                    self->animation = 10;
                }
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F3AE0 */
void AppoAndDah_FrontOfBase_StopAtBase(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    StopAppoAndDahMovement(self);
    data->routeData.frontOfBase.behavior = APPO_AND_DAH_IGNORES_DAMAGE;
    self->animation = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    AppoAndDah_FrontOfBase_WaitAtRouteEnd(self);
}

/* 0x800F3EAC */
void AppoAndDah_FrontOfBase_FallAtBase(Actor *self)
{
    uint32_t landed;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior =
                APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_IGNORES_WALLS | APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES;
            self->phase = 1;
            self->animation = 1;
            self->acceleration.y = 64;
        case 1:
            landed = AppoAndDah_FrontOfBase_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F57B4 */
void AppoAndDah_ResetFace(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    signed char hidden = PART_HIDDEN;
    self->parts[9].display |= hidden;
    self->parts[8].display |= hidden;
    self->parts[1].display &= ~PART_HIDDEN;
    data->hitData.animation.partCycle = 0;
    data->hitData.animation.partCycleDelay = 0;
}

/* 0x800F2294 */
int FindAppoAndDahNearestActor(Actor *self, int *nearestIndex, int *nearestDistance, int *nearestHeading)
{
    int i;
    int distance;

    *nearestHeading = 0;
    *nearestIndex = -1;
    *nearestDistance = 0x7fffffff;
    i = 32;
    do {
        i--;
        if ((g_actors[i].flags & 3) != 0 && g_actors[i].type != 0x43) {
            distance = GetDistanceXZ(&g_actors[i].position.coordinates, &self->position.coordinates);
            if (*nearestDistance > distance) {
                *nearestDistance = distance;
                *nearestIndex = i;
            }
        }
    } while (i != 0);
    if (*nearestIndex < 0) {
        return -1;
    }
    *nearestHeading = GetHeadingTo(&g_actors[*nearestIndex].position.coordinates, &self->position.coordinates);
    return 0;
}

/* 0x800F17D8 */
uint32_t AppoAndDah_AdvanceQueuedMove(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    char nextRoutePoint = data->routeData.frontOfBase.nextRoutePoint;
    signed char previousRoutePoint = data->routeData.frontOfBase.routePoint;
    data->routeData.frontOfBase.routePoint = nextRoutePoint;
    data->frontOfBaseData.frontOfBase.previousRoutePoint = previousRoutePoint;
    if ((signed char)nextRoutePoint == 11) {
        ENTITY_START_STATE(self, 0x203);
        return 0;
    }
    g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
    if ((g_randomSeed & 7) == 0) {
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    } else {
        self->phase = 0;
    }
    return 1;
}

/* 0x800F4C04 */
void AppoAndDah_SpawnDustPuffAtPart(Actor *self)
{
    signed char effect;
    Unit *unit;
    ShortVector partPoint;
    PaddedShortVector spot;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    effect = data->frontOfBaseData.frontOfBase.effectRequest;
    switch (effect) {
        case 1:
            partPoint.x = 0;
            partPoint.y = 0;
            partPoint.z = -14;
            break;
        case 2:
            partPoint.x = 0;
            partPoint.y = 0;
            partPoint.z = 0;
            break;
        case 3:
            partPoint.x = 0;
            partPoint.y = -9;
            partPoint.z = -15;
            break;
    }
    TransformPointByModelPart(self, 1, &partPoint, &spot);
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 3;
        /* This 8-byte copy also writes the 2 bytes that follow the unit's position. */
        *(PaddedShortVector *)&unit->position = spot;
        effect = data->frontOfBaseData.frontOfBase.effectRequest;
        switch (effect) {
            case 1:
                unit->variant = 0x12;
                unit->spawn.values.spawnValue = self->rotation.heading;
                break;
            case 2:
                unit->variant = 0x13;
                unit->spawn.values.spawnValue = self->rotation.heading + 980;
                return;
            case 3:
                unit->variant = 0x14;
                unit->spawn.values.spawnValue = self->rotation.heading;
                return;
        }
    }
}

/* 0x800F2630 */
void AppoAndDah_FrontOfBase_SteerAwayFromNearestActor(Actor *self)
{
    struct {
        int index;
        int distance;
        int heading;
    } nearest = {0, 0, 0}; /* original stack */
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = 0;
            self->animation = 2;
            self->velocity.z = -512;
            self->phase = 1;
            if (FindAppoAndDahNearestActor(self, &nearest.index, &nearest.distance, &nearest.heading) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            } else {
                if (GetDistanceXZ(&g_cachedPlayerPosition, &self->position.coordinates) < nearest.distance) {
                    g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
                    if ((g_randomSeed & 0xf) == 0) {
                        nearest.heading = GetHeadingTo(&g_cachedPlayerPosition, &self->position.coordinates);
                        self->phase = 2;
                    }
                }
                data->timer = 48;
            }
            break;
        case 1:
            if (--data->timer == 0 ||
                FindAppoAndDahNearestActor(self, &nearest.index, &nearest.distance, &nearest.heading) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 2:
            if (--data->timer == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    /* These results stay unchanged when the search is skipped. */
    if (self->position.components.z.parts.units < -768) {
        if (nearest.distance < 1024) {
            nearest.heading += (uint32_t)-ANGLE_90 - ((uint32_t)data->timer << (self->variant + 1));
        } else if (nearest.distance < 2048) {
            nearest.heading = (uint32_t)nearest.heading - ANGLE_45;
        }
    } else {
        if (nearest.distance < 1024) {
            nearest.heading += ((uint32_t)data->timer << (self->variant + 1)) + ANGLE_90;
        } else if (nearest.distance < 2048) {
            nearest.heading = (uint32_t)nearest.heading + ANGLE_45;
        }
    }
    TurnEntityToward((struct EntityBody *)self, nearest.heading, 64);
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
}

/* 0x800F2E08 */
void AppoAndDah_FrontOfBase_SlideFromHit(Actor *self)
{
    uint16_t hitHeading;
    int angleDifference;
    Unit *dust;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_IGNORES_WALLS;
            ENTITY_START_PHASE(self, 1);
            hitHeading = data->hitHeading;
            angleDifference = (self->rotation.heading & ANGLE_MASK) - (hitHeading & ANGLE_MASK);
            if ((uint32_t)(angleDifference + ANGLE_180) > ANGLE_360) {
                angleDifference = (-angleDifference ^ 0xfff) + 1;
            }
            if ((uint32_t)(angleDifference + ANGLE_90) < ANGLE_180) {
                self->rotation.heading = hitHeading;
                self->animation = 5;
            } else {
                self->rotation.heading = hitHeading - ANGLE_180;
                self->animation = 6;
            }
            self->velocity.z = -512;
            self->acceleration.z = 32;
            self->velocity.x = 0;
            if (self->airborne != 0) {
                self->acceleration.y = 64;
            } else {
                self->velocity.y = 0;
            }
            if (self->variant == 0) {
                PlaySoundAt(SOUND_APPO_HURT, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_DAH_HURT, &self->position.coordinates);
            }
            PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
        case 1:
            MovePositionAtHeading(&self->position.coordinates, data->hitHeading, 0, self->velocity.y, self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if ((g_frameCounter & 1) != 0 && (dust = CreateCommonUnit()) != 0) {
                dust->flags = 1;
                dust->type = 0;
                dust->variant = 3;
                dust->spawnFlags |= 6;
                dust->position.x = self->position.components.x.parts.units;
                dust->position.y = self->position.components.y.parts.units;
                dust->position.z = self->position.components.z.parts.units;
                dust->spawn.values.spawnValue = 0x40;
            }
            if (self->velocity.z >= 0) {
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 5) {
                    self->animation = 7;
                } else {
                    self->animation = 8;
                }
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 7) {
                    self->animation = 9;
                } else {
                    self->animation = 10;
                }
                self->phase++;
                return;
            }
            break;
        case 4:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->frontOfBaseData.frontOfBase.blinkTimer = 64;
                if (IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                    ENTITY_START_STATE(self, 0x203);
                    return;
                }
                if ((uint16_t)self->position.components.x.parts.units - 2560U < 1536 &&
                    (uint16_t)(self->position.components.z.parts.units + 2816) < 2560) {
                    self->rotation.heading = ANGLE_90;
                    data->routeData.frontOfBase.routePoint =
                        data->frontOfBaseData.frontOfBase.previousRoutePoint = 3;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800ED4F0 */
uint32_t CheckAppoAndDahHit(Actor *self)
{
    uint32_t hit;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    hit = data->hitData.hit.flags;
    if (((hit & HIT_DAMAGE) != 0) && ((hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0)) {
        data->hitHeading = data->attackerHeading;
        self->tint = ENTITY_TINT_FLASH;
        if ((hit & (HIT_HEAVY | HIT_FROM_PLAYER)) != 0) {
            AdjustReputation(-500);
        }
        return 1;
    }
    if ((hit & HIT_TOUCH) != 0) {
        data->hitHeading = data->attackerHeading;
        return 1;
    }
    return 0;
}

/* 0x800F503C */
void UpdateAppoAndDah_FrontOfBase_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AppoAndDahSceneUpdateData *data = (AppoAndDahSceneUpdateData *)&self->data;
    uint16_t entityFloorHeight;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if (self->variant == 0) {
        g_appoAndDahFirstTwinScenes[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    } else {
        g_appoAndDahSecondTwinScenes[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            entityFloorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = entityFloorHeight;
        }
        if (self->animation != self->previousAnimation || (data->animationFlags & APPO_AND_DAH_HOLD_POSE) != 0) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)(self->animation), (uint32_t)data->animationFrame);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800F58F4 */
void UpdateAppoAndDah_FrontOfBase_Variant2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AppoAndDahSceneUpdateData *data = (AppoAndDahSceneUpdateData *)&self->data;
    uint16_t entityFloorHeight;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if ((g_eventScene.cueTime == 1) || (g_eventScene.cueTime != data->lastCueTime)) {
        data->lastCueTime = (uint8_t)g_eventScene.cueTime;
        g_appoAndDahVariant2Scenes[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            entityFloorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = entityFloorHeight;
        }
        if (self->animation != self->previousAnimation || (data->animationFlags & APPO_AND_DAH_HOLD_POSE) != 0) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (uint32_t)data->animationFrame);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x8010362C */
ActorSceneFunc g_appoAndDahFirstTwinScenes[1] = {
    AppoAndDah_FrontOfBase_RunPartsAnimation16,
};

/* 0x800F55A4 */
CollisionShape g_appoAndDahCalbaniaCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F5610 */
int16_t g_appoAndDahCalbaniaLongRoute[66] = {
    7704,  7408, 1060, 608,   257,  2,     8127,  8703, 2332, 2210,  513,   3,     9631,  8655, 3597,  3148, 769,
    4,     8114, 8669, 4534,  4630, 1025,  5,     8105, 6990, 6663,  6943,  1281,  6,     7427, 8474,  8112, 7926,
    1537,  7,    9483, 8218,  9538, 9312,  1793,  8,    9586, 10225, 10738, 10681, 2049,  9,    10865, 9475, 12258,
    12415, 2304, 0,    10112, 9888, 14336, 14336, 2048, 0,    10112, 9888,  15104, 15104, 0,    0,
};

/* 0x800F55BC */
int16_t g_appoAndDahCalbaniaShortRoute[42] = {
    2944, 3600, -2576, -2112, 257,  2,    3132, 2581, -642,  -1240, 513,  3,    1824, 3088,
    0,    144,  769,   4,     1456, 709,  2768, 839,  1025,  5,     -512, -320, 3072, 4352,
    1280, 0,    -3360, -3360, 4224, 4416, 1024, 0,    -4256, -4256, 4224, 4416, 0,    0,
};

/* 0x801034E0 */
CollisionShape g_appoAndDahFrontOfBaseCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x80103644 */
CollisionShape g_appoAndDahEvent1ECollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x80103654 */
CollisionShape g_appoAndDahEvent1FCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x80103664 */
CollisionShape g_appoAndDahEvent20CollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800ECBD0 */
void AppoAndDah_CalbaniaPlains_WalkToEndSpot(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    uint32_t heading;
    EntityPosition target = {0}; /* original stack */
    switch (self->phase) {
        case 0:
            data->frontOfBaseData.calbania.fallFlags = APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_IGNORES_WALLS;
            self->rotation.pitch = 0;
            self->flags |= ENTITY_VISIBLE;
            self->rotation.roll = 0;
            self->velocity.z = -512;
            self->animation = 2;
            self->phase = 1;
        case 1:
            target.x.parts.units =
                data->routeData.route[data->frontOfBaseData.calbania.pointCount + 1].x[self->variant];
            target.z.parts.units =
                data->routeData.route[data->frontOfBaseData.calbania.pointCount + 1].z[self->variant];
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 2048);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if ((uint16_t)(self->position.components.x.parts.units - (target.x.parts.units - 64)) < 128 &&
                (uint16_t)(self->position.components.z.parts.units - (target.z.parts.units - 64)) < 128) {
                self->phase = 2;
            }
            if ((signed char)self->spawn.settings.spawnSetting != 0) {
                self->position.components.y.parts.units += 2;
            }
            break;
        case 2:
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800ED1CC */
void AppoAndDah_CalbaniaPlains_FollowRoute(Actor *self)
{
    uint8_t phase;
    uint32_t heading;
    int distance;
    int playerDistance;
    EntityPosition target;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);

    READ_ORIGINAL_STACK_FRACTIONS(target, 0x1F800370); /* original stack */
    phase = self->phase;
    switch (phase) {
        case 0:
            data->frontOfBaseData.calbania.fallFlags = 0;
            self->animation = 2;
            self->velocity.z = -512;
            data->frontOfBaseData.calbania.nextRoutePoint =
                data->routeData.route[data->frontOfBaseData.calbania.routePoint]
                    .next[NEXT_RANDOM2() &
                          data->routeData.route[data->frontOfBaseData.calbania.routePoint].mask];
            self->phase = 1;
        case 1:
            target.x.parts.units =
                data->routeData.route[data->frontOfBaseData.calbania.nextRoutePoint].x[self->variant];
            target.z.parts.units =
                data->routeData.route[data->frontOfBaseData.calbania.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 128);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if ((uint16_t)(self->position.components.x.parts.units - (target.x.parts.units - 64)) < 128 &&
                (uint16_t)(self->position.components.z.parts.units - (target.z.parts.units - 64)) < 128) {
                data->frontOfBaseData.calbania.routePoint = data->frontOfBaseData.calbania.nextRoutePoint;
                if (data->frontOfBaseData.calbania.routePoint == data->frontOfBaseData.calbania.pointCount) {
                    self->step = 3;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                if ((NEXT_RANDOM2() & 7) == 0) {
                    self->step = 4;
                    ENTITY_RESET_PHASE(self);
                } else {
                    self->phase = 0;
                }
            }
            target.x.parts.units =
                data->routeData.route[data->frontOfBaseData.calbania.pointCount].x[self->variant];
            target.z.parts.units =
                data->routeData.route[data->frontOfBaseData.calbania.pointCount].z[self->variant];
            playerDistance = GetDistanceXZ(&g_player.position.coordinates, &target);
            distance = GetDistanceXZ(&self->position.coordinates, &target);
            if (playerDistance - distance > 6144) {
                self->phase = 2;
            }
            break;
        case 2:
            target.x.parts.units = g_player.position.components.x.parts.units;
            target.z.parts.units = g_player.position.components.z.parts.units;
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 64);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
            if (distance < 4608) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

extern ActorFunc g_appoAndDahCalbaniaPlainsLiftedSteps[];

/* 0x800ECEF0 */
void AppoAndDah_CalbaniaPlains_RunLiftedStep(Actor *self)
{
    ENTITY_HANDLER(self, g_appoAndDahCalbaniaPlainsLiftedSteps, step)(self);
}

extern ActorFunc g_appoAndDahFrontOfBaseLiftedSteps[];

/* 0x800F40C4 */
void AppoAndDah_FrontOfBase_RunLiftedStep(Actor *self)
{
    ENTITY_HANDLER(self, g_appoAndDahFrontOfBaseLiftedSteps, step)(self);
}

extern ActorSceneFunc g_appoAndDahVariant4Scenes[];

/* 0x800F651C */
void UpdateAppoAndDah_FrontOfBase_Variant4(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AppoAndDahSceneUpdateData *data = (AppoAndDahSceneUpdateData *)&self->data;
    uint16_t entityFloorHeight;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if ((g_eventScene.cueTime == 1) || (g_eventScene.cueTime != data->lastCueTime)) {
        data->lastCueTime = (uint8_t)g_eventScene.cueTime;
        g_appoAndDahVariant4Scenes[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            entityFloorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = entityFloorHeight;
        }
        if (self->animation != self->previousAnimation || (data->animationFlags & APPO_AND_DAH_HOLD_POSE) != 0) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

extern ActorSceneFunc g_appoAndDahVariant3Scenes[];

/* 0x800F5EC8 */
void UpdateAppoAndDah_FrontOfBase_Variant3(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint16_t entityFloorHeight;
    TownspersonSceneWalkerData *data = TOWNSPERSON_SCENE_WALKER_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_appoAndDahVariant3Scenes[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.coordinates.y.parts.units = entityFloorHeight;
        }
        if ((self->animation != self->previousAnimation) || ((data->animationFlags & APPO_AND_DAH_HOLD_POSE) != 0)) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800F3B40 */
void AppoAndDah_FrontOfBase_WaitAtRouteEnd(Actor *self)
{
    uint32_t arrivedSecond;
    int variant;
    int result;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (self->phase == 0) {
        data->routeData.frontOfBase.behavior = APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_STICKS_TO_FLOOR;
        variant = self->variant;
        ENTITY_START_PHASE(self, 1);
        self->moveHeading = 0;
        self->airborne = 0;
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->velocity.z = 0;
        self->rotation.pitch = 0;
        self->rotation.roll = 0;
        arrivedSecond = variant != IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
        result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
        if (result != 0) {
            if (arrivedSecond == 0) {
                self->animation = 27;
                self->rotation.heading = 1866;
                data->frontOfBaseData.frontOfBase.animationStartFrame = 21;
            } else {
                self->animation = 25;
                self->rotation.heading = 182;
                data->frontOfBaseData.frontOfBase.animationStartFrame = 38;
            }
            self->position.components.x.parts.units = g_appoAndDahEscortRoute[13].x[arrivedSecond];
            self->position.components.z.parts.units = g_appoAndDahEscortRoute[13].z[arrivedSecond];
            self->position.components.y.parts.units = -512;
            if (self->variant == 0) {
                data->frontOfBaseData.frontOfBase.checkCollision = 1;
            }
        } else {
            self->animation = 0;
            self->position.components.x.parts.units = g_appoAndDahEscortRoute[12].x[arrivedSecond];
            self->position.components.z.parts.units = g_appoAndDahEscortRoute[12].z[arrivedSecond];
            data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_IGNORES_DAMAGE;
        }
    }
    result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
    if (result != 0) {
        result = IsPlayerStandingOnEntity(self);
        self->spawn.settings.spawnSetting = (char)result;
        return;
    }
    result = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((EntityBody *)self, result, 256);
}

/* 0x800F2A18 */
void AppoAndDah_FrontOfBase_KnockedDown(Actor *self)
{
    uint16_t hitHeading;
    short knockback;
    int damage;
    Unit *dust;
    int headingGap;
    short backSpeed;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch ((uint8_t)(self->phase)) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->routeData.frontOfBase.behavior =
                APPO_AND_DAH_IGNORES_DAMAGE | APPO_AND_DAH_IGNORES_WALLS | APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES;
            self->animation = 7;
            hitHeading = data->hitHeading;
            headingGap = (self->rotation.heading & ANGLE_MASK) - (hitHeading & ANGLE_MASK);
            if (ANGLE_360 < headingGap + 2048U) {
                headingGap = (-headingGap ^ 0xfffU) + 1;
            }
            if (headingGap + 1024U < ANGLE_180) {
                self->rotation.heading = hitHeading;
                data->hitHeading = 0;
                self->animation = 5;
            } else {
                self->rotation.heading = hitHeading - ANGLE_180;
                data->hitHeading = ANGLE_180;
                self->animation = 6;
            }
            damage = data->hitData.hit.flags & HIT_DAMAGE;
            if (damage > 48) {
                damage = 48;
            }
            if (damage < 16) {
                damage = 16;
            }
            knockback = (short)(damage << 4);
            backSpeed = -knockback;
            self->velocity.z = backSpeed;
            self->acceleration.z = 32;
            self->velocity.x = 0;
            if (self->airborne != 0) {
                self->velocity.y -= knockback;
            } else {
                self->velocity.y = backSpeed;
            }
            self->airborne = 1;
            self->acceleration.y = 64;
            if (self->variant == 0) {
                PlaySoundAt(SOUND_APPO_HURT, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_DAH_HURT, &self->position.coordinates);
            }
        case 1:
            damage = AppoAndDah_FrontOfBase_FallAndBounce(self, (int)self->rotation.heading - (int)data->hitHeading);
            if (damage != 0) {
                self->airborne = 0;
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->velocity.y = 0;
                self->phase++;
                data->routeData.frontOfBase.behavior &= ~(APPO_AND_DAH_NO_FALL | APPO_AND_DAH_BOUNCES);
                PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading - (int)data->hitHeading, 0,
                                  0, (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (((g_frameCounter & 1) != 0) && (dust = CreateCommonUnit(), dust != 0)) {
                dust->flags = 1;
                dust->type = 0;
                dust->variant = 3;
                dust->spawnFlags |= 6;
                dust->position.x = self->position.components.x.parts.units;
                dust->position.y = self->position.components.y.parts.units;
                dust->position.z = self->position.components.z.parts.units;
                dust->spawn.values.spawnValue = 0x40;
            }
            if (0 <= self->velocity.z) {
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 5) {
                    self->animation = 7;
                } else {
                    self->animation = 8;
                }
                self->phase++;
                return;
            }
            break;
        case 4:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->animation == 7) {
                    self->animation = 9;
                } else {
                    self->animation = 10;
                }
                self->phase++;
                return;
            }
            break;
        case 5:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->frontOfBaseData.frontOfBase.blinkTimer = 64;
                headingGap = IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
                if (headingGap != 0) {
                    ENTITY_START_STATE(self, 0x203);
                    return;
                }
                if ((((uint16_t)self->position.components.x.parts.units - 2560U) < 1536) &&
                    ((uint16_t)(self->position.components.z.parts.units + 2816U) < 2560)) {
                    self->rotation.heading = ANGLE_90;
                    data->frontOfBaseData.frontOfBase.previousRoutePoint = 3;
                    data->routeData.frontOfBase.routePoint = 3;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                if ((g_randomSeed & 7) != 0) {
                    for (headingGap = 11; headingGap != 0; headingGap--) {
                        if (g_appoAndDahEscortRoute[headingGap].x[self->variant] <
                            self->position.components.x.parts.units) {
                            data->routeData.frontOfBase.nextRoutePoint = (char)headingGap;
                            break;
                        }
                    }
                    if (headingGap == 0) {
                        data->routeData.frontOfBase.nextRoutePoint = 1;
                    }
                    self->step = 3;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F1BAC */
void AppoAndDah_FrontOfBase_WalkToNextRoutePoint(Actor *self)
{
    EntityPosition target;
    int heading;
    uint8_t *variant;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);

    variant = &self->variant;
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = 0;
            self->animation = 2;
            self->velocity.z = -512;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            data->routeData.frontOfBase.nextRoutePoint =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.routePoint]
                    .next[g_randomSeed &
                          g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.routePoint].mask];
            /* The target fractions and Y are left unchanged. */
            target.x.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].x[*variant];
            target.z.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].z[*variant];
            heading = GetHeadingTo(&target, &self->position.coordinates);
            if (target.x.parts.units > self->position.components.x.parts.units) {
                self->phase = 1;
            } else {
                self->phase = 2;
            }
            TurnEntityToward((struct EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            break;
        case 1:
            target.x.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].x[*variant];
            target.z.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].z[*variant];
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (target.x.parts.units < self->position.components.x.parts.units) {
                AppoAndDah_AdvanceQueuedMove(self);
                return;
            }
            break;
        case 2:
            target.x.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].x[*variant];
            target.z.parts.units =
                g_appoAndDahEscortRoute[(signed char)data->routeData.frontOfBase.nextRoutePoint].z[*variant];
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (target.x.parts.units > self->position.components.x.parts.units) {
                AppoAndDah_AdvanceQueuedMove(self);
                return;
            }
            break;
    }
}

/* 0x800F57EC */
void AnimateAppoAndDahParts(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (data->hitData.animation.partCycleDelay != 0) {
        data->hitData.animation.partCycleDelay--;
        return;
    }
    data->hitData.animation.partCycleDelay = 3;
    switch (data->hitData.animation.partCycle & 7) {
        case 0:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 1:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 3:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 4:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 5:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 6:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 7:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
    }
    data->hitData.animation.partCycle++;
}

/* 0x800F5DC0 */
void AppoAndDah_Variant2_CycleFaceParts(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (data->hitData.animation.partCycleDelay != 0) {
        data->hitData.animation.partCycleDelay--;
        return;
    }
    data->hitData.animation.partCycleDelay = 3;
    switch (data->hitData.animation.partCycle & 7) {
        case 0:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 1:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 3:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 4:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 5:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 6:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 7:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
    }
    data->hitData.animation.partCycle++;
}

/* 0x800F6954 */
void AppoAndDah_Variant4_CycleFaceParts(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (data->hitData.animation.partCycleDelay != 0) {
        data->hitData.animation.partCycleDelay--;
        return;
    }
    data->hitData.animation.partCycleDelay = 3;
    switch (data->hitData.animation.partCycle & 7) {
        case 0:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 1:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 3:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 4:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 5:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 6:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 7:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
    }
    data->hitData.animation.partCycle++;
}

/* 0x800F6414 */
void AppoAndDah_Variant3_CycleFaceParts(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if (data->hitData.animation.partCycleDelay != 0) {
        data->hitData.animation.partCycleDelay--;
        return;
    }
    data->hitData.animation.partCycleDelay = 3;
    switch (data->hitData.animation.partCycle & 7) {
        case 0:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 1:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 3:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 4:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 5:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 6:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 7:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
    }
    data->hitData.animation.partCycle++;
}

/* 0x800F4D50 */
uint32_t AppoAndDah_ApplyDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    int died;
    uint32_t lifeLost;
    AppoAndDahData *data;
    hit = APPO_AND_DAH_DATA(self)->hitData.hit.flags;
    damage = hit & HIT_DAMAGE;
    data = APPO_AND_DAH_DATA(self);
    if (damage != 0) {
        lifeLost = 0;
        if ((hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->hitHeading = data->attackerHeading;
            self->tint = ENTITY_TINT_FLASH;
            lifeLost = damage;
            if ((hit & (HIT_HEAVY | HIT_FROM_PLAYER)) != 0) {
                AdjustReputation(-500);
            }
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            data->frontOfBaseData.frontOfBase.brightness = 8;
            SetGameFlag(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_DOWN);
            return 0xffffffff;
        }
        if (lifeLost != 0) {
            return 1;
        }
    }
    if ((hit & HIT_TOUCH) != 0) {
        data->hitHeading = data->attackerHeading;
        return 2;
    }
    return 0;
}

/* 0x800F4E30 */
uint32_t AppoAndDah_FrontOfBase_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);

    data->routeData.frontOfBase.contact = 0;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_WALL_Z;
        }
        if ((data->routeData.frontOfBase.behavior & APPO_AND_DAH_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_FLOOR;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_WALL_Z;
            }
        }
    }
    result = GetEntityFloorHeight((EntityBody *)self);
    if ((signed char)self->airborne == 0) {
        if ((data->routeData.frontOfBase.behavior & APPO_AND_DAH_STICKS_TO_FLOOR) != 0) {
            self->position.components.y.parts.units = (short)result;
            return 0;
        }
        if (16 < result - self->position.components.y.parts.units) {
            data->routeData.frontOfBase.contact |= APPO_AND_DAH_LEFT_FLOOR;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->routeData.frontOfBase.behavior & APPO_AND_DAH_BOUNCES) == 0) &&
        ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->routeData.frontOfBase.contact |= APPO_AND_DAH_CONTACT_FLOOR;
    }
    return 0;
}

/* 0x800F473C */
void AppoAndDah_FrontOfBase_TumbleAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    Unit *puff;
    if (data->hitData.hit.flags & HIT_BODY) {
        self->rotation.heading += ANGLE_180;
        data->routeData.frontOfBase.behavior |= APPO_AND_DAH_NO_HIT_SPHERE;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
        AdjustReputation(-500);
    }
    switch (self->phase) {
        case 0:
            self->rotation.pitch += ANGLE_45;
            if (AppoAndDah_FrontOfBase_FallAndBounce(self, self->rotation.heading) != 0) {
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->airborne = 0;
                self->acceleration.z = 32;
                self->velocity.y = 0;
                data->routeData.frontOfBase.behavior =
                    (data->routeData.frontOfBase.behavior | APPO_AND_DAH_STICKS_TO_FLOOR) & ~APPO_AND_DAH_BOUNCES;
                PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 1:
            self->rotation.pitch += ANGLE_45;
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, self->velocity.y,
                                  self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if ((g_frameCounter & 1) && (puff = CreateCommonUnit()) != 0) {
                puff->flags = 1;
                puff->type = 0;
                puff->variant = 3;
                puff->spawnFlags |= 6;
                puff->position.x = self->position.components.x.parts.units;
                puff->position.y = self->position.components.y.parts.units;
                puff->position.z = self->position.components.z.parts.units;
                puff->spawn.values.spawnValue = 0x40;
            }
            if (self->velocity.z > -256) {
                if ((short)(self->rotation.pitch & ANGLE_MASK) > ANGLE_180) {
                    self->rotation.heading -= ANGLE_90;
                    self->animation = 14;
                    self->velocity.x = self->velocity.z;
                    self->acceleration.x = self->acceleration.z;
                } else {
                    self->rotation.heading += ANGLE_90;
                    self->animation = 15;
                    self->velocity.x = -self->velocity.z;
                    self->acceleration.x = -self->acceleration.z;
                }
                self->velocity.z = 0;
                self->acceleration.z = 0;
                self->rotation.pitch = 0;
                self->phase = 2;
            }
            break;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, self->velocity.x,
                                  self->velocity.y, 0);
            self->velocity.x += self->acceleration.x;
            if (self->acceleration.x > 0) {
                if (self->velocity.x >= 0) {
                    self->phase = 3;
                }
            } else {
                if (self->velocity.x <= 0) {
                    self->phase = 3;
                }
            }
            break;
        case 3:
            data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_STICKS_TO_FLOOR;
            if (IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                ENTITY_START_STATE(self, 0x203);
            } else {
                ENTITY_START_STATE(self, 2);
            }
            return;
    }
    AppoAndDah_FrontOfBase_MoveWithCollision(self);
    if ((data->routeData.frontOfBase.contact & (APPO_AND_DAH_CONTACT_WALL_X | APPO_AND_DAH_CONTACT_WALL_Z)) &&
        (signed char)self->airborne != 0) {
        g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        if (g_randomSeed & 1) {
            self->rotation.heading +=
                (g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 0x1ff;
        } else {
            self->rotation.heading -=
                (g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 0x1ff;
        }
        self->velocity.z >>= 1;
        self->velocity.y = -512;
        PlaySoundAt(SOUND_APPO_DAH_BUMP, &self->position.coordinates);
    }
    if ((signed char)self->airborne == 0) {
        if ((uint16_t)(self->position.components.x.parts.units - 4864) < 1024 &&
            (uint16_t)(self->position.components.z.parts.units + 768) < 1104) {
            SetGameFlag(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
            if (self->variant != 0 && IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) == 0) {
                SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            }
        }
    }
}

/* 0x800F4350 */
void AppoAndDah_FrontOfBase_LandAfterThrow(Actor *self)
{
    Unit *puff;
    uint32_t landed;
    int i;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if ((APPO_AND_DAH_DATA(self)->hitData.hit.flags & HIT_BODY) != 0) {
        self->rotation.heading += ANGLE_180;
        data->routeData.frontOfBase.behavior |= APPO_AND_DAH_NO_HIT_SPHERE;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
        AdjustReputation(-500);
    }
    switch (self->phase) {
        case 0:
            landed = AppoAndDah_FrontOfBase_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->airborne = 0;
                self->acceleration.z = 32;
                self->velocity.y = 0;
                data->routeData.frontOfBase.behavior =
                    (data->routeData.frontOfBase.behavior | APPO_AND_DAH_STICKS_TO_FLOOR) & ~APPO_AND_DAH_BOUNCES;
                self->phase++;
                self->animation = 7;
                PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
            }
            break;
        case 1:
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y,
                                  (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (((g_frameCounter & 1) != 0) && (puff = CreateCommonUnit(), puff != 0)) {
                puff->flags = 1;
                puff->type = 0;
                puff->variant = 3;
                puff->spawnFlags |= 6;
                puff->position.x = self->position.components.x.parts.units;
                puff->position.y = self->position.components.y.parts.units;
                puff->position.z = self->position.components.z.parts.units;
                puff->spawn.values.spawnValue = 0x40;
            }
            if (0 <= self->velocity.z) {
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 9;
                self->phase++;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (IsGameFlagSet(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                    ENTITY_START_STATE(self, 0x203);
                } else {
                    for (i = 0; i < 11; i++) {
                        if (g_appoAndDahEscortRoute[i].x[self->variant] > self->position.components.x.parts.units) {
                            data->routeData.frontOfBase.routePoint = (char)i;
                            data->frontOfBaseData.frontOfBase.previousRoutePoint = (char)i;
                            break;
                        }
                    }
                    if (i == 11) {
                        data->routeData.frontOfBase.routePoint = 8;
                        data->frontOfBaseData.frontOfBase.previousRoutePoint = 5;
                    }
                    ENTITY_START_STATE(self, 1);
                }
                data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_STICKS_TO_FLOOR;
            }
    }
    AppoAndDah_FrontOfBase_MoveWithCollision(self);
    if ((data->routeData.frontOfBase.contact & (APPO_AND_DAH_CONTACT_WALL_X | APPO_AND_DAH_CONTACT_WALL_Z)) !=
        0) {
        if ((signed char)self->airborne != 0) {
            g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
            if ((g_randomSeed & 1) != 0) {
                self->rotation.heading +=
                    (g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 0x1ff;
            } else {
                self->rotation.heading -=
                    (g_randomSeed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR) & 0x1ff;
            }
            self->velocity.z >>= 1;
            self->velocity.y = -512;
            PlaySoundAt(SOUND_APPO_DAH_BUMP, &self->position.coordinates);
        }
    }
    if ((signed char)self->airborne != 0) {
        return;
    }
    if (((((uint16_t)(self->position.components.x.parts.units - 4864) < 1024) &&
          ((uint16_t)(self->position.components.z.parts.units + 768U) < 1104)) &&
         (SetGameFlag(self->variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED), self->variant != 0)) &&
        (i = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED), i == 0)) {
        SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
    }
}

/* 0x800F23C0 */
void AppoAndDah_FrontOfBase_ShootNearestEnemy(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    SceneObject *shot;
    int zOffset;
    EntityPosition *targetPosition;
    struct {
        int targetIndex;
        int distance;
        int heading;
    } target;
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = 0;
            self->animation = 11;
            ENTITY_START_PHASE(self, 1);
            data->hitHeading = 64;
            self->parts[2].display |= PART_HIDDEN;
            self->parts[6].display &= ~PART_HIDDEN;
            break;
        case 1:
            if (--data->hitHeading != 0 &&
                FindAppoAndDahNearestActor(self, &target.targetIndex, &target.distance, &target.heading) == 0) {
                TurnEntityToward((EntityBody *)self, target.heading, 256);
                if ((signed char)self->animationPose != 9) {
                    return;
                }
                if (self->variant == 0) {
                    PlaySoundAt(SOUND_APPO_SHOOT, &self->position.coordinates);
                } else {
                    PlaySoundAt(SOUND_DAH_SHOOT, &self->position.coordinates);
                }
                shot = CreateStageObject();
                if (shot == 0) {
                    return;
                }
                shot->flags = 1;
                shot->type = 0x15;
                shot->spawnFlags |= 2;
                shot->position = self->position;
                shot->position.components.y.parts.units -= 96;
                shot->position.components.x.parts.units -=
                    (g_sinTable64[(self->rotation.heading >> 6) & 0x3f] * 32) >> 12;
                zOffset = (g_cosTable64[(self->rotation.heading >> 6) & 0x3f] * 32) >> 12;
                *(uint32_t *)&shot->velocity = 0;
                targetPosition = &g_actors[target.targetIndex].position.coordinates;
                shot->velocity.z = -768;
                shot->position.components.z.parts.units -= zOffset;
                shot->rotation.pitch = GetPitchTo(&shot->position.coordinates, targetPosition) + 1920;
                shot->rotation.heading = self->rotation.heading;
                shot->rotation.roll = 0;
                shot->spawn.values.spawnValue = 100;
                shot->spawn.settings.spawnSetting3 = g_entityStats[self->type]->contactDamage;
                break;
            }
            self->animation = 12;
            self->phase = 2;
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->parts[2].display &= ~PART_HIDDEN;
                self->parts[6].display |= PART_HIDDEN;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F1E84 */
void AppoAndDah_FrontOfBase_RunBackAlongRoute(Actor *self)
{
    EntityPosition routePoint;
    int heading;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = 0;
            self->animation = 2;
            self->velocity.z = -512;

            /* The target fractions and Y are left unchanged. */
            routePoint.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            routePoint.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&routePoint, &self->position.coordinates);
            if (routePoint.x.parts.units > self->position.components.x.parts.units) {
                self->phase = 1;
            } else {
                self->phase = 2;
            }
            TurnEntityToward((EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            data->timer = 27;
            break;
        case 1:
            routePoint.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            routePoint.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&routePoint, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (--data->timer == 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) != 0) {
                    if (--data->routeData.frontOfBase.nextRoutePoint == 0) {
                        data->routeData.frontOfBase.nextRoutePoint = (NEXT_RANDOM2() & 3) + 1;
                    }
                    if (routePoint.x.parts.units <= self->position.components.x.parts.units) {
                        self->phase = 2;
                    } else {
                        self->phase = 1;
                    }
                    data->timer = 27;
                } else if (AppoAndDah_AdvanceQueuedMove(self) != 0) {
                    self->step = 6;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
        case 2:
            routePoint.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            routePoint.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&routePoint, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (--data->timer == 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) != 0) {
                    if (--data->routeData.frontOfBase.nextRoutePoint == 0) {
                        data->routeData.frontOfBase.nextRoutePoint = (NEXT_RANDOM2() & 3) + 1;
                    }
                    if (routePoint.x.parts.units > self->position.components.x.parts.units) {
                        self->phase = 1;
                    } else {
                        self->phase = 2;
                    }
                    data->timer = 27;
                } else if (AppoAndDah_AdvanceQueuedMove(self) != 0) {
                    self->step = 6;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
}

/* 0x800F185C */
void AppoAndDah_FrontOfBase_RunToNextRoutePoint(Actor *self)
{
    int nearestDistance;
    int nearestActor;
    EntityPosition goal;
    int heading;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = 0;
            self->animation = 2;
            self->velocity.z = -512;
            NEXT_RANDOM2();
            data->routeData.frontOfBase.nextRoutePoint =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.routePoint]
                    .next[g_randomSeed & g_appoAndDahEscortRoute[data->routeData.frontOfBase.routePoint].mask];
            /* The target fractions and Y are left unchanged. */
            goal.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            goal.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            if (goal.x.parts.units > self->position.components.x.parts.units) {
                self->phase = 1;
            } else {
                self->phase = 2;
            }
            TurnEntityToward((struct EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            break;
        case 1:
            goal.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            goal.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (goal.x.parts.units < self->position.components.x.parts.units) {
                AppoAndDah_AdvanceQueuedMove(self);
            }
            break;
        case 2:
            goal.x.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].x[self->variant];
            goal.z.parts.units =
                g_appoAndDahEscortRoute[data->routeData.frontOfBase.nextRoutePoint].z[self->variant];
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (goal.x.parts.units > self->position.components.x.parts.units) {
                AppoAndDah_AdvanceQueuedMove(self);
            }
            break;
    }
    if (FindAppoAndDahNearestActor(self, &nearestActor, &nearestDistance, &heading) == 0 && nearestDistance < 2048) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 3) == 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800F4100 */
void AppoAndDah_FrontOfBase_Carried(Actor *self)
{
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    int release;
    signed char shade;
    short laughTimer;
    LongVector throwVelocity;
    if (self->phase == 0) {
        data->routeData.frontOfBase.behavior = APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_BOUNCES;
        self->phase = 1;
        self->moveHeading = 1;
        if (self->life < 0) {
            self->animation = 4;
        } else {
            self->animation = 3;
        }
        shade = data->frontOfBaseData.frontOfBase.brightness;
        self->tint = shade | (shade << 5) | (shade << 10);
        data->timer = 0;
    }
    if (self->life >= 0) {
        laughTimer = data->timer;
        if (laughTimer == 0) {
            NEXT_RANDOM2();
            if ((g_randomSeed & 0xf) == 0) {
                if (self->variant == 0) {
                    PlaySoundAt(SOUND_APPO_LAUGH, &self->position.coordinates);
                } else {
                    PlaySoundAt(SOUND_DAH_LAUGH, &self->position.coordinates);
                }
                data->timer = 40;
            }
        } else {
            data->timer = laughTimer - 1;
        }
    }
    PlaceLiftedEntity((EntityBody *)self, 0, -24, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->routeData.frontOfBase.behavior &= ~APPO_AND_DAH_NO_HIT_SPHERE;
        self->moveHeading = 0;
        data->hitHeading = g_playerEntity.rotation.heading;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -896);
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->routeData.frontOfBase.behavior |= APPO_AND_DAH_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = -768;
            self->velocity.z = -64;
        }
        self->velocity.x = 0;
        self->acceleration.x = 0;
        self->acceleration.y = 64;
        self->rotation.heading = data->hitHeading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        if (self->life < 0) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            AppoAndDah_FrontOfBase_TumbleAfterThrow(self);
        } else {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            AppoAndDah_FrontOfBase_LandAfterThrow(self);
        }
    }
    if (self->life < 0) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 0x1f) == 0) {
            data->frontOfBaseData.frontOfBase.effectRequest = 3;
        }
    }
}

/* 0x800F3CBC */
void AppoAndDah_FrontOfBase_WalkToWaitingSpot(Actor *self)
{
    unsigned int variant;
    unsigned int animation;
    int isGameFlagSet;
    uint32_t goalIndex;
    int heading;
    int minX;
    int minZ;
    EntityPosition goal = {0}; /* original stack */
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);

    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_IGNORES_WALLS;
            variant = self->variant;
            self->flags |= ENTITY_VISIBLE;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->velocity.z = -128;
            SetGameFlag(variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
            if ((self->variant != 0) &&
                (isGameFlagSet = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED), isGameFlagSet == 0)) {
                SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            }
            animation = self->animation;
            self->phase = 1;
            if ((animation == 7) || (animation == 0xe)) {
                self->animation = 9;
                return;
            }
            if ((animation == 8) || (animation == 0xf)) {
                self->animation = 10;
                return;
            }
            if (animation == 2) {
                self->animation = 1;
                self->phase = 2;
                return;
            }
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 1;
                self->phase = 2;
                return;
            }
            break;
        case 2:
            goalIndex = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST) != self->variant;
            /* The target fractions and Y are left unchanged. */
            goal.x.parts.units = g_appoAndDahEscortRoute[12].x[goalIndex];
            goal.z.parts.units = g_appoAndDahEscortRoute[12].z[goalIndex];
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 256);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            minX = (uint16_t)goal.x.parts.units - 16;
            if ((uint16_t)(self->position.components.x.parts.units - minX) < 32) {
                minZ = (uint16_t)goal.z.parts.units - 16;
                if ((uint16_t)(self->position.components.z.parts.units - minZ) < 32) {
                    self->phase = 3;
                    return;
                }
            }
            break;
        case 3:
            self->step = 1;
            ENTITY_RESET_PHASE(self);
    }
}

#include "actor_animation_status.h"
#include "angles.h"
#include "boss_functions.h"
#include "boss_master_tables.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_model_parts.h"
#include "entity_shadows.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "math_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "sera_scene_fade_delays.h"
#include "sera_second_form.h"
#include "sera_second_form_calls.h"
#include "sera_second_form_collision.h"
#include "sera_second_form_variant2.h"
#include "sera_second_form_variant3.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_work_view.h"

void SeraSecondForm_ShakeCameraAndSpawnFloorExplosions(Actor *self);

/* 0x800E88AC */
void UpdateSeraSecondForm(Actor *self)
{
    SeraSecondFormData *data = (SeraSecondFormData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_seraSecondFormStates[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0 && (data->hitSpheresData.hitSpheres & SERA_DRAW_SHADOW) != 0) {
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
}

/* 0x800F8710 */
void ElysiumShuttle_StayTiltedUp(Actor *self)
{
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelVariant(self, &self->variant);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_elysiumShuttleCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->scale.z = 128;
        self->scale.y = 128;
        self->scale.x = 128;
        self->rotation.pitch = ANGLE_270;
        self->rotation.roll = 0;
        self->airborne = 1;
    }
}

/* 0x800E8D80 */
void SeraSecondForm_Defeated(Actor *self)
{
    switch (self->step) {
        case 0:
            self->animation = 0;
            self->animationPose = 0;
            PlaySoundAt(SOUND_SERA_DEFEATED, &self->position.coordinates);
            self->step++;
            break;
        case 1:
            if (self->animationFrame == 48) {
                SetGameFlag(FLAG_MOTHER_ZONE_SERA_SECOND_FORM_DEFEATED);
                self->step++;
                return;
            }
            break;
    }
}

/* 0x800EB180 */
void SeraSecondFormScene_StartFadeIn(Actor *self, SceneBobAndFadeData *data)
{
    self->flags |= ENTITY_VISIBLE;
    data->fadeTimer = 267;
}

/* 0x800EB3DC */
void SeraSecondFormScene_SpawnSparksAtSelf(Actor *self, EventScene *scene)
{
    Model *spawned;
    spawned = CreateStageModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x64;
        spawned->variant = 0;
        spawned->statsRow = 4;
        spawned->spawnFlags |= SPAWN_LATE_UPDATE;
        spawned->position.components.x.value = self->position.components.x.value;
        spawned->position.components.y.value = 0;
        spawned->position.components.z.value = self->position.components.z.value;
        spawned->spawn.settings.spawnSetting = 1;
        spawned->spawn.settings.spawnSetting2 = 0;
        spawned->spawn.settings.spawnSetting3 = 0x1f;
        spawned->spawn.settings.spawnSetting4 = 120;
    }
}

/* 0x800EB4DC */
void SeraSecondFormScene_SpawnSparksByTime(uint8_t *self, EventScene *scene)
{
    int cueTime;
    cueTime = scene->cueTime;
    if (cueTime < 100) {
        if ((g_frameCounter & 3) == 0) {
            SeraSecondFormScene_SpawnSparks((struct Actor *)self, scene);
        }
    } else if (cueTime < 170) {
        if ((g_frameCounter & 7) == 0) {
            SeraSecondFormScene_SpawnSparks((struct Actor *)self, scene);
        }
    } else if (cueTime < 350) {
        if ((g_frameCounter & 0xf) == 0) {
            SeraSecondFormScene_SpawnSparks((struct Actor *)self, scene);
        }
        if ((g_frameCounter & 7) == 0) {
            SeraSecondFormScene_SpawnSparksAtSelf((Actor *)self, scene);
        }
    } else if ((g_frameCounter & 0x1f) == 0) {
        SeraSecondFormScene_SpawnSparksAtSelf((Actor *)self, scene);
        SeraSecondFormScene_SpawnSparksAtFixedPoint((Actor *)self, scene);
    }
}

/* 0x800EA9E4 */
int SeraSecondForm_TakeDamage(Actor *self, SeraSecondFormData *hit)
{
    int damage;
    int result;
    uint16_t pendingDamage;
    damage = hit->hit.flags & HIT_DAMAGE;
    if ((hit->hit.flags & HIT_FROM_PLAYER) != 0 && damage != 0) {
        result = 1;
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (damage > 32) {
            hit->pendingDamage = damage - 32;
            damage = 32;
        }
        if (AddEntityLife(self, -damage) != 0)
            result = -1;
    } else {
        pendingDamage = hit->pendingDamage;
        if (pendingDamage != 0) {
            result = 1;
            if (pendingDamage > 32) {
                hit->pendingDamage = pendingDamage - 32;
                damage = 32;
            } else {
                damage = hit->pendingDamage;
                hit->pendingDamage = 0;
            }
            if (AddEntityLife(self, -damage) != 0)
                result = -1;
        } else {
            result = 0;
        }
    }
    return result;
}

/* 0x800E89D4 */
void SeraSecondForm_Init(Actor *self, SeraSecondFormData *data)
{
    int type;
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    type = self->type;
    self->position.components.y.value = -0x3c00000;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    stats = EntityStatsOf(type);
    life = (uint16_t)stats->life << 7;
    self->life = life;
    self->maxLife = life;
    self->collisionShape = &g_seraSecondFormCollisionShape;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->timer = 0;
    data->shotTimer = 0;
    data->attackCooldown = 0;
    data->unusedStartupWord = 0;
    data->hitSpheresData.hitSpheres = 0;
    ENTITY_SET_STATE(self, 1);
    ENTITY_RESET_PHASE(self);
    ShowTopLifeGauge((struct EntityBody *)self, 1, 7, 0xffffff);
}

/* 0x800EA19C */
void SeraSecondForm_SlamGround(Actor *self, SeraSecondFormData *data)
{
    int damageResult;
    switch (self->phase) {
        case 0:
            SeraSecondForm_TurnTowardPlayer(self, 64);
            self->animation = 12;
            self->animationPose = 0;
            PlaySoundAt(SOUND_SERA_SLAM_START, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            SeraSecondForm_ApproachHeight(self, -0x4000000, 512);
            if (self->animationFrame < 18) {
                SeraSecondForm_TurnTowardPlayer(self, 64);
                break;
            }
            self->phase++;
            break;
        case 2:
            if (self->animationFrame == 36) {
                SeraSecondForm_ShakeCameraAndSpawnFloorExplosions(self);
                PlaySoundAt(SOUND_SERA_GROUND_SLAM, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus == -1) {
                self->animation = 13;
                self->animationPose = 0;
                data->timer = 8;
                self->phase++;
            }
            break;
        case 4:
            data->timer--;
            if (data->timer != 0)
                break;
            self->animation = 14;
            self->animationPose = 0;
            self->phase++;
            break;
        case 5:
            SeraSecondForm_ApproachHeight(self, -0x3c00000, 512);
            if ((signed char)self->animationStatus == -1) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
    }
    damageResult = SeraSecondForm_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON;
}

/* 0x800E9484 */
void SeraSecondForm_ChargeAtPlayer(Actor *self, SeraSecondFormData *data)
{
    int damageResult;
    int distance;
    EntityPosition center;

    switch (self->phase) {
        case 0:
            self->animation = 25;
            self->animationPose = 0;
            PlaySoundAt(SOUND_SERA_CHARGE_START, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            SeraSecondForm_TurnTowardPlayer(self, 32);
            SeraSecondForm_ApproachHeight(self, -0x3400000, 512);
            if ((signed char)self->animationStatus == -1) {
                self->animation = 26;
                self->animationPose = 0;
                if (g_difficulty < 2) {
                    self->velocity.z = -768;
                } else if (g_difficulty < 3) {
                    self->velocity.z = -896;
                } else {
                    self->velocity.z = -1024;
                }
                data->timer = 192;
                self->phase++;
            }
            break;
        case 2:
            SeraSecondForm_TurnTowardPlayer(self, 32);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if ((int)distance < 256 || --data->timer == 0) {
                self->phase++;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            center.x.value = 0;
            center.y.value = 0;
            center.z.value = 0;
            distance = GetDistanceXZ(&self->position.coordinates, &center);
            if (3072 < (int)distance) {
                self->animation = 27;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 4:
            SeraSecondForm_TurnTowardPlayer(self, 128);
            SeraSecondForm_ApproachHeight(self, -0x3c00000, 256);
            if ((signed char)self->animationStatus == -1) {
                self->position.components.y.value = -0x3c00000;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    damageResult = SeraSecondForm_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON;
}

/* 0x800E9058 */
void SeraSecondForm_FlyAcrossArena(Actor *self, SeraSecondFormData *data)
{
    int damageResult;
    int distance;
    int from;
    int to;
    int centerHeading;
    int playerHeading;
    EntityPosition center;
    SeraSecondForm_TurnTowardPlayer(self, 48);
    switch (self->phase) {
        case 0:
            self->animation = 25;
            self->animationPose = 0;
            self->phase++;
            break;
        case 1:
            SeraSecondForm_ApproachHeight(self, -0x3400000, 512);
            if ((signed char)self->animationStatus == -1) {
                self->animation = 26;
                self->animationPose = 0;
                self->velocity.z = -768;
                data->timer = 128;
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            center.x.value = 0;
            center.y.value = 0;
            center.z.value = 0;
            distance = GetDistanceXZ(&self->position.coordinates, &center);
            if (distance >= 2048 && --data->timer != 0) {
                break;
            }
            centerHeading = GetHeadingTo(&self->position.coordinates, &center);
            playerHeading = GetHeadingTo(&self->position.coordinates, &g_player.position.coordinates);
            to = (short)playerHeading;
            from = (short)centerHeading;
            if (ABS(ShortestAngleDelta12(from, to)) < 320) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) != 0) {
                    self->animation = 27;
                    self->animationPose = 0;
                    self->phase++;
                    break;
                }
            }
            data->timer = 128;
            self->phase += 2;
            break;
        case 3:
            if ((signed char)self->animationStatus == -1) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if (distance < 512 || --data->timer == 0) {
                self->animation = 27;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 5:
            if ((signed char)self->animationStatus == -1) {
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
    }
    damageResult = SeraSecondForm_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON;
}

/* 0x800EB844 */
void SeraSecondForm_Variant3_DescendInScene(Actor *self, EventScene *scene)
{
    SeraSceneData *data;
    int attached;
    data = (SeraSceneData *)&self->data;
    if (self->step == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_seraSecondFormVariant3CollisionShape;
        ZeroWordRange(data, &self->data.words[7]);
        self->step = 1;
        self->phase = 0;
        self->subPhase = 0;
        self->animation = 49;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        data->animationFrame = 0;
        InitializeDualMotionTrack(data, g_seraSecondFormVariant3EyeAnimations, g_seraSecondFormVariant3MouthAnimations);
        HoldEyes(self, data, 5);
        HoldMouth(self, data, 0);
        data->startYData.startY = self->position.components.y.value;
        self->position.components.y.value = data->startYData.startY - 0x12c0000;
        data->shadowWidth = 0;
        data->shadowDepth = 512;
    }
    if (scene->cue == 0) {
        switch (scene->cueTime) {
            case 1:
                self->animation = 49;
                data->animationFrame = 0;
                self->position.components.y.value = data->startYData.startY - 0x12c0000;
                break;
            case 251:
                self->animation = 50;
                data->animationFrame = 0;
                self->subPhase = 1;
                HoldEyes(self, data, 5);
                HoldMouth(self, data, 0);
                break;
            case 401:
                self->animation = 51;
                data->animationFrame = 0;
                break;
            case 511:
                StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 1536, 48);
                StartVibration(0x401, 0x10430f8);
                break;
        }
        switch (self->subPhase) {
            case 0:
                break;
            case 1:
                self->acceleration.y = 1;
                self->subPhase = 2;
                break;
            case 2:
                if (128 <= self->velocity.y) {
                    self->acceleration.y = 0;
                }
                if (self->position.components.y.parts.units >= data->startYData.parts.units) {
                    StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 2048, 64);
                    StartVibration(0x401, 0x10450f8);
                    self->position.components.y.value = data->startYData.startY;
                    self->velocity.y = 0;
                    self->subPhase = 0;
                }
                break;
        }
        if (self->subPhase != 0) {
            self->velocity.y += self->acceleration.y;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            return;
        }
    } else {
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800E931C */
void SeraSecondForm_RetreatToEdge(Actor *self, SeraSecondFormData *data)
{
    int damageResult;
    int distanceFromCenter;
    EntityPosition center;

    SeraSecondForm_TurnTowardPlayer(self, 128);
    switch (self->phase) {
        case 0:
            self->animation = 28;
            self->animationPose = 0;
            self->phase++;
            break;
        case 1:
            if ((signed char)self->animationStatus == -1) {
                self->animation = 29;
                self->animationPose = 0;
                self->velocity.z = 1536;
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            center.x.value = 0;
            center.y.value = 0;
            center.z.value = 0;
            distanceFromCenter = GetDistanceXZ(&self->position.coordinates, &center);
            if (3072 < (int)distanceFromCenter) {
                self->animation = 30;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 3:
            SeraSecondForm_ApproachHeight(self, -0x3c00000, 256);
            if ((signed char)self->animationStatus == -1) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    damageResult = SeraSecondForm_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON;
}

/* 0x800E9EF8 */
void SeraSecondForm_FireChargedBeam(Actor *self, SeraSecondFormData *data)
{
    uint16_t heading;
    Model *model;
    int work;
    switch (self->phase) {
        case 0:
            self->animation = 18;
            self->animationPose = 0;
            PlaySoundAt(SOUND_SERA_CHARGED_BEAM_START, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if (*(signed char *)&self->animationStatus == -1) {
                work = 0;
                do {
                    model = CreateStageModel();
                    if (model != 0) {
                        model->flags = 1;
                        model->type = 0x60;
                        model->subtype = 0;
                        model->variant = (char)work;
                        model->spawnFlags |= 6;
                        model->spawn.owner = (EntityBody *)self;
                    }
                    work++;
                } while (work < 2);
                self->animation = 19;
                self->animationPose = 0;
                self->phase++;
                self->subPhase++;
            }
            break;
        case 2:
            if (*(signed char *)&self->animationStatus == -1) {
                self->turnSpeed = 0;
                self->animation = 20;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 3:
            if (self->subPhase == 2) {
                self->phase++;
            }
            break;
        case 4:
            if (self->subPhase == 3) {
                self->phase++;
            } else {
                heading = self->rotation.heading + self->turnSpeed & ANGLE_MASK;
                self->rotation.heading = heading;
                work = ShortestAngleDelta12(
                    (int)(GetHeadingTo(&self->position.coordinates, &g_player.position.coordinates)),
                    self->rotation.heading);
                if ((short)work != 0) {
                    if ((short)work > 0) {
                        self->turnSpeed += 2;
                        if (24 < self->turnSpeed) {
                            self->turnSpeed = 24;
                        }
                    } else {
                        self->turnSpeed -= 2;
                        if (self->turnSpeed < -24) {
                            self->turnSpeed = -24;
                        }
                    }
                }
            }
            break;
        case 5:
            if (self->subPhase == 4) {
                self->animation = 21;
                self->animationPose = 0;
                self->phase++;
                self->subPhase = 0;
            }
            break;
        case 6:
            if (*(signed char *)&self->animationStatus == -1) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    work = SeraSecondForm_TakeDamage(self, data);
    if (work != 0) {
        if (work < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON;
}

/* 0x800E9B34 */
void SeraSecondForm_FireLaserRing(Actor *self, SeraSecondFormData *data)
{
    short turnSpeed;
    Model *spawned;
    int value;
    int playerDistance;
    playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    turnSpeed = (short)(playerDistance * 3 >> 8);
    if (turnSpeed < 8) {
        turnSpeed = 8;
    }
    if (128 < turnSpeed) {
        turnSpeed = 128;
    }
    SeraSecondForm_TurnTowardPlayer(self, (int)turnSpeed);
    switch (self->phase) {
        case 0:
            self->animation = 9;
            self->animationPose = 0;
            PlaySoundAt(SOUND_SERA_LASER_RING_START, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            SeraSecondForm_ApproachHeight(self, -0x5000000, 1024);
            if (*(signed char *)&self->animationStatus == -1) {
                spawned = CreateStageModel();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 0x66;
                    spawned->subtype = 0;
                    spawned->variant = 0;
                    spawned->spawnFlags |= 6;
                    spawned->spawn.owner = (EntityBody *)self;
                    spawned->position.components.x.parts.units = 9;
                    spawned->position.components.y.parts.units = 192;
                    spawned->position.components.z.parts.units = 0;
                    spawned->rotation.pitch = ANGLE_270;
                    spawned->rotation.heading = 0;
                    spawned->rotation.roll = 0;
                }
                for (value = 0; value < 6; value++) {
                    spawned = CreateStageModel();
                    if (spawned != 0) {
                        spawned->flags = 1;
                        spawned->type = 0x66;
                        spawned->spawnFlags |= 6;
                        spawned->subtype = 0;
                        spawned->variant = 0;
                        spawned->spawn.owner = (EntityBody *)self;
                        spawned->position.components.x.parts.units = 9;
                        spawned->position.components.y.parts.units = 152;
                        spawned->position.components.z.parts.units = 200;
                        spawned->rotation.pitch = 2784;
                        spawned->rotation.heading = value * 682;
                        spawned->rotation.roll = 0;
                    }
                }
                value = 0;
                do {
                    spawned = CreateStageModel();
                    if (spawned != 0) {
                        spawned->flags = 1;
                        spawned->type = 0x66;
                        spawned->spawnFlags |= 6;
                        spawned->subtype = 0;
                        spawned->variant = 0;
                        spawned->spawn.owner = (EntityBody *)self;
                        spawned->position.components.x.parts.units = 8;
                        spawned->position.components.y.parts.units = 136;
                        spawned->position.components.z.parts.units = 352;
                        spawned->rotation.pitch = 2496;
                        spawned->rotation.heading = (short)(value << 9);
                        spawned->rotation.roll = 0;
                    }
                    value++;
                } while (value < 8);
                self->animation = 10;
                self->animationPose = 0;
                PlaySoundAt(SOUND_SERA_LASER_RING_FIRE, &self->position.coordinates);
                self->velocity.z = -320;
                data->timer = 384;
                data->shotTimer = 9;
                self->phase++;
                self->subPhase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            data->timer--;
            if (data->timer == 0) {
                data->timer = 8;
                self->subPhase = 0;
                self->phase++;
            } else {
                data->shotTimer--;
                if (data->shotTimer == 0) {
                    data->shotTimer = 6;
                    PlaySoundAt(SOUND_SERA_LASER_RING_PULSE, &self->position.coordinates);
                }
            }
            break;
        case 3:
            data->timer--;
            if (data->timer == 0) {
                self->animation = 11;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 4:
            SeraSecondForm_ApproachHeight(self, -0x3400000, 512);
            if (*(signed char *)&self->animationStatus == -1) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
    }
    value = SeraSecondForm_TakeDamage(self, data);
    if (value != 0) {
        if (value < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON;
}

/* 0x800EAE88 */
void SeraSecondFormScene_Run(Actor *self, EventScene *scene)
{
    uint8_t *track;
    int attached;
    uint32_t fadedOut;
    track = self->data.bytes;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_seraSecondFormSceneCollisionShape;
            ZeroWordRange(track, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 32;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            *(uint8_t *)&((SeraSceneData *)track)->animationFrame = 0;
            InitializeDualMotionTrack(track, g_seraSecondFormSceneEyeAnimations, g_seraSecondFormSceneMouthAnimations);
            HoldEyes(self, track, 2);
            HoldMouth(self, track, 0);
            self->step = 1;
        case 1:
            if (scene->cue == 1) {
                self->state = 2;
            }
            SeraSecondFormScene_SpawnSparksByTime((unsigned char *)self, scene);
            SeraSecondFormScene_StartFadeIn(self, (struct SceneBobAndFadeData *)track);
            SeraSecondFormScene_FadeInParts(self, (struct SceneBobAndFadeData *)track);
            return;
        case 2:
            switch (scene->cueTime) {
                case 10:
                    break;
                case 200:
                    self->animation = 33;
                    break;
            }
            SeraSecondFormScene_SpawnSparksByTime((unsigned char *)self, scene);
            if ((self->step != 0) &&
                (fadedOut = SeraSecondFormScene_FadeInParts(self, (struct SceneBobAndFadeData *)track),
                 fadedOut != 0)) {
                self->step = 0;
            }
            if (scene->cue == 2) {
                self->state = 3;
                return;
            }
            break;
        case 3:
            switch (scene->cueTime) {
                case 40:
                    SetEyeAnimation(track, 1, 0);
                    break;
                case 80:
                    SetEyeAnimation(track, 2, 0);
                    self->animation = 34;
                    break;
                case 130:
                    self->animation = 35;
                    break;
                case 132:
                    SetEyeAnimation(track, 3, 0);
                    SetMouthAnimation(track, 1, 0);
                    break;
                case 182:
                    SetMouthAnimation(track, 0, 0);
            }
            if ((scene->cueTime < 150) && ((g_frameCounter & 0xf) == 0)) {
                SeraSecondFormScene_SpawnSparksAtSelf(self, scene);
                SeraSecondFormScene_SpawnSparksAtFixedPoint(self, scene);
            }
            if (((self->animation == 35) && (202 < scene->cueTime)) &&
                (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0)) {
                self->animation = 0;
            }
    }
}

/* 0x800F860C */
void ElysiumShuttle_BobUntilTold(Actor *self)
{
    int attached;
    SceneBobAndFadeData *data = (SceneBobAndFadeData *)&self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelVariant(self, &self->variant);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_elysiumShuttleCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->airborne = 1;
            data->restY = self->position.components.y.value;
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                self->position.components.y.value =
                    data->restY + (short)rcossin_tbl[((*(uint32_t *)&data->bobAngle) * 0x20) & 0x1fe0] * 0x400;
                (*(uint32_t *)&data->bobAngle) = *(uint32_t *)data + 1;
                return;
            }
            ENTITY_START_STATE(self, 2);
            self->position.components.y.value = data->restY;
            (*(uint32_t *)&data->bobAngle) = 0;
            break;
        case 2:
        default:
            break;
    }
}

/* 0x800EA8A0 */
void SeraSecondForm_ApproachHeight(Actor *self, int targetHeight, int speed)
{
    int difference;
    /* Speed is in sixteenths of a world unit. */
    speed <<= 12;
    difference = self->position.coordinates.y.value - targetHeight;
    if (difference != 0) {
        if ((difference < 0 ? -difference : difference) < speed) {
            self->position.coordinates.y.value = targetHeight;
            return;
        }
        if (difference > 0) {
            self->position.coordinates.y.value -= speed;
            return;
        }
        self->position.coordinates.y.value += speed;
    }
}

/* 0x800EA918 */
void SeraSecondForm_TurnTowardPlayer(Actor *self, int maxTurn)
{
    int turn;
    uint32_t heading;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    /* ABS evaluates its argument twice, so the turn is read twice. */
    if (maxTurn > ABS(turn = ShortestAngleDelta12(heading, self->rotation.heading))) {
        self->rotation.heading = (short)heading;
        return;
    }
    if (0 < turn) {
        self->rotation.heading -= (short)maxTurn;
        return;
    }
    self->rotation.heading += (short)maxTurn;
}

/* 0x800F8464 */
void UpdateElysiumShuttle(Actor *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_elysiumShuttleKinds[(signed char)self->spawn.settings.spawnSetting](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800F852C */
void ElysiumShuttle_Bob(Actor *self)
{
    /* The bobbing counter keeps counting past one full turn; only the table index wraps. */
    SceneBobAndFadeData *data;
    int attached;
    data = (SceneBobAndFadeData *)&self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelVariant(self, &self->variant);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_elysiumShuttleCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->airborne = 1;
            (*(uint32_t *)&data->bobAngle) = 0;
            data->restY = self->position.components.y.value;
            break;
        case 1:
            self->position.components.y.value =
                (int)data->restY + (short)rcossin_tbl[((*(uint32_t *)&data->bobAngle) * 0x20) & 0x1fe0] * 0x400;
            (*(uint32_t *)&data->bobAngle) = *(uint32_t *)data + 1;
            break;
    }
}

/* 0x800EB6D8 */
void SeraSecondForm_Variant2_PlaceOnCircle(Actor *self)
{
    uint32_t angle;
    angle = (self->rotation.heading & ANGLE_MASK) * 2;
    self->position.components.x.value = *(rcossin_tbl + angle) * 0xc000;
    angle = (self->rotation.heading & ANGLE_MASK) * 2;
    self->position.components.z.value = *(rcossin_tbl + angle + 1) * 0xc000;
}

/* 0x800EB67C */
void SeraSecondForm_Variant2_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryMotionModeBits(self, 1, 0);
    ENTITY_SET_STATE(self, 1);
    ENTITY_RESET_PHASE(self);
}

/* 0x800EB5F4 */
void UpdateSeraSecondForm_Variant2(Actor *self)
{
    g_seraSecondFormVariant2States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (int)(signed char)self->animationPose);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800EBAFC */
void SeraSecondForm_Variant3_TalkInScene(Actor *self, EventScene *scene)
{
    SeraSceneData *track = (SeraSceneData *)&self->data;
    if (scene->cue == 1) {
        switch (scene->cueTime) {
            case 1:
                HoldEyes(self, track, 8);
                HoldMouth(self, track, 3);
                break;
            case 161:
                SetMouthAnimation(track, 0, 0);
                break;
            case 209:
                HoldMouth(self, track, 3);
                break;
            case 251:
                SetMouthAnimation(track, 0, 0);
                break;
            case 271:
                HoldMouth(self, track, 3);
                break;
            case 291:
                SetMouthAnimation(track, 0, 0);
                break;
            case 331:
                HoldMouth(self, track, 3);
                break;
            case 381:
                SetEyeAnimation(track, 1, 0);
                break;
            case 411:
                SetMouthAnimation(track, 0, 0);
                break;
            case 471:
                HoldMouth(self, track, 3);
                break;
            case 511:
                SetMouthAnimation(track, 0, 0);
                break;
            case 591:
                HoldMouth(self, track, 3);
                break;
            case 631:
                SetMouthAnimation(track, 0, 0);
                break;
            case 691:
                HoldMouth(self, track, 3);
                break;
            case 761:
                SetMouthAnimation(track, 0, 0);
                break;
            case 771:
                HoldMouth(self, track, 3);
                break;
            case 821:
                SetMouthAnimation(track, 0, 0);
                break;
            case 861:
                HoldMouth(self, track, 3);
                break;
            case 911:
                SetMouthAnimation(track, 0, 0);
                break;
            case 981:
                HoldMouth(self, track, 3);
                break;
            case 1021:
                SetMouthAnimation(track, 0, 0);
                break;
            case 1051:
                HoldMouth(self, track, 3);
                break;
            case 1249:
                SetMouthAnimation(track, 0, 0);
                break;
            case 1261:
                HoldMouth(self, track, 3);
                break;
            case 1301:
                SetMouthAnimation(track, 0, 0);
                break;
            case 1313:
                HoldMouth(self, track, 3);
                break;
            case 1391:
                SetMouthAnimation(track, 0, 0);
                break;
            case 1411:
                HoldMouth(self, track, 3);
                break;
            case 1451:
                SetMouthAnimation(track, 0, 0);
                break;
            case 1491:
                HoldMouth(self, track, 3);
                break;
            case 1501:
                self->animation = 52;
                track->animationFrame = 0;
                SetEyeAnimation(track, 2, 0);
                break;
        }
    } else {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800EB734 */
void UpdateSeraSecondForm_Variant3(Actor *self)
{
    SeraSceneData *data = (SeraSceneData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_seraSecondFormVariant3States[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &data->face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
            return;
        }
        if ((data->flags & 9) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800EB19C */
uint32_t SeraSecondFormScene_FadeInParts(Actor *self, SceneBobAndFadeData *data)
{
    int partDelay;
    PartPosition *part;
    short *nextDelay;
    uint32_t partIndex;
    uint32_t brightness;
    int fadeTimer;
    fadeTimer = (int)data->fadeTimer;
    nextDelay = (short *)&g_seraSecondFormScenePartFadeDelays;
    self->tint = 0;
    partIndex = 15;
    do {
        partDelay = *nextDelay;
        nextDelay++;
        part = GetModelPartPosition(self, 15 - partIndex);
        if (fadeTimer <= partDelay) {
            brightness = partDelay - fadeTimer;
            if (16 < (int)brightness) {
                brightness = 16;
            }
            part->blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            part->blend = 0;
        }
    } while (partIndex-- > 0);
    fadeTimer--;
    if (fadeTimer < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    data->fadeTimer = (short)fadeTimer;
    return 0;
}

/* 0x800EB45C */
void SeraSecondFormScene_SpawnSparksAtFixedPoint(Actor *self, EventScene *scene)
{
    Model *spawned;
    spawned = CreateStageModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x64;
        spawned->spawnFlags |= SPAWN_LATE_UPDATE;
        spawned->variant = 0;
        spawned->statsRow = 4;
        spawned->position.components.x.parts.units = -120;
        spawned->position.components.y.parts.units = -1024;
        spawned->position.components.z.parts.units = -1150;
        spawned->spawn.settings.spawnSetting = 1;
        spawned->spawn.settings.spawnSetting2 = 0;
        spawned->spawn.settings.spawnSetting3 = 0x1f;
        spawned->spawn.settings.spawnSetting4 = 60;
    }
}

CollisionShape g_elysiumShuttleCollisionShape = { -384, 384, -1024, 1024, -384, 384 };

CollisionShape g_seraSecondFormCollisionShape = { -64, 64, -32, 128, -64, 64 };

CollisionShape g_seraSecondFormSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x80101198 */
void (*g_seraSecondFormVariant2States[2])(Actor *self) = { SeraSecondForm_Variant2_Init,
                                                           SeraSecondForm_Variant2_PlaceOnCircle };

CollisionShape g_seraSecondFormVariant3CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x801011B8 */
FaceStep g_seraSecondFormVariant3EyeAnimation0[3] = {
    { 7, 4, 0, 0 },
    { 6, 4, 0, 0 },
    { 5, 1, 1, 0 },
};

/* 0x801011C4 */
FaceStep g_seraSecondFormVariant3EyeAnimation1[3] = {
    { 7, 4, 0, 0 },
    { 6, 4, 0, 0 },
    { 8, 1, 1, 0 },
};

/* 0x801011D0 */
FaceStep g_seraSecondFormVariant3EyeAnimation2[2] = {
    { 6, 4, 0, 0 },
    { 7, 1, 1, 0 },
};

/* 0x801011E4 */
FaceStep g_seraSecondFormVariant3MouthAnimation0[8] = {
    { 5, 4, 0, 0 }, { 3, 4, 0, 0 }, { 4, 4, 0, 0 }, { 3, 4, 0, 0 },
    { 5, 4, 0, 0 }, { 4, 4, 0, 0 }, { 5, 4, 0, 0 }, { 3, 4, 2, 0 },
};

/* 0x80101204 */
FaceStep g_seraSecondFormVariant3MouthAnimation1[8] = {
    { 2, 4, 0, 0 }, { 0, 4, 0, 0 }, { 1, 4, 0, 0 }, { 0, 4, 0, 0 },
    { 2, 4, 0, 0 }, { 1, 4, 0, 0 }, { 2, 4, 0, 0 }, { 0, 4, 2, 0 },
};

/* 0x800EA6B8 */
void SeraSecondForm_SummonElectricBalls(Actor *self, SeraSecondFormData *arg)
{
    SeraSecondFormData *data = arg;
    Model *spawnedModel;
    SceneObject *spawnedObject;
    int value;

    switch (self->phase) {
        case 0:
            self->animation = 22;
            self->animationPose = 0;
            PlaySoundAt(SOUND_SERA_ELECTRIC_BALLS_START, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if ((signed char)self->animationFrame == 2) {
                value = 0;
                do {
                    spawnedModel = CreateStageModel();
                    if (spawnedModel != 0) {
                        spawnedModel->flags = 1;
                        spawnedModel->type = 0x5b;
                        spawnedModel->subtype = 0;
                        spawnedModel->variant = (char)value;
                        spawnedModel->spawn.owner = (EntityBody *)self;
                        spawnedModel->spawnFlags |= 6;
                    }
                    value++;
                } while (value < 2);
                self->phase++;
                self->subPhase++;
            }
            break;
        case 2:
            if (*(signed char *)&self->animationStatus == -1) {
                spawnedObject = CreateStageObject();
                if (spawnedObject != 0) {
                    spawnedObject->flags = 1;
                    spawnedObject->type = 0x33;
                    spawnedObject->subtype = 0;
                    spawnedObject->variant = 0;
                    spawnedObject->spawn.owner = (EntityBody *)self;
                    spawnedObject->spawnFlags |= 2;
                }
                self->animation = 23;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 3:
            if (*(signed char *)&self->animationStatus == -1) {
                data->attackCooldown = 384;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    value = SeraSecondForm_TakeDamage(self, data);
    if (value != 0) {
        if (value < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= (SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
}

/* 0x800E8AB0 */
void SeraSecondForm_Fight(Actor *self, SeraSecondFormData *data)
{
    EntityStats *stats;
    int kind; /* Holds the hit kind, then the loop count. */
    int part;
    PartPosition *spherePosition;
    PartPosition *nextPartPosition;
    PaddedShortVector partPoint;
    PaddedShortVector spherePoint;

    data->hitSpheresData.hitSpheres = 0;
    if (data->attackCooldown != 0) {
        data->attackCooldown--;
    }
    g_seraSecondFormFightSteps[self->step](self, data);
    if ((self->flags & ENTITY_VISIBLE) != 0 && (data->hitSpheresData.hitSpheres & SERA_HIT_SPHERES_ON) != 0) {
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        kind = HIT_TOUCH;
        if (self->life >= 0) {
            kind = HIT_BODY;
        }
        stats = g_entityStats[self->type];
        spherePosition = GetModelPartPosition(self, 0);
        AddHitSphere(&spherePosition->x, &data->hit,
                     (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x2c,
                     kind | stats->contactDamage);
        partPoint.x = 0;
        partPoint.y = 288;
        partPoint.z = 0;
        TransformPointByModelPart(self, 7, &partPoint, &spherePoint);
        AddHitSphere(&spherePoint.x, &data->hit,
                     (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9 | 0x38,
                     kind | stats->contactDamage);
        spherePosition = GetModelPartPosition(self, 8);
        AddHitSphere(&spherePosition->x, &data->hit,
                     (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9 | 0x50,
                     kind | stats->contactDamage);
        for (kind = 0; kind < 2; kind++) {
            part = kind * 3 + 3;
            spherePosition = GetModelPartPosition(self, part - 1);
            nextPartPosition = GetModelPartPosition(self, part);
            AddHitCapsule(&spherePosition->x, 10, &nextPartPosition->x, 40, &data->hit,
                          (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x402000) | stats->hitStrength << 9,
                          stats->contactDamage | (HIT_NO_DAMAGE_FROM_PLAYER_ATTACKS | HIT_ARMOR));
            partPoint.x = 0;
            partPoint.y = 256;
            partPoint.z = 0;
            TransformPointByModelPart(self, part, &partPoint, &spherePoint);
            AddHitSphere(&spherePoint.x, &data->hit,
                         (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9 |
                             0x30,
                         stats->contactDamage | (HIT_NO_DAMAGE_FROM_PLAYER_ATTACKS | HIT_ARMOR));
        }
    }
}

/* 0x800EA35C */
void SeraSecondForm_DropBombsOnPlayer(Actor *self, SeraSecondFormData *data)
{
    Actor *dropped;
    int damageResult;

    switch (self->phase) {
        case 0:
            self->animation = 15;
            self->animationPose = 0;
            PlaySoundAt(SOUND_SERA_BOMB_ATTACK_START, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                self->animation = 16;
                self->animationPose = 0;
                data->timer = 16;
                data->shotTimer = (NEXT_RANDOM2() & 0xf) + 16;
                self->phase++;
                self->subPhase++;
            }
            break;
        case 2:
            if (--data->shotTimer == 0) {
                dropped = CreateActor();
                if (dropped != 0) {
                    dropped->flags = 7;
                    dropped->type = 0x86;
                    dropped->subtype = 0;
                    dropped->variant = 0;
                    dropped->spawnFlags |= 2;
                    dropped->position.components.x.value =
                        g_player.position.components.x.value + (((NEXT_RANDOM2() & 0x1ff) - 256) << 16);
                    dropped->position.components.z.value =
                        g_player.position.components.z.value + (((NEXT_RANDOM2() & 0x1ff) - 256) << 16);
                    if (g_gameplayState.difficulty < 2) {
                        dropped->position.components.y.value = -0x40000000;
                    } else if (g_gameplayState.difficulty < 3) {
                        dropped->position.components.y.value = -0x30000000;
                    } else {
                        dropped->position.components.y.value = -0x20000000;
                    }
                    dropped->spawn.owner = (EntityBody *)self;
                }
                if (--data->timer != 0) {
                    if (g_gameplayState.difficulty < 2) {
                        data->shotTimer = (NEXT_RANDOM2() & 0xf) + 16;
                    } else if (g_gameplayState.difficulty < 3) {
                        data->shotTimer = (NEXT_RANDOM2() & 0xf) + 8;
                    } else {
                        data->shotTimer = (NEXT_RANDOM2() & 7) + 8;
                    }
                } else {
                    data->timer = 64;
                    self->phase++;
                }
            }
            break;
        case 3:
            if (--data->timer == 0) {
                self->animation = 17;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    damageResult = SeraSecondForm_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= (SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON);
}

extern ActorSceneFunc g_seraSecondFormCutsceneActors[];

/* 0x800EAC98 */
void UpdateSeraSecondForm_Variant1(Actor *self)
{
    uint16_t floorHeight;
    ShortVector shadowCenter;

    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_seraSecondFormCutsceneActors[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if ((self->velocity.x != 0) || (self->velocity.z != 0)) {
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & 4) != 0) {
            floorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = floorHeight;
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags &
                 (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & 2) != 0) {
            shadowCenter.x =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowX;
            shadowCenter.y =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowY;
            shadowCenter.z =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowZ;
            AddShadowAt((struct EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        motion->shadowXData.shadow.shadowSize);
        }
    }
}

/* 0x800EB310 */
void SeraSecondFormScene_SpawnSparks(Actor *self, EventScene *scene)
{
    uint32_t selfX;
    Model *spawned;
    int cueStep;
    int cueTime;
    spawned = CreateStageModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x64;
        spawned->spawnFlags |= SPAWN_LATE_UPDATE;
        cueTime = scene->cueTime;
        spawned->statsRow = 1;
        spawned->variant = (uint8_t)(cueTime >> 4) & 3;
        selfX = self->position.components.x.value;
        spawned->position.components.y.value = 0;
        spawned->position.components.x.value = selfX;
        spawned->position.components.z.value = self->position.components.z.value;
        spawned->spawn.settings.spawnSetting = 30 - (char)(scene->cueTime >> 4);
        cueStep = scene->cueTime >> 4;
        spawned->spawn.settings.spawnSetting3 = 0x3f;
        spawned->spawn.settings.spawnSetting4 = 100;
        spawned->spawn.settings.spawnSetting2 = (char)(cueStep % 3);
    }
}

/* 0x800E8E04 */
void SeraSecondForm_ChooseAttack(Actor *self, SeraSecondFormData *data)
{
    int damageResult;
    SeraSecondForm_TurnTowardPlayer(self, 32);
    switch (self->phase) {
        case 0:
            self->animation = 0;
            self->animationPose = 0;
            self->phase++;
            break;
        case 1:
            if (self->animationFrame == 0) {
                self->phase++;
            }
            break;
        case 2:
            if (self->rotation.heading == GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates)) {
                self->phase++;
            }
            break;
        case 3:
            if (self->life < (short)(*(short *)&self->maxLife >> 1) && data->attackCooldown == 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            } else {
                if (GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 3072 &&
                    data->attackCooldown == 0 && (NEXT_RANDOM2() & 3) == 0) {
                    self->step = (NEXT_RANDOM2() & 1) + 4;
                } else {
                    switch (NEXT_RANDOM2() & 7) {
                        case 0:
                        case 4:
                            self->step = 7;
                            break;
                        case 1:
                            self->step = 3;
                            break;
                        case 2:
                        case 3:
                        case 6:
                            self->step = 1;
                            break;
                        case 5:
                            if (self->life < (short)(*(short *)&self->maxLife >> 1)) {
                                self->step = 9;
                            } else {
                                self->step = 3;
                            }
                            break;
                        case 7:
                            self->step = 9;
                            break;
                    }
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    damageResult = SeraSecondForm_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW;
            return;
        }
    }
    data->hitSpheresData.hitSpheres |= SERA_DRAW_SHADOW | SERA_HIT_SPHERES_ON;
}

/* 0x800EAABC */
void SeraSecondForm_ShakeCameraAndSpawnFloorExplosions(Actor *self)
{
    int i;
    int part;
    int j;
    int heading;
    SceneObject *spawned;
    PartPosition *partPosition;
    StartCameraShakeAt(8192, 256, 256, 8192, &self->position.coordinates);
    StartVibrationFromPoint(0x401, 0x10220e0, 256, 8192, &self->position.coordinates);
    for (i = 0; i < 2; i++) {
        part = (i + 1) * 3;
        if (FindFloorHeightAt(&self->position.coordinates, &g_seraSecondFormFloorTestShape, 0,
                              GetEntityCollisionGroup(self->index)) > 0) {
            spawned = CreateStageObject();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 3;
                spawned->variant = 0x84;
                spawned->spawnFlags |= 2;
                spawned->spawn.settings.spawnSetting = 0;
                spawned->spawn.settings.spawnSetting2 = 0;
                partPosition = GetModelPartPosition(self, part);
                spawned->position.components.x.value = partPosition->x * 0x10000;
                spawned->position.components.y.value = 0;
                spawned->position.components.z.value = partPosition->z * 0x10000;
            }
            NEXT_RANDOM2();
            heading = (g_randomSeed & 0x3f) - 32;
            for (j = 0; j < 3; j++) {
                spawned = CreateStageObject();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 0x32;
                    spawned->variant = i << 4 | j;
                    spawned->spawnFlags |= 2;
                    spawned->position = self->position;
                    spawned->rotation.heading = heading;
                    spawned->spawn.owner = (EntityBody *)self;
                }
            }
        }
    }
}

CollisionShape g_seraSecondFormFloorTestShape = { -32, 32, -224, 0, -32, 32 };

/* 0x800E96A8 */
void SeraSecondForm_CircleWithAfterimages(Actor *self, SeraSecondFormData *data)
{
    int reversed;
    int i;
    Actor *afterimage;
    EntityPosition center;
    reversed = self->step != 4;
    switch (self->phase) {
        case 0:
            center.x.value = 0;
            center.y.value = 0;
            center.z.value = 0;
            self->animation = reversed * 4 + 1;
            self->animationPose = 0;
            self->rotation.heading = GetHeadingTo(&center, &self->position.coordinates);
            self->turnSpeed = 0;
            for (i = 0; i < 3; i++) {
                afterimage = CreateActor();
                if (afterimage != 0) {
                    afterimage->flags = 7;
                    afterimage->type = 0x83;
                    afterimage->subtype = 2;
                    afterimage->variant = (reversed << 4) | (4 - i);
                    afterimage->spawnFlags |= 2;
                    afterimage->position.coordinates = self->position.coordinates;
                    COPY_FACING(afterimage->rotation, self->rotation);
                    afterimage->animation = self->animation;
                    afterimage->animationPose = self->animationPose;
                    data->afterimages[i] = (uint8_t *)afterimage;
                }
            }
            PlaySoundAt(0x2cf, &self->position.coordinates);
            SetPrimaryMotionModeBits(self, 1, 0);
            self->phase++;
            break;
        case 1:
            self->turnSpeed += 28;
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                self->animation = reversed * 4 + 2;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 2:
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                self->animation = 3;
                self->animationPose = 0;
                data->timer = (NEXT_RANDOM2() & 0xf) + 32;
                self->phase++;
            }
            if ((ABS(self->rotation.heading - g_player.rotation.heading - ANGLE_180) & ANGLE_MASK) < self->turnSpeed) {
                PlaySoundAt(0x2cf, &self->position.coordinates);
            }
            break;
        case 3:
            if (--data->timer == 0) {
                self->animation = reversed * 4 + 4;
                self->animationPose = 0;
                self->phase++;
            }
            if ((ABS(self->rotation.heading - g_player.rotation.heading - ANGLE_180) & ANGLE_MASK) < self->turnSpeed) {
                PlaySoundAt(0x2cf, &self->position.coordinates);
            }
            break;
        case 4:
            self->turnSpeed -= 24;
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                data->timer = 3;
                self->phase++;
            }
            if ((ABS(self->rotation.heading - g_player.rotation.heading - ANGLE_180) & ANGLE_MASK) < self->turnSpeed) {
                PlaySoundAt(0x2cf, &self->position.coordinates);
            }
            break;
        case 5:
            if (--data->timer == 0) {
                SetPrimaryMotionModeBits(self, 0, 0);
                for (i = 0; i < 3; i++) {
                    RemoveActor(data->afterimages[i]);
                }
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    for (i = 2; i > 0; i--) {
        ((Actor *)data->afterimages[i])->rotation.heading = ((Actor *)data->afterimages[i - 1])->rotation.heading;
        ((Actor *)data->afterimages[i])->animation = ((Actor *)data->afterimages[i - 1])->animation;
        ((Actor *)data->afterimages[i])->animationPose = ((Actor *)data->afterimages[i - 1])->animationPose;
    }
    ((Actor *)data->afterimages[0])->rotation.heading = self->rotation.heading;
    ((Actor *)data->afterimages[0])->animation = self->animation;
    ((Actor *)data->afterimages[0])->animationPose = self->animationPose;
    if (reversed) {
        self->rotation.heading = (self->rotation.heading + self->turnSpeed) & ANGLE_MASK;
    } else {
        self->rotation.heading = (self->rotation.heading - self->turnSpeed) & ANGLE_MASK;
    }
    self->position.components.x.value = rcossin_tbl[(self->rotation.heading & ANGLE_MASK) * 2] * 0xc000;
    self->position.components.z.value = *(rcossin_tbl + (self->rotation.heading & ANGLE_MASK) * 2 + 1) * 0xc000;
}

/* 0x800EB28C */
void SeraSecondFormScene_SpawnSparksAboveSelf(EntityBody *self)
{
    Model *spawned;
    uint16_t x;
    uint16_t z;

    spawned = CreateStageModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x64;
        spawned->variant = 4;
        spawned->spawnFlags |= SPAWN_LATE_UPDATE;
        spawned->statsRow = 2;
        x = self->position.components.x.parts.units;
        spawned->position.components.y.parts.units = -100;
        spawned->position.components.x.parts.units = x;
        z = self->position.components.z.parts.units;
        spawned->spawn.settings.spawnSetting = 0;
        spawned->spawn.settings.spawnSetting2 = 0;
        spawned->spawn.settings.spawnSetting3 = 31;
        spawned->spawn.settings.spawnSetting4 = 0;
        spawned->position.components.z.parts.units = z;
    }
}

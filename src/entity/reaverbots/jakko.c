#include "ps1_libgte.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "jakko.h"
#include "jakko_hover_tables.h"
#include "libgte.h"
#include "life_and_energy.h"
#include "main_flow_functions.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"
#include "zimmerman_variant1_steps.h"
#include "entity_stats.h"
#include "player.h"
#include "gameplay_state.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "position_math_functions.h"
#include "jakko_step_tables.h"
uint32_t Jakko_MoveAndBounceOffWalls();


typedef union JakkoRotationMatrix {
    MATRIX matrix;
    uint32_t words[8];
} JakkoRotationMatrix;

/* 0x800E8D98 */
void Jakko_MoveUntilAnimationEnds(Actor *self)
{
    int collision;
    JakkoData *data = JAKKO_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 2;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 64000;
        data->moveFlags = 0;
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        ENTITY_START_STATE(self, 5);
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
#if MML2_REGION_JP
    Jakko_ClampAboveFloor(self, 180);
#endif
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if (collision != 0) {
            if (collision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            ENTITY_START_STATE(self, 5);
        }
    }
#if !MML2_REGION_JP
    Jakko_ClampAboveFloor(self, 180);
#endif
}

/* 0x800E892C */
void Jakko_MandaRuins_TurnTowardPlayer(Actor *self)
{
    uint32_t playerHeading;
    int playerDistance;
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    switch (self->phase) {
        case 0:
            data->mode = 0;
            self->animation = 3;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            data->hoverTimeData.hoverTime = 60;
            ENTITY_START_PHASE(self, 3);
        case 3:
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, (uint32_t)playerHeading, 32);
            data->hoverTimeData.hoverTime--;
            if (data->hoverTimeData.hoverTime == 0) {
                playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
                if (playerDistance < JAKKO_MANDA_ATTACK_RANGE((signed char)self->spawn.settings.spawnSetting3)) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                } else {
                    ENTITY_START_PHASE(self, 4);
                }
            }
            if ((uint8_t)data->damageResult != 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 4:
            self->animation = 1;
            data->shotTimer = 60;
            ENTITY_START_PHASE(self, 5);
            break;
        case 5:
            if ((signed char)self->animationEvents == 0)
                break;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
    data->savedPitch = self->rotation.pitch;
    data->savedHeading = self->rotation.heading;
}

/* 0x800E87A8 */
void Jakko_ShootAtPlayer(Actor *self)
{
    JakkoData *data = (JakkoData *)&self->data;
    SceneObject *shot;
    uint32_t pitch;
    uint32_t playerHeading;
    EntityPosition aimPoint;
    EntityStats **stats;
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            playerHeading =
                GetHeadingTo(&PLAYER_DATA(&g_player)->player.position.coordinates, &self->position.coordinates);
            self->moveHeading = (short)playerHeading;
            self->animation = 3;
            data->moveFlags = 2;
        case 1:
            TurnEntityToward((struct EntityBody *)self, (int)self->moveHeading, 64);
            self->position.components.y.parts.units -= 4;
            if ((signed char)self->animationStatus != 0) {
                ENTITY_START_PHASE(self, 2);
                self->animation = 0;
            }
            break;
        case 2:
            ENTITY_START_PHASE(self, 3);
            shot = CreateStageObject();
            if (shot != 0) {
                shot->spawnFlags |= 2;
                shot->flags = 1;
                shot->type = 0;
                shot->position = self->position;
                *(uint32_t *)&shot->velocity = 0;
                shot->velocity.z = -768;
                aimPoint = PLAYER_DATA(&g_player)->player.position.coordinates;
                aimPoint.y.parts.units -= 100;
                pitch = GetPitchTo(&self->position.coordinates, &aimPoint);
                shot->rotation.pitch = (short)pitch + ANGLE_180;
                playerHeading = (uint16_t)self->moveHeading;
                shot->spawn.values.spawnValue = 0x96;
                stats = g_entityStats;
                shot->rotation.roll = 0;
                shot->rotation.heading = playerHeading;
                shot->spawn.settings.spawnSetting3 = stats[self->type][self->statsRow * 3 + self->variant].attackDamage;
            }
            self->animation = 1;
        case 3:
            if ((signed char)self->animationEvents != 0) {
                data->shotCooldown = 120;
                self->animation = 2;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    g_attackClaimFlagsStorage.frames.current |= 1;
}

/* 0x800E7E10 */
void Jakko_SwoopIn(Actor *self)
{
    JakkoData *data = JAKKO_DATA(self);
    Player *player = &g_player;
    if ((short)player->rotation.pitch <= 0) {
        self->rotation.heading = player->rotation.heading;
        ReduceMagnitudeByStep(&data->circleDistance, &data->circleHeight, 8, 2);
        TransformPlayerRelativePoint(self, data->circleHeading, data->circleDistance, data->circleHeight);
        if ((self->engineFlags & ENGINE_OUT_OF_VIEW) == 0) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            return;
        }
    } else {
        self->rotation.heading = player->rotation.heading - player->rotationOffset.heading;
        data->circleHeading -= 8;
        ReduceMagnitudeByStep(&data->circleDistance, &data->circleHeight, 8, 0);
        TransformPlayerRelativePoint(self, data->circleHeading, data->circleDistance, data->circleHeight);
        if ((self->engineFlags & ENGINE_OUT_OF_VIEW) == 0) {
            ENTITY_START_STATE(self, 2);
        }
    }
}

/* 0x800E90C0 */
void Jakko_SinkIntoGround(Actor *self)
{
    int floorHeight;
    int zone;
    EntityPosition *selfPosition;
    JakkoData *data = (JakkoData *)&self->data;
    switch (self->step) {
        case 0:
            self->step = 1;
            data->extra.timer = 0;
            self->moveHeading = 0;
            self->velocity.x = 0;
            self->velocity.z = 0;
            self->animation = 3;
            data->moveFlags = 0;
        case 1:
            self->velocity.y = -(g_cosTable64[data->extra.timer++ >> 1] * 256) >> 12;
            if ((signed char)self->animationStatus != 0) {
                self->step = 2;
                self->animation = 1;
                data->extra.timer = 0;
            }
            break;
        case 2:
            self->velocity.y = g_sinTable64[data->extra.timer++ >> 1] * 0x400 >> 12;
            if ((signed char)self->animationStatus != 0) {
                self->step = 3;
            }
            break;
        case 3:
            data->extra.timer++;
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (self->step < 3 && TestEntityMapCollision(self) < 0 &&
        MoveEntityWithMapCollision((struct EntityBody *)self) < 0) {
        self->position.coordinates = self->previousPosition;
    }
    floorHeight = GetEntityFloorHeight(self);
    if (floorHeight < self->position.components.y.parts.units && (data->extra.timer & 3) == 0) {
        selfPosition = &self->position.coordinates;
        zone = GetMapCellZone(selfPosition);
        SpawnSmokePuffVariant5At(self->position.components.x.parts.units, floorHeight,
                                 self->position.components.z.parts.units, zone);
        SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                              self->position.components.z.parts.units, zone);
        SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                              self->position.components.z.parts.units, zone);
        if (self->moveHeading == 0) {
            PlaySoundAt(SOUND_SINK_INTO_GROUND, selfPosition);
            self->moveHeading = 1;
        }
    }
    if (floorHeight + 300 < self->position.components.y.parts.units) {
        RemoveActor(self);
    }
}

/* 0x800E8228 */
void Jakko_MandaRuins_Init(Actor *self)
{
    uint32_t result;
    int life;
    JakkoMandaRuinsData *data = (JakkoMandaRuinsData *)&self->data;
    result = AttachEntityModelVariant(self, &g_jakkoModelVariants[self->statsRow]);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 0;
    life = (uint16_t)g_entityStats[self->type][self->statsRow * 3 + 2].life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_jakkoMandaRuinsCollisionShape;
    self->extraCollisionShapes = g_jakkoMandaRuinsExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->homeX = self->position.components.x.parts.units;
    data->homeY = self->position.components.y.parts.units;
    data->homeZ = self->position.components.z.parts.units;
    self->headPitchData.speedLimit = -(rsin(64) * 128 / rsin(992)) * 16;
    ENTITY_START_STATE(self, 2);
    switch (self->variant) {
        case 0:
            break;
        case 1:
            data->homeY =
                ((int16_t)(self->spawn.settings.spawnSetting3 * 256) >> 1) + self->position.components.y.parts.units;
            ENTITY_START_STATE(self, 1);
            break;
    }
}

/* 0x800E8E68 */
void Jakko_RunDefeatSequence(Actor *self)
{
    Model *spawned;
    JakkoRotationMatrix rotation;
    VECTOR velocity;
    VECTOR rotatedVelocity;
    JakkoData *data = (JakkoData *)&self->data;
    switch (self->step) {
        case 0:
            data->moveFlags = 0;
            self->animation = 4;
            rotation.words[0] = 4096;
            rotation.words[1] = 0;
            rotation.words[2] = 4096;
            rotation.words[3] = 0;
            rotation.words[4] = 4096;
            rotation.matrix.translation[0] = 0;
            rotation.matrix.translation[1] = 0;
            rotation.matrix.translation[2] = 0;
            RotMatrixX((int)self->rotation.pitch, &rotation.matrix);
            velocity.x = 0;
            velocity.y = 0;
            velocity.z = (int)self->velocity.z;
            ApplyMatrixLV(&rotation.matrix, &velocity, &rotatedVelocity);
            self->rotation.pitch = 0;
            self->velocity.y = -256;
            self->velocity.z = (short)rotatedVelocity.z;
            self->step = 1;
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            CountEnemyDefeat();
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += 32;
            if ((data->wallHits & 0x11) != 0) {
                spawned = CreateCommonModel();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 8;
                    spawned->variant = 0;
                    spawned->spawnFlags |= 2;
                    spawned->position.components.x.parts.units = self->position.components.x.parts.units;
                    spawned->position.components.y.parts.units = self->position.components.y.parts.units - 96;
                    spawned->position.components.z.parts.units = self->position.components.z.parts.units;
                    spawned->spawn.values.spawnValue = 0x40;
                    spawned->spawn.values.spawnValue2 = 4;
                }
                DropPickups(&self->position.coordinates,
                            g_entityStats[self->type][self->statsRow * 3 + self->variant].dropTable);
                RemoveActor(self);
                return;
            }
            break;
    }
    if ((data->extra.timer & 1) == 0) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 3;
            spawned->variant = 8;
            spawned->spawnFlags |= 2;
            spawned->position.components.x.parts.units = self->position.components.x.parts.units;
            spawned->position.components.y.parts.units = self->position.components.y.parts.units;
            spawned->position.components.z.parts.units = self->position.components.z.parts.units;
            spawned->spawn.settings.spawnSetting = 0;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.values.spawnValue2 = 4;
        }
    }
    data->extra.timer++;
    Jakko_MoveAndBounceOffWalls(self);
}

/* 0x800E9B1C */
void Roll_FlyingShipDockScene_WaitForCueTime452(Actor *self)
{
    switch (g_eventSceneCueTime) {
        case 0:
        case 1:
            self->animation = 4;
            self->previousAnimation = ANIMATION_NONE;
            return;
        case 452:
            self->animation = 5;
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800E825C */
void Roll_NinoRoofScene_TalkOnCues(Actor *self)
{
    int cueTime = g_eventSceneCueTime;
    void *track = &self->data;
    switch (cueTime) {
        case 60:
            SetMouthAnimation(track, 2, 0);
            return;
        case 103:
            SetMouthAnimation(track, 0, 0);
            return;
        case 112:
            SetMouthAnimation(track, 2, 0);
            return;
        case 180:
            SetMouthAnimation(track, 0, 0);
            return;
        case 190:
            SetMouthAnimation(track, 2, 0);
            return;
        case 235:
            SetMouthAnimation(track, 0, 0);
            return;
    }
}

/* 0x80107660 */
uint8_t g_jakkoModelVariants[4] = {
    1,
    0,
    0,
    0,
};

/* 0x8010762C */
CollisionShape g_jakkoMandaRuinsCollisionShape = {
    -32, 32, -32, 32, -32, 32,
};

/* 0x800E84A4 */
void Roll_NinoRoofScene_ClearCueAtTime160(Actor *self)
{
    JakkoSceneData *data = JAKKO_SCENE_DATA(self);
    if (g_eventSceneCueTime != 160)
        return;
    data->shadowXData.scene.cuePlayed = 0;
}

/* 0x800E8FAC */
void Jakko_MandaRuins_DashNearPlayer(Actor *self)
{
    int heading;
    EntityRotation dashRotation;
    JakkoMandaRuinsData *data = JAKKO_MANDA_RUINS_DATA(self);
    switch (self->phase) {
        case 0:
            data->mode = 0x10;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->velocity.z = 1024;
            self->animation = 2;
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            data->savedHeading = heading + ((NEXT_RANDOM2() & 0x3ff) - 511);
            data->savedPitch = self->rotation.pitch;
            heading = ShortestAngleDelta12(self->rotation.heading, heading);
            self->turnSpeed = heading > 0 ? -128 : 128;
            if (heading > 0) {
                ACTOR_DATA(self)->turning.turnAcceleration = 16;
            } else {
                ACTOR_DATA(self)->turning.turnAcceleration = -16;
            }
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            break;
        default:
            return;
    }
    dashRotation.pitch = data->savedPitch;
    dashRotation.heading = data->savedHeading;
    dashRotation.roll = 0;
    MovePositionByRotation(&self->position.coordinates, &dashRotation, 0, 0, self->velocity.z);
    self->velocity.z -= 128;
    self->rotation.heading += self->turnSpeed;
    self->turnSpeed += self->turnAcceleration;
    if (self->velocity.z <= 0) {
        self->velocity.z = 0;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E8004 */
void UpdateJakko_MandaRuins(Actor *self)
{
    uint8_t unused[8]; /* Dead code - this stack space is never used. */
    JakkoMandaRuinsData *data;
    uint32_t mode;
    EntityStats *stats;
    uint32_t bodyFlags;
    self->previousAnimation = self->animation;
    data = JAKKO_MANDA_RUINS_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_jakkoMandaRuinsStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        mode = data->mode;
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            data->hit.x = self->previousPosition.x.parts.units;
            data->hit.z = self->previousPosition.z.parts.units;
            data->hit.flags = 0;
            stats = &g_entityStats[self->type][self->statsRow * 3 + 2];
            bodyFlags = HIT_BODY;
            if ((mode & 2) != 0) {
                bodyFlags = HIT_BODY | HIT_KNOCKDOWN;
            }
            if (self->life >= 0 && (mode & 8) == 0) {
                if ((mode & 1) == 0) {
                    AddHitSphere(&GetModelPartPosition(self, 0)->x, &data->hit,
                                 (uint32_t)self->index << 24 |
                                     (((uint32_t)stats->hitStrength << 9 | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY)) &
                                      0x00ffffffu) |
                                     0x10,
                                 bodyFlags | stats->contactDamage);
                } else {
                    AddHitSphere(&GetModelPartPosition(self, 0)->x, &data->hit, (uint32_t)self->index << 24 | 0x200010,
                                 stats->stunDamage | HIT_FROM_PLAYER);
                }
            }
        }
        if (*(uint16_t *)&self->state != 3) {
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
    }
}

/* 0x800E8320 */
void Jakko_CirclePlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int angle;
    JakkoData *data = JAKKO_DATA(self);
    Player *player = &g_player;
    if (self->phase == 0) {
        self->phase = 1;
        self->animation = 2;
        self->acceleration.z = -64;
        data->extra.timer = g_jakkoCircleTimes[NEXT_RANDOM2() & 7];
        data->circleDirection = NEXT_RANDOM2() & 1;
        data->moveFlags = 0;
        self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
    }
    angle = GetCircleHeadingAroundPlayer(self, &data->circleDirection, 800, 900);
    if (ApproachHorizontalSpeed((struct EntityBody *)self, 512) != 0) {
        self->velocity.z = -512;
    }
    TurnEntityToward((struct EntityBody *)self, angle, 64);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (FindEntityInNearbyCells((EntityBody *)self, &data->circleDirection, 0) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    if ((signed char)data->shotCooldown != 0) {
        data->shotCooldown--;
        return;
    }
    if (((g_gameplayState.attackClaimFlags.frames.current | g_gameplayState.attackClaimFlags.frames.previous) & 1) ==
        0) {
        NEXT_RANDOM2();
        if ((1 << (g_randomSeed & 0xf) & 0x590) != 0) {
            angle = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)player);
            if (angle > 800 && angle < 1200) {
                if ((uint32_t)(ShortestAngleDelta12(
                                   player->rotation.heading,
                                   GetHeadingTo(&self->position.coordinates, &player->position.coordinates)) +
                               256) < ANGLE_45) {
                    self->step = 3;
                    ENTITY_RESET_PHASE(self);
                    g_gameplayState.attackClaimFlags.frames.current |= 1;
                }
            }
        }
    }
}

/* 0x800E93BC */
void SetJakkoHitSphere(Actor *self, uint32_t hitKind, uint32_t hitFlags)
{
    JakkoData *data = JAKKO_DATA(self);
    PartPosition *partPosition;
    uint32_t flags;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    partPosition = GetModelPartPosition(self, 0);
    flags = hitFlags | HIT_CLASS_ENEMY;
    AddHitSphere(&partPosition->x, &data->hit,
                 (uint32_t)self->index << 24 | flags | (HIT_RECORD_ATTACKER_DIRECTION | 0x10),
                 hitKind | g_entityStats[self->type][self->statsRow * 3 + self->variant].contactDamage);
    data->hit.flags = 0;
    data->hit.x = partPosition->x;
    data->hit.z = partPosition->z;
}

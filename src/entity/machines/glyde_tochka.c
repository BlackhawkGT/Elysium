#include "angles.h"
#include "random.h"
#include "glyde_tochka_targeting.h"
#include "machine_state_steps.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_records.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "machine_functions.h"
#include "player.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800F00D0 */
void GlydeTochka_RunStep(Actor *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    if ((GLYDE_TOCHKA_DATA(self)->status & 2) == 0) {
        GlydeTochka_TakeDamage(self);
    }
    g_glydeTochkaSteps[self->step](self);
}

/* 0x800F0AD0 */
void SetGlydeTochkaScale(Actor *self)
{
    uint16_t scale;
    switch (self->variant) {
        case 0:
            scale = 640;
            self->scale.x = scale;
            self->scale.y = scale;
            self->scale.z = scale;
            break;
        case 1:
            scale = 768;
            self->scale.x = scale;
            self->scale.y = scale;
            self->scale.z = scale;
            break;
    }
}

/* 0x800F0844 */
uint8_t *GlydeTochka_FireAlternatingShot(Actor *self, int pitch)
{
    GlydeTochkaData *data = GLYDE_TOCHKA_DATA(self);
    SceneObject *shot;
    short muzzle[4];
    short muzzleSpot[4];
    short side;
    if ((data->extra.timer >> data->shotSide) & 1) {
        side = 10;
    } else {
        side = -10;
    }
    muzzleSpot[0] = side;
    muzzleSpot[1] = 0;
    muzzleSpot[2] = -200;
    TransformPointByModelPart(self, 1, muzzleSpot, muzzle);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        shot->variant = 1;
        shot->spawnFlags |= 2;
        shot->position.components.x.parts.units = muzzle[0];
        shot->position.components.y.parts.units = muzzle[1];
        shot->position.components.z.parts.units = muzzle[2];
        if (IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
            shot->rotation.pitch = pitch + 16;
        } else {
            shot->rotation.pitch = pitch;
        }
        shot->rotation.heading = self->rotation.heading;
        shot->rotation.roll = 0;
        shot->spawn.values.spawnValue = 35;
        shot->spawn.values.spawnValue2 = g_entityStats[self->type]->shotDamage;
    }
    return (uint8_t *)shot;
}

/* 0x800F0130 */
void GlydeTochka_PickAttackForVariant(Actor *self)
{
    GlydeTochkaData *data = GLYDE_TOCHKA_DATA(self);
    GlydeTochka_StopAndResetScale(self);
    data->status = 0;
    self->step = g_glydeTochkaStepByVariant[self->variant];
    ENTITY_RESET_PHASE(self);
}

/* 0x800F01BC */
void GlydeTochka_AimAndLobArcShots(Actor *self)
{
    GlydeTochkaData *data = GLYDE_TOCHKA_DATA(self);
    int distance;
    int targetAngle;
    short gunPitch;
    int wantedPitch;
    distance = PickGlydeTochkaTarget(self, (void **)&data->arcShotTarget);
    targetAngle = GetHeadingTo(&data->arcShotTarget->position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, targetAngle, 32);
    if ((self->spawn.settings.spawnSetting & 0x1f) != 0) {
        if (self->rotation.heading < data->minHeading) {
            self->rotation.heading = data->minHeading;
        }
        if (self->rotation.heading > data->maxHeading) {
            self->rotation.heading = data->maxHeading;
        }
    }
    wantedPitch = -(distance >> 3);
    gunPitch = self->moveHeading;
    if (wantedPitch > gunPitch) {
        if (wantedPitch - gunPitch > 16) {
            self->moveHeading = gunPitch + 16;
        } else {
            self->moveHeading = wantedPitch;
        }
    } else if (gunPitch - wantedPitch > 16) {
        self->moveHeading = gunPitch - 16;
    } else {
        self->moveHeading = wantedPitch;
    }
    if (self->moveHeading > -256) {
        self->moveHeading = -256;
    }
    if (self->moveHeading < -ANGLE_45) {
        self->moveHeading = -ANGLE_45;
    }
    if (distance > 1024 && distance < 5120) {
        if (--data->extra.timer == 0) {
            int alive;
            uint32_t random;
            data->shotSide = 1;
            alive = GetCountingGroupAlive();
            random = NEXT_RANDOM2();
            data->extra.timer = (0x80 >> ((7 - alive) >> 1)) + (random & 0x1f);
        }
    }
}

/* 0x800F0364 */
void GlydeTochka_LeadTargetAndFireBursts(Actor *self)
{
    GlydeTochkaData *data = GLYDE_TOCHKA_DATA(self);
    EntityPosition *position;
    EntityBody *target;
    int distance;
    EntityPosition aimPoint;
    int heading;
    int wantedPitch;
    int pitch;
    short gunPitch;
    distance = PickGlydeTochkaTarget(self, (void **)&target);
    position = &self->position.coordinates;
    aimPoint.x.value = target->position.components.x.value +
                       ((target->position.components.x.value - target->previousPosition.x.value) << 3);
    aimPoint.y.value = target->position.components.y.value +
                       ((target->position.components.y.value - target->previousPosition.y.value) << 3);
    aimPoint.z.value = target->position.components.z.value +
                       ((target->position.components.z.value - target->previousPosition.z.value) << 3);
    data->aimPitch = ANGLE_180 - GetPitchTo(&aimPoint, position);
    heading = GetHeadingTo(&aimPoint, position);
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    wantedPitch = (target->position.components.y.parts.units - self->position.components.y.parts.units - 200) /
                  ((distance >> 10) + 1);
    gunPitch = self->moveHeading;
    pitch = gunPitch;
    if (wantedPitch > pitch) {
        if (wantedPitch - pitch > 16) {
            self->moveHeading = gunPitch + 16;
        } else {
            self->moveHeading = wantedPitch;
        }
    } else if (pitch - wantedPitch > 16) {
        self->moveHeading = gunPitch - 16;
    } else {
        self->moveHeading = wantedPitch;
    }
    if (self->moveHeading > -200) {
        self->moveHeading = -200;
    }
    if (self->moveHeading < -ANGLE_45) {
        self->moveHeading = -ANGLE_45;
    }
    heading = (self->rotation.heading & ANGLE_MASK) - (heading & ANGLE_MASK);
    if (heading + 2048U > ANGLE_360) {
        heading = (-heading ^ 0xfff) + 1;
    }
    if (heading + 64U < 128) {
        if (--data->extra.timer == 0) {
            data->extra.timer = 42;
        }
        if (distance < 3072 && data->extra.timer < 18) {
            if (distance > 2560) {
                if ((data->extra.timer & 7) == 0) {
                    data->shotSide = 3;
                    return;
                }
            } else if ((data->extra.timer & 3) == 0) {
                data->shotSide = 2;
            }
        }
    }
}

/* 0x800EFF84 */
void GlydeTochka_Init(Actor *self)
{
    GlydeTochkaData *data;
    uint8_t oldEngineFlags;
    int type;
    EntityStats *stats;
    int attached;
    int life;
    data = GLYDE_TOCHKA_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    oldEngineFlags = self->engineFlags;
    self->rotation.pitch = 0;
    type = self->type;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags = oldEngineFlags | ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(type);
    life = stats->life;
    self->collisionShape = &g_glydeTochkaCollisionShape;
    self->extraCollisionShapes = g_glydeTochkaExtraCollisionShapes;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &data->aimPitch);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    self->rotation.heading &= ANGLE_MASK;
    data->minHeading = self->rotation.heading - (char)(self->spawn.settings.spawnSetting & 0x1f) * 64;
    data->maxHeading = (char)(self->spawn.settings.spawnSetting & 0x1f) * 64 + self->rotation.heading;
    data->unusedStartupByte = 0;
    data->deadTargetTimer = -128;
    data->targetKind = 0;
    data->previousTargetKind = 0;
    MarkEntityCell(self->index, 2);
    ENTITY_START_STATE(self, 1);
    SetGlydeTochkaScale(self);
}

/* 0x800F0B88 */
int PickGlydeTochkaTarget(Actor *self, void **target)
{
    GlydeTochkaData *data = GLYDE_TOCHKA_DATA(self);
    int heading;
    int playerDistance;
    int firstEscortDistance;
    int secondEscortDistance;
    int nearest;
    uint8_t ignoredEscorts;
    if ((self->spawn.settings.spawnSetting & 0x1f) != 0) {
        heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        if (heading > data->minHeading && heading < data->maxHeading) {
            playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if (self->variant == 0 && playerDistance < 1024) {
                playerDistance = 5120;
            }
        } else {
            playerDistance = 5120;
        }
        if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) == 0 &&
            (signed char)self->spawn.settings.spawnSetting3 != 0) {
            heading = GetHeadingTo(
                &g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX].position.coordinates,
                &self->position.coordinates);
            if (heading > data->minHeading && heading < data->maxHeading &&
                g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX].life >= 0) {
                firstEscortDistance =
                    GetDistanceXZ(&self->position.coordinates,
                                  &g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX]
                                       .position.coordinates);
                if (self->variant == 0 && firstEscortDistance < 1024) {
                    firstEscortDistance = 5120;
                }
            } else {
                firstEscortDistance = 5120;
            }
        } else {
            firstEscortDistance = 5120;
        }
        if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED) == 0 &&
            (signed char)self->spawn.settings.spawnSetting4 != 0) {
            heading = GetHeadingTo(
                &g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].position.coordinates,
                &self->position.coordinates);
            if (heading > data->minHeading && heading < data->maxHeading &&
                g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].life >= 0) {
                secondEscortDistance =
                    GetDistanceXZ(&self->position.coordinates,
                                  &g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX]
                                       .position.coordinates);
                if (self->variant == 0 && secondEscortDistance < 1024) {
                    secondEscortDistance = 5120;
                }
            } else {
                secondEscortDistance = 5120;
            }
        } else {
            secondEscortDistance = 5120;
        }
    } else {
        playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
        if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0 ||
            (signed char)self->spawn.settings.spawnSetting3 == 0) {
            firstEscortDistance = 12288;
        } else {
            firstEscortDistance = GetDistanceXZ(
                &self->position.coordinates,
                &g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX].position.coordinates);
            if (g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX].moveHeading != 0) {
                data->ignoredEscorts &= ~1;
                firstEscortDistance = 12288;
            } else {
                ignoredEscorts = data->ignoredEscorts;
                if ((ignoredEscorts & 1) != 0) {
                    if (firstEscortDistance > 3072) {
                        data->ignoredEscorts = ignoredEscorts & 0xfe;
                    } else {
                        firstEscortDistance = 12288;
                    }
                } else if ((data->targetKind & 2) != 0) {
                    if (g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX].life < 0) {
                        if (--data->deadTargetTimer == 0) {
                            data->ignoredEscorts |= 1;
                        }
                    } else {
                        data->deadTargetTimer = 128;
                    }
                }
            }
        }
        if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED) != 0 ||
            (signed char)self->spawn.settings.spawnSetting4 == 0) {
            secondEscortDistance = 12288;
        } else {
            secondEscortDistance = GetDistanceXZ(
                &self->position.coordinates,
                &g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].position.coordinates);
            if (g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].moveHeading != 0) {
                data->ignoredEscorts &= ~2;
                secondEscortDistance = 12288;
            } else {
                ignoredEscorts = data->ignoredEscorts;
                if ((ignoredEscorts & 2) != 0) {
                    if (secondEscortDistance > 3072) {
                        data->ignoredEscorts = ignoredEscorts & 0xfd;
                    } else {
                        secondEscortDistance = 12288;
                    }
                } else if ((data->targetKind & 4) != 0) {
                    if (g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX].life < 0) {
                        if (--data->deadTargetTimer == 0) {
                            data->ignoredEscorts |= 2;
                        }
                    } else {
                        data->deadTargetTimer = 128;
                    }
                }
            }
        }
    }
    data->previousTargetKind = data->targetKind;
    if (playerDistance > firstEscortDistance) {
        nearest = firstEscortDistance;
        *target = &g_actors[(signed char)self->spawn.settings.spawnSetting3 - ACTOR_FIRST_INDEX];
        data->targetKind = 2;
    } else {
        *target = &g_player;
        data->targetKind = 1;
        nearest = playerDistance;
    }
    if (nearest > secondEscortDistance) {
        nearest = secondEscortDistance;
        *target = &g_actors[(signed char)self->spawn.settings.spawnSetting4 - ACTOR_FIRST_INDEX];
        data->targetKind = 4;
    }
    if (data->previousTargetKind != data->targetKind) {
        data->deadTargetTimer = 128;
    }
    return nearest;
}

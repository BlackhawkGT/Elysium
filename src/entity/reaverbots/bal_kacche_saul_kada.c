#include "bal_kacche.h"
#include "bal_kacche_defense_actions.h"
#include "bal_kacche_saul_kada_states.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800F3118 */
void BalKacche_SaulKada_Init(Actor *self)
{
    uint16_t life;
    int attached;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    attached = AttachEntityModelVariant(self, &self->statsRow);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 6;
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = ANIMATION_NONE;
    life = (g_entityStats[self->type] + self->variant * 2)[self->statsRow].life;
    self->collisionShape = &g_balKaccheSaulKadaCollisionShape;
    *(uint32_t *)&self->velocity = 0;
    self->extraCollisionShapes = g_balKaccheSaulKadaExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = 0;
    self->acceleration.y = 64;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->hits[0].flags = 0;
    self->maxLife = life;
    self->life = life;
    data->status = 8;
    data->hits[1].flags = 0;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
}

/* 0x800F33B8 */
void BalKacche_SaulKada_HangThenDrop(Actor *self)
{
    uint32_t collision;
    int distance;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    switch (self->phase) {
        case 0:
            distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if (distance < 1792) {
                self->velocity.y = 0;
                self->acceleration.y = 64;
                self->phase++;
                self->airborne = 1;
            } else if ((data->status & BAL_KACCHE_SAUL_KADA_DROP) != 0) {
                self->velocity.y = 0;
                self->acceleration.y = 64;
                self->phase++;
                self->airborne = 1;
            }
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
            self->velocity.y += self->acceleration.y;
            collision = MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                data->status &= ~(BAL_KACCHE_SAUL_KADA_HANGING | BAL_KACCHE_SAUL_KADA_DROP);
                self->animation = 7;
                self->phase++;
                PlaySoundAt(SOUND_BAL_KACCHE_LAND, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->phase = 0;
                self->animation = 0;
                self->step++;
                return;
            }
            break;
    }
}

/* 0x800F3CF0 */
uint32_t BalKacche_SaulKada_MoveWithCollision(Actor *self)
{
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    int result;
    uint8_t savedIndex;
    uint32_t collision;
    collision = 0;
    savedIndex = 0;
    if ((data->status & 2) != 0) {
        savedIndex = self->index;
        self->index = 0x10;
    }
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= 1;
        }
    }
    result = GetEntityFloorHeight(self);
    if (result - self->position.components.y.parts.units < 32) {
        self->position.components.y.parts.units = (short)result - 32;
    }
    if ((data->status & 2) != 0) {
        self->index = savedIndex;
    }
    return collision;
}

/* 0x800F2E5C */
void UpdateBalKacche_SaulKada(Actor *self)
{
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    signed char index;
    EntityStats *stats;
    ShortVector onPart;
    uint16_t hitPoint[4];
    stats = g_entityStats[self->type] + self->variant * 2 + self->statsRow;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_balKaccheSaulKadaStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    for (index = 0; index < 2; index++) {
        HitRecord *hit = &data->hits[index];
        hit->x = self->previousPosition.x.parts.units;
        hit->z = self->previousPosition.z.parts.units;
        hit->flags = 0;
    }
    if ((data->status & BAL_KACCHE_LIFTED) == 0) {
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 0;
        TransformPointByModelPart(self, 0, &onPart, hitPoint);
        AddHitSphere(hitPoint, &data->hits[0],
                     ((uint32_t)self->index << 24 | HIT_CLASS_ENEMY) | stats->hitStrength << 9 | 0x19,
                     stats->contactDamage | HIT_BODY);
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 0;
        TransformPointByModelPart(self, 3, &onPart, hitPoint);
        AddHitSphere(hitPoint, &data->hits[1],
                     ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) | stats->hitStrength << 9 |
                         0x19,
                     stats->contactDamage | HIT_BODY);
    } else {
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 0;
        TransformPointByModelPart(self, 0, &onPart, hitPoint);
        AddHitSphere(hitPoint, &data->hits[0],
                     ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200000)) | stats->hitStrength << 9 | 0x19,
                     stats->contactDamage | HIT_FROM_PLAYER);
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 0;
        TransformPointByModelPart(self, 3, &onPart, hitPoint);
        AddHitSphere(hitPoint, &data->hits[1],
                     ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200000)) | stats->hitStrength << 9 | 0x19,
                     stats->contactDamage | HIT_FROM_PLAYER);
    }
}

/* 0x80100AF0 */
CollisionShape g_balKaccheSaulKadaCollisionShape = {
    -80, 80, -80, 0, -80, 240,
};

/* 0x800F3C20 */
void BalKacche_SaulKada_FlyUntilImpact(Actor *self)
{
    uint32_t collision;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if ((((data->hits[0].flags & HIT_BODY) == 0) && ((data->hits[1].flags & HIT_BODY) == 0)) &&
        (collision = MoveEntityWithMapCollision((struct EntityBody *)self), (collision & 5) == 0)) {
        return;
    }
    self->step = 2;
    self->phase = 0;
    *(volatile uint8_t *)(&self->animation) = 0xc;
    data->extra.timer = 45;
    data->status |= BAL_KACCHE_DYING;
}

/* 0x800F3B38 */
void BalKacche_SaulKada_HoldWhileLifted(Actor *self)
{
    uint32_t result;
    LongVectorHalves throwVelocity;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    Player *player = &g_player;
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    result = GetLiftedEntityRelease(self);
    if (result != 0) {
        if (result == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -640, -1024);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.halves.y.low;
            self->velocity.z = throwVelocity.halves.z.low;
        } else {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->airborne = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->phase++;
        data->status |= 2;
        BalKacche_SaulKada_FlyUntilImpact(self);
    }
}

/* 0x800F38D4 */
void BalKacche_SaulKada_TurnIntoFlyingForm(Actor *self)
{
    Actor *spawnedActor;
    Unit *spawnedUnit;
    ShortVector partPoint;
    ShortVector center;
    uint32_t random;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    if (self->phase == 0) {
        if (data->extra.timer != 0) {
            data->extra.timer--;
        } else {
            self->state = 2;
            PlaySoundAt(SOUND_BAL_KACCHE_TRANSFORM, &self->position.coordinates);
            spawnedActor = CreateActor();
            if (spawnedActor != 0) {
                spawnedActor->flags = 1;
                spawnedActor->type = 0x67;
                spawnedActor->subtype = 1;
                spawnedActor->variant = 1;
                spawnedActor->statsRow = self->statsRow;
                spawnedActor->spawnFlags |= 2;
                spawnedActor->position = self->position;
                COPY_FACING(spawnedActor->rotation, self->rotation);
                spawnedActor->spawn.settings.spawnSetting4 = 1;
            }
        }
        if (((uint16_t)data->extra.timer & 3) == 0) {
            spawnedUnit = CreateCommonUnit();
            if (spawnedUnit != 0) {
                spawnedUnit->flags = 1;
                spawnedUnit->type = 0;
                spawnedUnit->subtype = 0;
                spawnedUnit->variant = 0;
                spawnedUnit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                partPoint.x = 0;
                partPoint.y = 0;
                partPoint.z = 0;
                TransformPointByModelPart(self, 0, &partPoint, &center);
                random = NEXT_RANDOM2();
                spawnedUnit->position.x = (short)(((random & 0x7f) - 64) * 384 >> 8) + center.x;
                random = NEXT_RANDOM2();
                spawnedUnit->position.y = (short)(((random & 0x7f) - 64) * 384 >> 8) + center.y;
                random = NEXT_RANDOM2();
                spawnedUnit->position.z = (short)(((random & 0x7f) - 64) * 384 >> 8) + center.z;
                random = NEXT_RANDOM2();
                spawnedUnit->spawn.settings.spawnSetting = (random & 0x7f) + 0x40;
            }
        }
    }
}

/* 0x800F3224 */
void BalKacche_SaulKada_RunStep(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    uint32_t hit;
    if (data->slowTimer != 0 && (g_frameCounter & 1) != 0) {
        data->slowTimer--;
    }
    if (((data->hits[0].flags & HIT_FROM_PLAYER) != 0 || (data->hits[1].flags & HIT_FROM_PLAYER) != 0) &&
        (data->status & BAL_KACCHE_DYING) == 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((data->hits[0].flags & HIT_FROM_PLAYER) != 0) {
            hit = data->hits[0].flags;
        } else {
            hit = data->hits[1].flags;
        }
        if ((data->status & BAL_KACCHE_SAUL_KADA_HANGING) == 0) {
            if (AddEntityLife(self, -(int)(hit & HIT_DAMAGE)) != 0) {
                self->step = 2;
                self->phase = 0;
                self->animation = 12;
                data->status |= BAL_KACCHE_DYING;
                data->extra.timer = 45;
            }
        } else {
            data->status |= BAL_KACCHE_SAUL_KADA_DROP;
        }
    } else if ((data->status & BAL_KACCHE_LIFTED) == 0 && TryPlayerLiftEntity(self, 0) != 0) {
        data->status |= BAL_KACCHE_LIFTED;
        self->step = 3;
        self->phase = 0;
        self->animation = 11;
    }
    g_balKaccheSaulKadaSteps[self->step](self);
}

/* 0x800F100C */
void BalKacche_SaulKada_CircleAndShoot(Actor *self)
{
    EntityStats *stats;
    SceneObject *shot;
    short oldHeading;
    short heading;
    PaddedShortVector partPoint;
    PaddedShortVector muzzle;
    stats = g_entityStats[self->type] + self->variant * 2 + self->statsRow;
    switch (self->phase) {
        case 0:
            self->animation = 0;
            self->phase++;
            break;
        case 1:
            self->rotation.heading -= 16;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -34);
            if (GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 1024) {
                self->phase++;
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 64) != 0) {
                    self->animation = 8;
                    break;
                }
                oldHeading = self->rotation.heading;
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 64);
                if (oldHeading - self->rotation.heading >= 0) {
                    self->animation = 4;
                } else {
                    self->animation = 2;
                }
                self->phase++;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                if (self->animation == 2) {
                    self->animation = 3;
                } else {
                    self->animation = 5;
                }
                self->phase++;
            }
            break;
        case 3:
            if (GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 1536) {
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 64) != 0) {
                    self->animation = 8;
                    self->phase++;
                } else {
                    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((struct EntityBody *)self, heading, 64);
                }
            }
            break;
        case 4:
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 64);
            if ((signed char)self->animationStatus < 0) {
                self->animation = 10;
                self->phase++;
            } else {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -35);
            }
            break;
        case 5:
            if (GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 1536) {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 64);
                if ((signed char)self->animationStatus < 0) {
                    shot = CreateStageObject();
                    if (shot != 0) {
                        shot->flags = 1;
                        shot->spawnFlags |= 2;
                        shot->type = 5;
                        shot->variant = 0;
                        partPoint.x = 0;
                        partPoint.y = 0;
                        partPoint.z = -128;
                        TransformPointByModelPart(self, 0, &partPoint, &muzzle);
                        shot->position.components.x.parts.units = muzzle.x;
                        shot->position.components.y.parts.units = muzzle.y;
                        shot->position.components.z.parts.units = muzzle.z;
                        shot->rotation.pitch = self->rotation.pitch;
                        shot->rotation.heading = self->rotation.heading;
                        shot->rotation.roll = self->rotation.roll;
                        *(uint16_t *)&shot->spawn.values.spawnValue = stats->attackDamage;
                        shot->spawn.settings.spawnSetting3 = (g_frameCounter & 2) >> 1;
                        shot->spawn.settings.spawnSetting4 = 0x18;
                        shot->velocity.z = -640;
                        shot->sizeGrowthData.sizeGrowth = 16;
                        shot->moveHeading = 48;
                    }
                }
            } else {
                self->animation = 9;
                self->phase++;
            }
            break;
        case 6:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 0;
                self->phase = 1;
            } else {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -192);
            }
            break;
    }
    BalKacche_SaulKada_MoveWithCollision(self);
}

extern ActorFunc g_balKaccheSaulKadaCarriedPhases[];

/* 0x800F3AFC */
void BalKacche_SaulKada_Carried(Actor *self)
{
    g_balKaccheSaulKadaCarriedPhases[self->phase](self);
}

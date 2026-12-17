#include "frame_counter.h"
#include "angles.h"
#include "bal_kacche.h"
#include "bal_kacche_callbacks.h"
#include "bal_kacche_defense_actions.h"
#include "bal_kacche_defense_area.h"
#include "bal_kacche_license_test.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "mammoo.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_work_view.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
void BalKacche_SpawnMothSporeCloudGroup();


/* 0x800F3998 */
void BalKacche_Sleeper_SpraySpores(Actor *self)
{
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    uint32_t facing;
    int distance;
    uint32_t heading;
    if ((signed char)self->spawn.settings.spawnSetting == 2) {
        self->step = 3;
        self->phase = 0;
        if (self->animation != 0) {
            self->animation = 0;
        }
        if ((data->homeHeading & 0x400) != 0) {
            self->subPhase = 0;
            return;
        }
        self->subPhase = 1;
        return;
    }
    switch (self->phase) {
        case 0:
            self->animation = 1;
            self->phase++;
            break;
        case 1:
            distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
            if (distance < 1024) {
                facing = IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 64);
                if ((signed char)facing != 0) {
                    if (self->animationFrame == 4) {
                        BalKacche_SpawnMothSporeCloudGroup(self);
                    }
                } else {
                    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((struct EntityBody *)self, heading, 32);
                }
                if ((g_playerStateBits & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) != 0) {
                    self->step = 2;
                    self->phase = 0;
                }
            } else {
                self->animation = 0;
                self->step = 0;
                self->phase = 2;
            }
            break;
    }
}

/* 0x800F30CC */
void UpdateBalKacche_Sleeper(Actor *self)
{
    /* The patroller uses the same update with its own state table. */
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_balKaccheSleeperStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->status & 4) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
}

/* 0x800F41B4 */
void BalKacche_Sleeper_Die(Actor *self)
{
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    EntityStats *stats;
    PartPosition *partPosition;
    Model *deathEffect;
    stats = g_entityStats[self->type] + self->variant * 2 + self->statsRow;
    switch (self->phase) {
        case 0:
            partPosition = GetModelPartPosition(self, 0);
            deathEffect = CreateCommonModel();
            if (deathEffect != 0) {
                deathEffect->flags = 1;
                deathEffect->type = 8;
                deathEffect->variant = 0;
                deathEffect->spawnFlags |= 2;
                deathEffect->position.components.x.parts.units = partPosition->x;
                deathEffect->position.components.y.parts.units = partPosition->y;
                deathEffect->position.components.z.parts.units = partPosition->z;
                deathEffect->spawn.values.spawnValue = 0x60;
                deathEffect->spawn.values.spawnValue2 = 0x1e;
            }
            self->phase++;
            CountEnemyDefeat();
            DropPickups(&self->position.coordinates, stats->dropTable);
            break;
        case 1:
            if ((data->extra.timer & 1) != 0) {
                self->tint = 0x421f;
            }
            if (data->extra.timer == 0) {
                self->state = 2;
                return;
            }
            data->extra.timer--;
            break;
    }
}

/* 0x800F4E04 */
void BalKacche_Patroller_Die(Actor *self)
{
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    EntityStats *stats;
    PartPosition *partPosition;
    Model *deathEffect;
    stats = g_entityStats[self->type] + g_balKacchePatrollerStatsPairs[self->variant] * 2 + self->statsRow;
    switch (self->phase) {
        case 0:
            partPosition = GetModelPartPosition(self, 0);
            deathEffect = CreateCommonModel();
            if (deathEffect != 0) {
                deathEffect->flags = 1;
                deathEffect->type = 8;
                deathEffect->variant = 0;
                deathEffect->spawnFlags |= 2;
                deathEffect->position.components.x.parts.units = partPosition->x;
                deathEffect->position.components.y.parts.units = partPosition->y;
                deathEffect->position.components.z.parts.units = partPosition->z;
                deathEffect->spawn.values.spawnValue = 0x60;
                deathEffect->spawn.values.spawnValue2 = 0x1e;
            }
            self->phase++;
            CountEnemyDefeat();
            DropPickups(&self->position.coordinates, stats->dropTable);
            break;
        case 1:
            if ((data->extra.timer & 1) != 0) {
                self->tint = 0x421f;
            }
            if (data->extra.timer == 0) {
                self->state = 2;
                return;
            }
            data->extra.timer--;
            break;
    }
}

/* 0x800F5008 */
uint32_t BalKacche_MoveWithCollision(Actor *self)
{
    BalKaccheData *data = BAL_KACCHE_DATA(self);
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
            data->contact |= BAL_KACCHE_HIT_WALL;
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

/* 0x800F4DD0 */
void BalKacche_RecoverFromStun(Actor *self)
{
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    if ((signed char)self->animationStatus < 0) {
        self->animation = 6;
        self->step = 0;
        self->phase = 3;
        self->rotation.pitch = 0;
        data->pitch = 0;
    }
}

/* 0x800F4F64 */
void BalKacche_Patroller_RiseThenSetHome(Actor *self)
{
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    if (data->extra.timer != 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, -128, 0);
        data->extra.timer--;
        return;
    }
    self->step = 0;
    self->spawn.settings.spawnSetting4 = 0;
    data->homeX = self->position.components.x.parts.units;
    data->homeY = self->position.components.y.parts.units;
    data->homeZ = self->position.components.z.parts.units;
    data->homeHeading = self->rotation.heading;
}

/* 0x800F31D0 */
void BalKacche_Sleeper_Init(Actor *self)
{
    uint8_t areaSignal;
    uint16_t life;
    int attached;
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 6;
    self->previousAnimation = ANIMATION_NONE;
    life = (g_entityStats[self->type] + self->variant * 2 + self->statsRow)->life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->collisionShape = &g_balKaccheSleeperCollisionShape;
    self->extraCollisionShapes = g_balKaccheSleeperExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->velocity.y = 0;
    self->acceleration.y = 16;
    self->acceleration.x = 16;
    self->acceleration.z = 24;
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->hit.flags = 0;
    data->status = 0;
    data->extra.timer = 0;
    data->pitch = 0;
    data->homeX = self->position.components.x.parts.units;
    data->homeY = self->position.components.y.parts.units;
    data->homeZ = self->position.components.z.parts.units;
    data->homeHeading = self->rotation.heading;
    data->damageTaken = 0;
    areaSignal = FindAreaSignalForEntity(self, 1);
    data->areaSignal = areaSignal;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
}

/* 0x800F332C */
void BalKacche_Sleeper_RunStep(Actor *self)
{
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    EntityStats *stats;
    ShortVector hitCenter;
    stats = g_entityStats[self->type] + self->variant * 2 + self->statsRow;
    data->contact = 0;
    if ((data->status & BAL_KACCHE_AWAKE) != 0) {
        RaiseAreaSignal((uint32_t)data->areaSignal, 1);
    }
    if ((data->damageTaken != 0) && ((g_frameCounter & 1) != 0)) {
        data->damageTaken--;
    }
    {
        short lifeBefore;
        if ((data->hit.flags & HIT_FROM_PLAYER) != 0 && (data->status & BAL_KACCHE_DYING) == 0) {
            if (ReadAreaSignal(data->areaSignal, 0) == 0 && (signed char)self->spawn.settings.spawnSetting == 0) {
                self->spawn.settings.spawnSetting = 1;
                RaiseAreaSignal(data->areaSignal, 1);
            }
            lifeBefore = self->life;
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            if (AddEntityLife(self, -(int)(data->hit.flags & HIT_DAMAGE)) != 0) {
                self->step = 5;
                self->phase = 0;
                data->status |= BAL_KACCHE_DYING;
                data->extra.timer = 30;
            } else if ((data->status & BAL_KACCHE_STUNNED) == 0 && (data->status & BAL_KACCHE_AWAKE) != 0) {
                if (data->damageTaken > (short)stats->hitRadiusData.damageLimit) {
                    self->step = 4;
                    self->phase = 0;
                    self->animation = 5;
                    data->status |= BAL_KACCHE_STUNNED;
                } else {
                    data->damageTaken += lifeBefore - self->life;
                }
            }
        } else if (TryPlayerLiftEntity(self, 0) != 0 && (data->status & BAL_KACCHE_LIFTED) == 0) {
            data->status |= BAL_KACCHE_LIFTED;
        }
        g_balKaccheSleeperSteps[self->step](self);
    }
    if ((self->animationEvents & 1) != 0) {
        if (self->animation == 3) {
            PlaySoundAt(SOUND_BAL_KACCHE_DIVE_FLAP, &self->position.coordinates);
        } else {
            PlaySoundAt(SOUND_BAL_KACCHE_FLAP, &self->position.coordinates);
        }
    }
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    if ((data->status & BAL_KACCHE_DYING) == 0) {
        hitCenter.x = self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units - 46;
        hitCenter.z = self->position.components.z.parts.units;
        AddHitSphere(&hitCenter.x, &data->hit,
                     ((uint32_t)self->index << 24 | HIT_CLASS_ENEMY) | stats->hitStrength << 9 | 0x25,
                     stats->contactDamage | HIT_BODY);
        return;
    }
    if (data->extra.timer != 0) {
        hitCenter.x = self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units - 46;
        hitCenter.z = self->position.components.z.parts.units;
        AddHitSphere(&hitCenter.x, &data->hit,
                     ((uint32_t)self->index << 24 | HIT_CLASS_ENEMY) | stats->hitStrength << 9 | 0x25,
                     stats->contactDamage | HIT_TOUCH);
        data->extra.timer--;
    }
}

/* 0x800F365C */
void BalKacche_Sleeper_WaitThenApproach(Actor *self)
{
    short targetPitch;
    int heading;
    EntityPosition aimPoint;
    BalKaccheData *data = (BalKaccheData *)&self->data;
    switch (self->phase) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting == 1) {
                self->phase++;
                data->extra.timer = 20;
                self->animation = 0;
                self->rotation.pitch = -216;
                data->status |= BAL_KACCHE_AWAKE;
            }
            break;
        case 1:
            if (data->extra.timer != 0) {
                data->extra.timer--;
                if (self->rotation.pitch < 0) {
                    self->rotation.pitch += 8;
                } else {
                    self->rotation.pitch = 0;
                }
            } else {
                self->phase++;
            }
            if (self->velocity.z > -256) {
                self->velocity.z -= self->acceleration.z;
            } else {
                self->velocity.z = -256;
            }
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading + ANGLE_180, 0, 0,
                                  self->velocity.z);
            break;
        case 2:
            if (self->rotation.pitch < 0) {
                self->rotation.pitch += 8;
            } else {
                self->rotation.pitch = 0;
            }
            if (self->velocity.z > 0) {
                self->velocity.z = 0;
                self->phase++;
            } else {
                self->velocity.z += self->acceleration.z;
            }
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, (short)heading, 32);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading + ANGLE_180, 0, 0,
                                  self->velocity.z);
            BalKacche_MoveWithCollision(self);
            break;
        case 3:
            if ((signed char)self->spawn.settings.spawnSetting == 2) {
                self->step = 3;
                self->phase = 0;
                if ((short)(data->homeHeading & 0x400) != 0) {
                    self->subPhase = 0;
                } else {
                    self->subPhase = 1;
                }
                break;
            }
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, (short)heading, 32);
            aimPoint = g_player.position.coordinates;
            aimPoint.y.parts.units -= 320;
            targetPitch = ANGLE_180 - GetPitchTo(&aimPoint, &self->position.coordinates);
            if ((short)(targetPitch - data->pitch) > 0) {
                data->pitch += 16;
            } else {
                data->pitch -= 16;
            }
            {
                EntityRotation *rotation;
                if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) > 832) {
                    if (self->velocity.z > 384) {
                        self->velocity.z -= self->acceleration.z;
                    } else {
                        self->velocity.z = -384;
                    }
                    rotation = &self->rotation;
                    self->rotation.pitch = data->pitch;
                    MovePositionByRotation(&self->position.coordinates, rotation, 0, 0, self->velocity.z);
                    rotation->pitch = 0;
                } else {
                    if (self->velocity.z < 0) {
                        self->velocity.z += self->acceleration.z;
                    } else {
                        self->velocity.z = 0;
                        self->step = 1;
                        self->phase = 0;
                    }
                    rotation = &self->rotation;
                    self->rotation.pitch = data->pitch;
                    MovePositionByRotation(&self->position.coordinates, rotation, 0, 0, self->velocity.z);
                    rotation->pitch = 0;
                }
                BalKacche_MoveWithCollision(self);
            }
            break;
    }
}

/* 0x800F3AF8 */
void BalKacche_Sleeper_ChargeAtPlayer(Actor *self)
{
    short a;
    EntityPosition aimPoint;
    BalKaccheData *data = (BalKaccheData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->phase++;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 3;
                self->phase++;
            }
            break;
        case 2:
            a = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, a, 32);
            aimPoint = g_player.position.coordinates;
            aimPoint.y.parts.units -= 192;
            a = ANGLE_180 - GetPitchTo(&aimPoint, &self->position.coordinates);
            if ((short)(a - data->pitch) > 0)
                data->pitch += 16;
            else
                data->pitch -= 16;
            if (self->velocity.z > 512) {
                self->velocity.z -= self->acceleration.z;
            } else {
                self->velocity.z = -512;
            }
            self->rotation.pitch = data->pitch;
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
            self->rotation.pitch = 0;
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 128) == 0) {
                self->phase++;
                data->extra.timer = 20;
            }
            break;
        case 3:
            if (self->velocity.z > 512) {
                self->velocity.z -= self->acceleration.z;
            } else {
                self->velocity.z = -512;
            }
            if (data->pitch < 0)
                data->pitch += 16;
            else
                data->pitch -= 16;
            self->rotation.pitch = data->pitch;
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
            self->rotation.pitch = 0;
            a = data->extra.timer;
            if (a == 0) {
                self->animation = 4;
                self->phase++;
                self->acceleration.x = 4;
            } else {
                data->extra.timer = a - 1;
            }
            break;
        case 4:
            if (self->velocity.z < 0) {
                self->velocity.z += self->acceleration.z;
            } else {
                self->velocity.z = 0;
                self->phase++;
                data->extra.timer = 45;
            }
            self->rotation.pitch = data->pitch;
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
            self->rotation.pitch = 0;
            break;
        case 5:
            if ((signed char)self->animationStatus < 0 && self->animation != 0) {
                self->animation = 0;
            }
            a = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, a, 32);
            a = data->extra.timer;
            if (a != 0) {
                data->extra.timer = a - 1;
            } else {
                self->step = 0;
                self->phase = 3;
            }
            break;
    }
    BalKacche_MoveWithCollision(self);
}

/* 0x800F483C */
void BalKacche_Patroller_ChargeAtPlayer(Actor *self)
{
    short a;
    EntityPosition aimPoint;
    BalKaccheData *data = (BalKaccheData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->phase++;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 3;
                self->phase++;
            }
            break;
        case 2:
            a = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, a, 32);
            aimPoint = g_player.position.coordinates;
            aimPoint.y.parts.units -= 192;
            a = ANGLE_180 - GetPitchTo(&aimPoint, &self->position.coordinates);
            if ((short)(a - data->pitch) > 0)
                data->pitch += 16;
            else
                data->pitch -= 16;
            if (self->velocity.z > 512) {
                self->velocity.z -= self->acceleration.z;
            } else {
                self->velocity.z = -512;
            }
            self->rotation.pitch = data->pitch;
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
            self->rotation.pitch = 0;
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 128) == 0) {
                self->phase++;
                data->extra.timer = 20;
            }
            break;
        case 3:
            if (self->velocity.z > 512) {
                self->velocity.z -= self->acceleration.z;
            } else {
                self->velocity.z = -512;
            }
            if (data->pitch < 0)
                data->pitch += 16;
            else
                data->pitch -= 16;
            self->rotation.pitch = data->pitch;
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
            self->rotation.pitch = 0;
            a = data->extra.timer;
            if (a == 0) {
                self->animation = 4;
                self->phase++;
                self->acceleration.x = 4;
            } else {
                data->extra.timer = a - 1;
            }
            break;
        case 4:
            if (self->velocity.z < 0) {
                self->velocity.z += self->acceleration.z;
            } else {
                self->velocity.z = 0;
                self->phase++;
                data->extra.timer = 45;
            }
            self->rotation.pitch = data->pitch;
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
            self->rotation.pitch = 0;
            break;
        case 5:
            if ((signed char)self->animationStatus < 0 && self->animation != 0) {
                self->animation = 0;
            }
            a = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, a, 32);
            a = data->extra.timer;
            if (a != 0) {
                data->extra.timer = a - 1;
                break;
            }
            aimPoint.x.value = data->homeX << 16;
            aimPoint.y.value = data->homeY << 16;
            aimPoint.z.value = data->homeZ << 16;
            if ((int)GetDistanceXZ(&g_player.position.coordinates, &aimPoint) < 1024) {
                self->animation = 6;
                self->step = 0;
                self->phase = 2;
            } else {
                self->animation = 6;
                self->step = 3;
                self->phase = 0;
            }
            break;
    }
    BalKacche_MoveWithCollision(self);
}

/* 0x800F43C0 */
void BalKacche_Patroller_PatrolThenApproach(Actor *self)
{
    short heading;
    EntityPosition home;
    short position[3];
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    switch (self->phase) {
        case 0:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            position[0] = self->position.components.x.parts.units;
            position[1] = self->position.components.y.parts.units;
            position[2] = self->position.components.z.parts.units;
            if (GetDistanceXZShort(&data->homeX, position) > 256) {
                self->phase++;
            }
            BalKacche_MoveWithCollision(self);
            home.x.value = data->homeX << 16;
            home.y.value = data->homeY << 16;
            home.z.value = data->homeZ << 16;
            if (GetDistanceXZ(&g_player.position.coordinates, &home) < 1024 ||
                (signed char)self->spawn.settings.spawnSetting != 0) {
                self->phase = 2;
            }
            break;
        case 1:
            position[0] = self->position.components.x.parts.units;
            position[1] = self->position.components.y.parts.units;
            position[2] = self->position.components.z.parts.units;
            heading = GetHeadingToShort(&data->homeX, position);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            home.x.value = data->homeX << 16;
            home.y.value = data->homeY << 16;
            home.z.value = data->homeZ << 16;
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &home, 128) != 0) {
                self->phase = 0;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            BalKacche_MoveWithCollision(self);
            if (GetDistanceXZ(&g_player.position.coordinates, &home) < 1024 ||
                (signed char)self->spawn.settings.spawnSetting != 0) {
                self->phase = 2;
            }
            break;
        case 2:
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 32);
            home = g_player.position.coordinates;
            home.y.parts.units -= 320;
            heading = ANGLE_180 - GetPitchTo(&home, &self->position.coordinates);
            if ((short)(heading - data->pitch) > 0)
                data->pitch += 16;
            else
                data->pitch -= 16;
            if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) > 832) {
                if (self->velocity.z > -384) {
                    self->velocity.z -= self->acceleration.z;
                } else {
                    self->velocity.z = -384;
                }
                self->rotation.pitch = data->pitch;
                MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
                self->rotation.pitch = 0;
            } else {
                if (self->velocity.z < 0) {
                    self->velocity.z += self->acceleration.z;
                } else {
                    self->velocity.z = 0;
                    self->step = 1;
                    self->phase = 0;
                }
                self->rotation.pitch = data->pitch;
                MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
                self->rotation.pitch = 0;
            }
            BalKacche_MoveWithCollision(self);
            break;
    }
}

/* 0x80106C50 */
CollisionShape g_balKaccheSleeperCollisionShape = {
    -80, 80, -80, 80, -80, 240,
};

/* 0x800EFCF0 */
void BalKacche_Sleeper_ReturnHomeAndSleep(Actor *self)
{
    EntityPosition goal;
    int angle;
    int delta;
    int collision;
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    if (self->subPhase != 0) {
        goal.x.value = data->homeX << 16;
        goal.y.value = data->homeY << 16;
        goal.z.value = self->position.components.z.value;
    } else {
        goal.x.value = data->homeX << 16;
        goal.y.value = data->homeY << 16;
        goal.z.value = data->homeZ << 16;
    }
    switch (self->phase) {
        case 0:
            angle = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, angle, 32);
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &goal, 128) != 0) {
                self->phase = 1;
                data->pitch = 0;
            }
            break;
        case 1:
            if ((data->status & BAL_KACCHE_TURNING) != 0) {
                if (TurnEntityToward((struct EntityBody *)self, data->targetHeading, 32) == 0) {
                    data->status &= ~BAL_KACCHE_TURNING;
                }
            } else {
                angle = GetHeadingTo(&goal, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, angle, 32);
                angle = ANGLE_180 - GetPitchTo(&goal, &self->position.coordinates);
                delta = angle - data->pitch;
                if (delta > 0) {
                    data->pitch += 16;
                } else {
                    data->pitch -= 16;
                }
            }
            if (GetDistanceXZ(&goal, &self->position.coordinates) > 256) {
                if (self->velocity.z > 384) {
                    self->velocity.z -= self->acceleration.z;
                } else {
                    self->velocity.z = -384;
                }
                self->rotation.pitch = data->pitch;
                MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
                self->rotation.pitch = 0;
            } else {
                if (self->velocity.z < -64) {
                    self->velocity.z += self->acceleration.z;
                } else {
                    self->velocity.z = -64;
                    self->phase++;
                }
                self->rotation.pitch = data->pitch;
                MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
                self->rotation.pitch = 0;
            }
            collision = BalKacche_MoveWithCollision(self);
            if ((data->contact & BAL_KACCHE_HIT_WALL) != 0) {
                angle = self->rotation.heading;
                ReflectAnglesOnCollision(&self->rotation, collision);
                data->targetHeading = self->rotation.heading;
                self->rotation.heading = angle;
                data->status |= BAL_KACCHE_TURNING;
            }
            break;
        case 2:
            if (GetDistanceXZ(&goal, &self->position.coordinates) > 32) {
                angle = GetHeadingTo(&goal, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, angle, 32);
                angle = ANGLE_180 - GetPitchTo(&goal, &self->position.coordinates);
                delta = angle - data->pitch;
                if (delta > 0) {
                    data->pitch += 16;
                } else {
                    data->pitch -= 16;
                }
                self->rotation.pitch = data->pitch;
                MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
                self->rotation.pitch = 0;
            } else {
                self->position.coordinates = goal;
                self->rotation.pitch = 0;
                self->rotation.heading = data->homeHeading;
                self->step = 0;
                self->phase = 0;
                self->spawn.settings.spawnSetting = 0;
                self->animation = 6;
                data->status &= ~BAL_KACCHE_AWAKE;
            }
            break;
    }
}

extern ActorFunc g_balKacchePatrollerStates[];

/* 0x800F3E38 */
void UpdateBalKacche_Patroller(Actor *self)
{
    /* Same as the sleeper update, with the patroller state table. */
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_balKacchePatrollerStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->status & 4) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
}

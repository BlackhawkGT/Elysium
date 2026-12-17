#include "frame_counter.h"
#include "bal_kacche.h"
#include "bal_kacche_defense_actions.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "angles.h"
#include "bal_kacche_callbacks.h"
#include "bal_kacche_defense_area.h"
#include "bal_kacche_license_test.h"
#include "entity_views.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "mammoo.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "reaverbot_functions.h"
#include "shop_menu.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_work_view.h"
#include "sound_names.h"
uint32_t BalKacche_MoveWithCollision();
void BalKacche_SpawnMothSporeCloudGroup();


/* 0x800F46BC */
void BalKacche_Patroller_SprayPlayerWithSpores(Actor *self)
{
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    EntityPosition homePosition;
    uint32_t angle;
    switch (self->phase) {
        case 0:
            self->animation = 1;
            self->phase++;
            break;
        case 1:
            if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 1024) {
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 64) != 0) {
                    if (self->animationFrame == 4)
                        BalKacche_SpawnMothSporeCloudGroup(self);
                } else {
                    angle = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((struct EntityBody *)self, angle, 32);
                }
                if ((g_playerStateBits & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) != 0) {
                    self->step = 2;
                    self->phase = 0;
                    self->spawn.settings.spawnSetting = 0;
                    return;
                }
            } else {
                homePosition.x.value = data->homeX << 16;
                homePosition.y.value = data->homeY << 16;
                homePosition.z.value = data->homeZ << 16;
                if (GetDistanceXZ(&g_player.position.coordinates, &homePosition) < 1024 ||
                    (signed char)self->spawn.settings.spawnSetting != 0) {
                    self->animation = 0;
                    self->step = 0;
                    self->phase = 2;
                } else {
                    self->animation = 0;
                    self->step = 3;
                    self->phase = 0;
                }
                return;
            }
            break;
    }
}

/* 0x800F40D8 */
void BalKacche_Patroller_RunStep(Actor *self)
{
    BalKaccheData *data = (BalKaccheData *)&self->data;
    EntityStats *stats;
    short lifeBefore;
    short sphereCenter[3];
    stats = g_entityStats[self->type] + self->variant * 2 + self->statsRow;
    data->contact = 0;
    if (data->damageTaken != 0 && (g_frameCounter & 1) != 0) {
        data->damageTaken--;
    }
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0 && (data->status & BAL_KACCHE_DYING) == 0) {
        lifeBefore = self->life;
        self->spawn.settings.spawnSetting = 1;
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
    g_balKacchePatrollerSteps[self->step](self);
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
        sphereCenter[0] = self->position.components.x.parts.units;
        sphereCenter[1] = self->position.components.y.parts.units - 46;
        sphereCenter[2] = self->position.components.z.parts.units;
        AddHitSphere(sphereCenter, &data->hit,
                     ((uint32_t)self->index << 24 | HIT_CLASS_ENEMY) | stats->hitStrength << 9 | 0x25,
                     stats->contactDamage | HIT_BODY);
    } else if (data->extra.timer != 0) {
        sphereCenter[0] = self->position.components.x.parts.units;
        sphereCenter[1] = self->position.components.y.parts.units - 46;
        sphereCenter[2] = self->position.components.z.parts.units;
        AddHitSphere(sphereCenter, &data->hit,
                     ((uint32_t)self->index << 24 | HIT_CLASS_ENEMY) | stats->hitStrength << 9 | 0x25,
                     stats->contactDamage | HIT_TOUCH);
        data->extra.timer--;
    }
}

/* 0x800F26B8 */
void BalKacche_Patroller_FlyHome(Actor *self)
{
    EntityPosition goal;
    int angle;
    int delta;
    int collision;
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    goal.x.value = data->homeX << 16;
    goal.y.value = data->homeY << 16;
    goal.z.value = data->homeZ << 16;
    switch (self->phase) {
        case 0:
            angle = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, angle, 32);
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &goal, 128) != 0) {
                self->phase = 1;
                data->pitch = 0;
                self->velocity.z = -384;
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
            if (GetDistanceXZ(&goal, &self->position.coordinates) < 1024) {
                if (self->velocity.z < -128) {
                    self->velocity.z += self->acceleration.z;
                } else {
                    self->velocity.z = -128;
                    self->step = 0;
                    self->phase = 0;
                }
                self->rotation.pitch = data->pitch;
                MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
                self->rotation.pitch = 0;
            } else {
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
    }
}

/* 0x800F16F4 */
void BalKacche_Patroller_Init(Actor *self)
{
    uint8_t areaSignal;
    uint16_t life;
    int attached;
    BalKaccheData *data = BAL_KACCHE_DATA(self);
    attached = AttachEntityModelVariant(self, g_balKacchePatrollerVariants + self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    life = (g_entityStats[self->type] + g_balKacchePatrollerVariants[self->variant] * 2 + self->statsRow)->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_balKacchePatrollerCollisionShape;
    *(uint32_t *)&self->velocity = 0;
    self->extraCollisionShapes = g_balKacchePatrollerExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->velocity.z = -128;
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
    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        self->step = 0;
    } else {
        self->step = 6;
        self->velocity.y = -128;
        data->extra.timer = 40;
    }
    self->phase = 0;
}

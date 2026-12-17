#include "ps1_libgte.h"
#include "engurbot_motion.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "engurbot_glyde_car.h"
#include "engurbot_callbacks.h"
#include "entity.h"
#include "entity_views.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "life_and_energy.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EC25C */
void Engurbot_Init(Actor *self)
{
    EngurbotData *data = ENGURBOT_DATA(self);
    uint8_t *variant;
    uint32_t result;
    int life;
    variant = &self->statsRow;
    result = AttachEntityModelVariant(self, variant);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 4;
    self->previousAnimation = ANIMATION_NONE;
    data->animationFrame = 0;
    life = g_entityStats[self->type][self->statsRow].life << 3;
    self->maxLife = life;
    self->life = life;
    data->hitsToStagger = g_entityStats[self->type][self->statsRow].stunDamage;
    self->collisionShape = g_engurbotCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->hit.flags = 0;
    data->swayAngle = 0;
    data->bobAngle = 0;
    data->spawnCounter = 0;
    data->spinSpeed = 32;
    data->statusData.status = 0;
    data->timer = 0;
    self->state = 1;
    self->step = 0;
}

/* 0x800EC7E8 */
void Engurbot_ExplodeAndDropPickups(Actor *self)
{
    PartPosition *partPosition;
    Model *explosion;
    EntityStats *stats;
    EngurbotData *data = ENGURBOT_DATA(self);
    switch (self->phase) {
        case 0:
            partPosition = GetModelPartPosition(self, 0);
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = partPosition->x;
                explosion->position.components.y.parts.units = partPosition->y;
                explosion->position.components.z.parts.units = partPosition->z;
                explosion->spawn.values.spawnValue = 0x60;
                explosion->spawn.values.spawnValue2 = 0x1e;
            }
            self->phase++;
            data->timer = 30;
            if (self->statsRow != 0) {
                stats = g_entityStats[self->type];
                stats += self->statsRow;
                DropPickups(&self->position.coordinates, stats->dropTable);
            }
            CountEnemyDefeat();
            break;
        case 1:
            if ((data->timer & 1) != 0) {
                self->tint = 0x421f;
            }
            if (data->timer == 0) {
                self->state = 2;
                return;
            }
            data->timer--;
            return;
    }
}

/* 0x800ED1BC */
void DarkEngurbot_RecoverFromStagger(Actor *self)
{
    uint8_t waitTime;
    EngurbotData *data = ENGURBOT_DATA(self);
    if ((signed char)self->animationStatus < 0) {
        waitTime = g_entityStats[self->type]->stunDamage;
        data->hitsToStagger = (uint16_t)waitTime;
        data->statusData.status ^= 2;
        self->animation = 4;
        data->animationFrame = 0;
        self->step = 1;
    }
}

/* 0x800EC944 */
void Engurbot_RecoverFromStagger(Actor *self)
{
    uint8_t waitTime;
    EngurbotData *data = ENGURBOT_DATA(self);
    if ((signed char)self->animationStatus < 0) {
        waitTime = g_entityStats[self->type]->stunDamage;
        data->hitsToStagger = (uint16_t)waitTime;
        data->statusData.status ^= 2;
        self->animation = 4;
        data->animationFrame = 0;
        self->step = 0;
    }
}

/* 0x800ECB64 */
void DarkEngurbot_HoverAndDropHorokkos(Actor *self)
{
    short heightAboveFloor = 0;
    int heading;
    short swayX;
    short bobY;
    EntityPosition floorPosition;
    EngurbotData *data = ENGURBOT_DATA(self);
    if (self->phase < 2) {
        heightAboveFloor = GetEntityFloorHeight(self) - self->position.components.y.parts.units;
        if (heightAboveFloor < 750) {
            self->velocity.y = -160;
        } else if (heightAboveFloor > 850) {
            self->velocity.y = 160;
        } else {
            self->velocity.y = 0;
        }
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
    }
    switch (self->phase) {
        case 0:
            data->swayAngle = (data->swayAngle + 102) & ANGLE_MASK;
            swayX = (short)rsin(data->swayAngle) >> 4;
            /* The ! applies before the mask, so this test is always false and only the second branch runs. */
            if (!data->statusData.status & 0x100) {
                if (data->bobAngle > 1023) {
                    data->statusData.status |= 0x100;
                } else {
                    data->bobAngle = (data->bobAngle + 102) & ANGLE_MASK;
                }
            } else {
                if (data->bobAngle < 0) {
                    data->statusData.status ^= 0x100;
                } else {
                    data->bobAngle = (data->bobAngle - 102) & ANGLE_MASK;
                }
            }
            data->bobAngle = (data->bobAngle + 204) & ANGLE_MASK;
            data->spawnCounter += 8;
            if (data->spawnCounter >= 10) {
                data->bobAngle += 1;
                data->spawnCounter %= 10;
            }
            bobY = (short)rsin(data->bobAngle) >> 4;
            MoveEntityLocal((struct EntityBody *)self, swayX, bobY, self->velocity.z);
            if (!(self->engineFlags & ENGINE_OUT_OF_VIEW)) {
                self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
                data->timer = 600;
                self->phase++;
            }
            break;
        case 1:
            if (!(self->engineFlags & ENGINE_OUT_OF_VIEW)) {
                if (data->timer != 0) {
                    data->timer--;
                } else if ((signed char)self->animationPose == 10 || (signed char)self->animationPose == 30) {
                    self->phase = 5;
                    data->statusData.status |= 0x80;
                }
                /* Dead code - this floor-position copy goes unused; the call reads the actor instead. */
                floorPosition = self->position.coordinates;
                floorPosition.y.parts.units = heightAboveFloor;
                if ((signed char)Engurbot_IsFloorCellTargetable(self) == 0 &&
                    GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 1500) {
                    self->phase = 3;
                    self->animation = 0;
                    data->statusData.status |= ENGURBOT_STAGGERED;
                    data->animationFrame = 0;
                }
            }
            data->swayAngle = (data->swayAngle + 102) & ANGLE_MASK;
            swayX = (short)rsin(data->swayAngle) >> 4;
            data->bobAngle = (data->bobAngle + 204) & ANGLE_MASK;
            data->spawnCounter += 8;
            if (data->spawnCounter >= 10) {
                data->bobAngle += 1;
                data->spawnCounter %= 10;
            }
            bobY = (short)rsin(data->bobAngle) >> 4;
            MoveEntityLocal((struct EntityBody *)self, swayX, bobY, self->velocity.z);
            break;
        case 2:
            if (data->timer != 0) {
                MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
                self->velocity.y += self->acceleration.y;
                data->timer--;
                self->rotation.heading += data->spinSpeed;
                if (data->spinSpeed < 512) {
                    data->spinSpeed += 8;
                }
            } else {
                self->state = 2;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                if (data->statusData.status & ENGURBOT_HOROKKO_DROPPED) {
                    self->velocity.z = 0;
                    self->phase = 5;
                    data->timer = 90;
                    data->statusData.status |= 0x80;
                    if (data->statusData.status & ENGURBOT_STAGGERED) {
                        data->statusData.status ^= ENGURBOT_STAGGERED;
                    }
                } else {
                    data->timer = 30;
                    self->phase++;
                    data->spawned = Engurbot_RollSpawnHorokko(self);
                }
            } else {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityTowardNoSnap((struct EntityBody *)self, heading, 64);
            }
            break;
        case 4:
            data->timer--;
            if (data->timer == 0) {
                self->animation = 1;
                data->statusData.status |= ENGURBOT_HOROKKO_DROPPED;
                data->animationFrame = 0;
                self->phase = 3;
            } else if (data->spawned != 0 && (data->timer & 1)) {
                Engurbot_SpawnEffectAroundPoint((const struct EntityPosition *)&self->position,
                                                (uint8_t)(data->timer / 2));
            }
            break;
        case 5:
            self->phase = 6;
            self->velocity.y = -160;
            self->velocity.z = 0;
            self->acceleration.y = -32;
            data->timer = 90;
            self->animation = 1;
            data->animationFrame = 25;
            break;
        case 6:
            self->rotation.heading += data->spinSpeed;
            if (data->spinSpeed < 256) {
                data->spinSpeed += 8;
            } else {
                self->phase = 2;
            }
            break;
    }
}

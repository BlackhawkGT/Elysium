#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "kalmare.h"
#include "machine_functions.h"
#include "machine_state_steps.h"
#include "machines_small.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_record.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800EE7B4 */
void Kalmare_SpawnGasCloud(Actor *self, KalmareData *data)
{
    uint16_t heading;
    SceneObject *spawned;
    spawned = CreateStageObject();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->spawnFlags |= 2;
        spawned->type = 0xb;
        spawned->variant = 0;
        spawned->position.components.x.value = self->position.components.x.value;
        spawned->position.components.y.value = self->position.components.y.value + 0x200000;
        spawned->position.components.z.value = self->position.components.z.value;
        spawned->rotation.pitch = 0;
        heading = self->rotation.heading;
        spawned->rotation.roll = 256;
        spawned->rotation.heading = heading;
        spawned->spawn.values.spawnValue = 48;
    }
}

/* 0x800EE54C */
uint32_t Kalmare_TickCountdown(Actor *self, KalmareData *data)
{
    if (data->countdown != 0) {
        data->tickTimerData.tickTimer--;
        if ((uint16_t)data->tickTimerData.tickTimer == 0) {
            ENTITY_SET_STATE(self, 2);
            ENTITY_START_PHASE(self, 1);
            return 1;
        }
        if ((data->tickTimerData.tickTimer & 7) == 0) {
            PlaySoundAt(SOUND_KALMARE_COUNTDOWN_TICK, &self->position.coordinates);
        }
    }
    return 0;
}

/* 0x800EE5C0 */
int Kalmare_UpdateSpeedByDistance(Actor *self, KalmareData *data)
{
    int distance;
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if (distance > -self->velocity.z + 192) {
        self->velocity.z -= 32;
        if (self->velocity.z < -768) {
            self->velocity.z = -768;
        }
    } else {
        self->velocity.z += 32;
        if (self->velocity.z > 0) {
            self->velocity.z = 0;
        }
    }
    return distance;
}

/* 0x800EDA50 */
void Kalmare_Init(Actor *self, KalmareData *data)
{
    int type;
    int life;
    uint32_t result;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    data->hoverAngle = 0;
    result = GetEntityFloorHeight(self);
    self->position.components.y.value = (result + 128) << 16;
    type = self->type;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    life = g_entityStats[type][self->variant].life;
    self->life = life;
    self->maxLife = life;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_kalmareCollisionShape;
    self->extraCollisionShapes = g_kalmareExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    data->countdown = 0;
    data->tickTimerData.tickTimer = 0;
    data->timer = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    self->state = 1;
    self->step = 4;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EE1B4 */
void Kalmare_CarryAndThrow(Actor *self, KalmareData *data)
{
    uint32_t verticalSpeed;
    uint32_t forwardSpeed;
    int result;
    LongVector velocity;
    switch (self->phase) {
        case 0:
            self->animation = 3;
            self->animationPose = 0;
            self->phase++;
        case 1:
            PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
            result = GetLiftedEntityRelease(self);
            if (result == 0) {
                break;
            }
            if (result == 1) {
                BuildOrientationFromVector(&velocity, 0, -384, -1024);
                self->velocity.x = 0;
                self->velocity.y = velocity.y;
                self->velocity.z = velocity.z;
            } else {
                self->velocity.x = 0;
                self->velocity.y = -256;
                self->velocity.z = -48;
            }
            self->previousPosition.x.value = self->position.components.x.value;
            self->previousPosition.y.value = self->position.components.y.value;
            self->acceleration.y = 64;
            self->airborne = 1;
            self->previousPosition.z.value = self->position.components.z.value;
            MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, 8192);
            self->phase++;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            self->rotation.pitch += 384;
            if ((data->hit.flags & (HIT_BODY | HIT_ARMOR)) == 0) {
                result = TestEntityMapCollision(self);
                if (result >= 0) {
                    break;
                }
            }
            MoveEntityWithMapCollision((struct EntityBody *)self);
            ENTITY_SET_STATE(self, 2);
            ENTITY_START_PHASE(self, 2);
            break;
    }
    Kalmare_TickCountdown(self, data);
}

extern void (*g_kalmareStates[])(Actor *self, KalmareData *data);

/* 0x800ED948 */
void UpdateKalmare(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_kalmareStates[self->state](self, KALMARE_DATA(self));
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800EE364 */
void Kalmare_RiseFromGround(Actor *self)
{
    uint32_t random;
    uint16_t floorHeight;
    Unit *dust;
    int i;
    switch (self->phase) {
        case 0:
            floorHeight = GetEntityFloorHeight(self);
            i = 0;
            do {
                dust = CreateCommonUnit();
                if (dust != 0) {
                    dust->flags = 1;
                    *(uint32_t *)&dust->type = 0x1e0003;
                    dust->spawnFlags |= SPAWN_LATE_UPDATE;
                    dust->position.x = self->position.components.x.parts.units;
                    dust->position.y = floorHeight;
                    dust->position.z = self->position.components.z.parts.units;
                    random = NEXT_RANDOM2();
                    dust->spawn.values.spawnValue = ((i << 9) + (random & 0x3ff)) & 0xfff;
                    dust->spawn.values.spawnValue2 = 0;
                }
                i++;
            } while (i < 8);
            self->velocity.y = -1024;
            self->acceleration.y = 64;
            PlaySoundAt(SOUND_RISE_FROM_GROUND, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y >= 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            return;
    }
}

/* 0x800EDB5C */
void Kalmare_RunStep(Actor *self, KalmareData *data)
{
    uintptr_t value;
    EntityStats **stats;
    EntityStats *row;
    uint32_t hitClass;
    uint32_t hitKind;
    ShortVector hitCenter;
    value = (uintptr_t)GetMapCellAt(&self->position.coordinates);
    if (value == 0) {
        RemoveActor(self);
        return;
    }
    g_kalmareSteps[self->step](self, data);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        hitCenter.x = self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units;
        hitCenter.z = self->position.components.z.parts.units;
        if (self->step != 3) {
            hitClass = HIT_CLASS_ENEMY;
            hitKind = (((self->life < 0) - 1) & 0x10000) + 0x10000;
        } else {
            hitClass = 0x200000;
            hitKind = HIT_FROM_PLAYER;
        }
        stats = g_entityStats;
        row = stats[self->type] + self->statsRow;
        AddHitSphere(&hitCenter.x, &data->hit,
                     ((uint32_t)self->index << 24) | hitClass | ((uint32_t)row->hitStrength << 9) | 0xc,
                     hitKind | row->contactDamage);
        if (data->countdown != 0 && ((uint16_t)data->tickTimerData.tickTimer & 1) != 0) {
            self->tint = 0x1f;
        }
    }
}

/* 0x800EDE1C */
void Kalmare_WaitForPlayer(Actor *self, KalmareData *data)
{
    uint32_t playerDistance;
    int damageResult;
    playerDistance = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)&g_player);
    if (playerDistance < 2560) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    damageResult = Kalmare_ApplyDamage(self, &data->hit.flags);
    if (damageResult != 0) {
        if (damageResult > 0) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        }
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800EE008 */
void Kalmare_SprayGas(Actor *self, KalmareData *data)
{
    int current;
    uint32_t result;
    int damageResult;
    Kalmare_TurnRelativeToPlayer(self, data);
    current = self->phase;
    switch ((uint8_t)current) {
        case 0:
            self->animation = 2;
            self->animationPose = 0;
            data->blinkTimer = 48;
            self->phase++;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            current = (uint8_t)data->blinkTimer - 1;
            data->blinkTimer = current;
            if ((uint8_t)current == 0) {
                self->animation = 4;
                self->animationPose = 0;
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((signed char)self->animationStatus == -1) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    Kalmare_UpdateSpeedByDistance(self, data);
    Kalmare_HoverAboveFloor(self, data);
    result = Kalmare_TickCountdown(self, data);
    if (result == 0) {
        if ((data->blinkTimer & 3) == 0 && self->phase < 2) {
            Kalmare_SpawnGasCloud(self, data);
        }
        result = TryPlayerLiftEntity(self, 0);
        if (result != 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
        damageResult = Kalmare_ApplyDamage(self, &data->hit.flags);
        if (damageResult != 0) {
            if (damageResult < 0) {
                ENTITY_START_STATE(self, 2);
            }
        }
    }
}

/* 0x800FB360 */
CollisionCylinder g_kalmareExtraCollisionShapes[1] = { { 0, 0, 0, 64, -128, 0 } };

/* 0x800EE718 */
void Kalmare_TurnRelativeToPlayer(Actor *self, void *unusedStateData)
{
    int delta;
    int turnSize;
    uint32_t headingToPlayer;
    int headingFromPlayer;
    Player *player = &g_player;
    headingFromPlayer = GetHeadingTo(&self->position.coordinates, &player->position.coordinates);
    headingToPlayer = headingFromPlayer - ANGLE_180;
    delta = ShortestAngleDelta12(self->rotation.heading, headingToPlayer);
    turnSize = abs(delta);
    if (turnSize > 64) {
        if (delta > 0) {
            self->rotation.heading += 64;
            return;
        }
        self->rotation.heading -= 64;
        return;
    }
    self->rotation.heading = headingToPlayer;
}

/* 0x800EDCC8 */
void Kalmare_Explode(Actor *self, KalmareData *data)
{
    Model *explosion;
    int spawnFlag;
    switch (self->phase) {
        case 0:
            DropPickups(&self->position.coordinates, g_entityStats[self->type][self->variant].dropTable);
            spawnFlag = 2;
            break;
        case 1:
            spawnFlag = 2;
            break;
        case 2:
            spawnFlag = 1;
            break;
        default:
            RemoveActor(self);
            return;
    }
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->spawnFlags |= spawnFlag;
        explosion->variant = 0;
        explosion->position = self->position;
        explosion->spawn.values.spawnValue = 256;
        explosion->spawn.values.spawnValue2 = 8;
    }
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->spawnFlags |= spawnFlag;
        explosion->type = 7;
        explosion->variant = 1;
        explosion->position = self->position;
        explosion->spawn.values.spawnValue = 512;
        explosion->spawn.values.spawnValue2 = 16;
    }
    RemoveActor(self);
}

/* 0x800EE650 */
void Kalmare_HoverAboveFloor(Actor *self, KalmareData *state)
{
    int height;
    int wave;
    int gap;
    state->hoverAngle = (state->hoverAngle + 1U) & 0x3f;
    height = GetEntityFloorHeight((EntityBody *)self);
    wave = (int32_t)((uint32_t)(int32_t)g_cosTable64[state->hoverAngle] << 7) >> 12;
    height = (uint32_t)height + (uint32_t)wave - 224U;
    gap = (uint32_t)height - (uint32_t)self->position.components.y.parts.units;
    if (gap < 0 ? (int)(0U - (uint32_t)gap) > 16 : gap > 16) {
        if (gap > 0) {
            self->position.components.y.value += 0x100000;
        } else {
            self->position.components.y.value -= 0x100000;
        }
    } else {
        self->position.components.y.value = (uint32_t)height << 16;
    }
    MoveEntityWithMapCollision((EntityBody *)self);
}

/* 0x800EDE98 */
void Kalmare_FollowPlayer(Actor *self, KalmareData *data)
{
    int distance;
    int damageResult;
    Kalmare_TurnRelativeToPlayer(self, data);
    switch (self->phase) {
        case 0:
            data->timer = 384;
            self->animation = 0;
            self->animationPose = 0;
            self->phase++;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
    }
    distance = Kalmare_UpdateSpeedByDistance(self, data);
    Kalmare_HoverAboveFloor(self, data);
    if (Kalmare_TickCountdown(self, data) == 0) {
        if (TryPlayerLiftEntity(self, 0) != 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
        damageResult = Kalmare_ApplyDamage(self, &data->hit.flags);
        if (damageResult != 0) {
            if (damageResult > 0) {
                if (data->countdown == 0 && distance < 1024) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
            } else {
                ENTITY_START_STATE(self, 2);
                return;
            }
        } else {
            if (data->countdown == 0 && distance < 1024) {
                data->timer--;
                if (data->timer == 0) {
                    self->animation = 3;
                    self->animationPose = 0;
                    data->countdown = 1;
                    data->tickTimerData.tickTimer = 96;
                    return;
                }
            } else {
                data->timer = 384;
            }
        }
    }
}

/* 0x800EE4C8 */
int Kalmare_ApplyDamage(Actor *self, uint32_t *hit)
{
    int result;
    int damage = *hit & HIT_DAMAGE;
    if ((*hit & HIT_FROM_PLAYER) != 0 && damage != 0) {
        result = 1;
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (AddEntityLife(self, -damage)) {
            result = -1;
        }
    } else {
        result = 0;
    }
    return result;
}

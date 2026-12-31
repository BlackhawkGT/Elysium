#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_arm_spin_work.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "galgalfummi_pose_work.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "koni.h"
#include "koni_states.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "mammoo.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "roll.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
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
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"

/* 0x800FB180, 0x800FB1A8, 0x800FB398, 0x800FB3BC, 0x80100A70 */
int16_t g_koniHopMoveByFrame[16] = {
    -320, -250, -170, -110, -30, 30, 110, 170, 250, 320, -250, -150, -60, 60, 150, 250,
};

extern ActorFunc g_koniLiftedPhases[];

/* 0x800F1C14 */
void Koni_Explode(Actor *self)
{
    uint8_t phase;
    Model *effect;
    KoniData *data = KONI_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            effect = CreateCommonModel();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 7;
                effect->variant = 0;
                effect->spawnFlags |= 2;
                effect->position.components.x.parts.units = self->position.components.x.parts.units;
                effect->position.components.y.parts.units = self->position.components.y.parts.units - 88;
                effect->position.components.z.parts.units = self->position.components.z.parts.units;
                effect->spawn.values.spawnValue = 0xa4;
                effect->spawn.values.spawnValue2 = 0;
            }
            self->phase++;
            break;
        case 1:
            self->flags = self->flags & ~ENTITY_VISIBLE;
            data->homeZData.extra.timer = 10;
            self->phase++;
            return;
        case 2:
            if (data->homeZData.extra.timer != 0) {
                data->homeZData.extra.timer--;
                return;
            }
            self->state = 2;
            return;
    }
}

/* 0x800F1A80 */
void Koni_HeldByPlayer(Actor *self)
{
    KoniData *data = KONI_DATA(self);
    Player *player = &g_player;
    uint32_t release;
    LongVector throwVelocity;
    uint16_t speed;
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -640, -1024);
            self->velocity.x = 0;
            speed = throwVelocity.y;
            self->velocity.y = speed;
            speed = throwVelocity.z;
            self->velocity.z = speed;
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
        *(volatile uint8_t *)&self->phase = 1;
        data->status = (data->status | KONI_THROWN | KONI_DEFEATED | KONI_FALLING) & ~KONI_LIFTED;
        Koni_FlyAfterThrow(self);
    }
}

/* 0x800F20D4 */
void Koni_MoveAroundNeighbor(Actor *self)
{
    KoniData *data = KONI_DATA(self);
    int moveFlags;
    EntityBody *partner;
    int flankHeading;
    uint32_t collision;
    partner = (EntityBody *)GetEntityFromLink(data->nearbyLink);
    if (self->phase == 0) {
        ChooseRelativeMoveDirection(self, &data->nearbyLink);
    }
    moveFlags = data->nearbyLink;
    if ((moveFlags & RELATIVE_MOVE_FLANK) != 0) {
        flankHeading = GetFlankHeading(self, partner, &data->nearbyLink, 512);
        data->homeZData.extra.targetHeading = (short)flankHeading;
        TurnEntityToward((struct EntityBody *)self, (int)(short)flankHeading, 32);
    }
    if ((moveFlags & RELATIVE_MOVE_SPEED_UP) != 0) {
        self->acceleration.z = 32;
        self->velocity.z += 32;
        if (896 < self->velocity.z) {
            self->velocity.z = 896;
        }
    }
    if ((moveFlags & RELATIVE_MOVE_SLOW_DOWN) != 0) {
        self->acceleration.z = 32;
        self->velocity.z -= 32;
        if (self->velocity.z < 256) {
            self->velocity.z = 256;
        }
    }
    if ((signed char)partner->flags == 0) {
        self->step = 3;
        self->phase = 0;
    } else if (data->homeZData.extra.timer == 0) {
        self->step = 3;
        self->phase = 0;
    } else {
        data->homeZData.extra.timer--;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -(int)self->velocity.z);
    collision = Koni_MoveWithCollision(self);
    if ((data->wallHits & KONI_OFF_LEDGE) != 0) {
        self->step = 4;
        self->phase = 0;
        self->airborne = 1;
        data->status |= KONI_FALLING;
        return;
    }
    if ((data->wallHits & KONI_HIT_WALL) != 0) {
        ReflectAnglesOnCollision(&self->rotation, collision);
        return;
    }
    if (self->variant < 2) {
        Koni_ChooseMoveByDistance(self);
        return;
    }
    Koni_ReactToDrillBonAndHoverGustaff(self);
}

/* 0x800F2988 */
void Koni_HeldUntilLaunched(Actor *self)
{
    struct {
        LongVector orientResult;
        EntityPosition target;
    } points;
    int settings;
    int flags;
    int moving;
    KoniData *data = KONI_DATA(self);
    flags = self->spawn.spawnSettings & 0x0c000000;
    moving = flags != 0;
    switch (self->phase) {
        case 0:
            if (moving) {
                if ((self->spawn.settings.spawnSetting4 & 4) != 0) {
                    self->phase = 1;
                    self->animation = 7;
                }
                return;
            }
            break;
        case 1:
            settings = self->spawn.settings.spawnSetting4;
            if ((settings & 0x10) != 0) {
                if ((settings & 0x20) != 0) {
                    points.target.x.value = g_player.position.components.x.value;
                    points.target.y.value = g_player.position.components.y.value;
                    points.target.z.value = g_player.position.components.z.value;
                    self->velocity.x = 0;
                    self->velocity.y = CalcArcSpeedY(&self->position.coordinates, &points.target, 1536, 64, -1);
                    self->velocity.z = -1536;
                } else {
                    BuildOrientationFromVector(&points.orientResult, 0, -640, -1024);
                    self->velocity.x = 0;
                    self->velocity.y = points.orientResult.y;
                    self->velocity.z = points.orientResult.z;
                }
                self->acceleration.y = 64;
                self->airborne = 0;
                self->step = 1;
                self->phase = 1;
                data->status = (data->status | KONI_THROWN | KONI_DEFEATED | KONI_FALLING) & ~KONI_LIFTED;
                Koni_FlyAfterThrow(self);
                return;
            }
            if (moving)
                return;
            break;
        default:
            return;
    }
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->acceleration.y = 64;
    self->airborne = 0;
    self->step = 2;
    self->phase = 0;
    data->status |= KONI_DEFEATED;
}

/* 0x800F22B4 */
void Koni_StaggerAfterDamage(Actor *self)
{
    uint16_t hopCount;
    KoniData *data = KONI_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            (self->phase)++;
            self->velocity.y = -1040;
            self->acceleration.y = 160;
            self->velocity.z = -101;
            return;
        case 1:
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            data->status |= KONI_FALLING;
            self->airborne = 1;
            Koni_MoveWithCollision(self);
            if ((data->wallHits & KONI_LANDED) != 0) {
                self->velocity.y = -976;
                self->acceleration.y = 240;
                ++self->phase;
                hopCount = self->phase;
                self->velocity.z = -69;
                if (hopCount == 2) {
                    self->animation = 8;
                    return;
                }
            }
            break;
        case 3:
            *(volatile uint8_t *)&self->animation = 4;
            self->animation = 9;
            (self->phase)++;
            if (2 > self->variant) {
                data->homeZData.extra.timer = 60;
            } else {
                data->homeZData.extra.timer = 180;
            }
            self->spawn.settings.spawnSetting4 |= 2;
            return;
        case 4:
            if (data->homeZData.extra.timer != 0) {
                data->homeZData.extra.timer--;
                self->rotation.heading += 64;
                data->spin += 128;
                return;
            }
            self->animation = 0;
            self->step = 0;
            self->phase = 0;
            self->spawn.settings.spawnSetting4 &= 0xfd;
            data->status &= ~KONI_POUNCING;
            self->rotation.roll = 0;
    }
}

/* 0x800F1B64 */
void Koni_FlyAfterThrow(Actor *self)
{
    KoniData *data = KONI_DATA(self);
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if ((data->hit.flags & HIT_BODY) != 0) {
        self->step = 2;
        self->phase = 0;
        return;
    }
    Koni_MoveWithCollision(self);
    if ((data->wallHits & KONI_LANDED) != 0 || (data->wallHits & KONI_HIT_WALL) != 0) {
        self->step = 2;
        self->phase = 0;
        data->status |= KONI_DEFEATED;
    }
}

/* 0x800F1964 */
void Koni_HopInPlace(Actor *self)
{
    KoniData *data = KONI_DATA(self);
    data->status |= KONI_FALLING;
    self->airborne = 1;
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
    self->velocity.y += self->acceleration.y;
    self->rotation.heading += 64;
    Koni_MoveWithCollision(self);
    if ((data->wallHits & KONI_LANDED) != 0) {
        data->status &= ~KONI_FALLING;
        if (self->variant < 2) {
            Koni_ChooseMoveByDistance(self);
        } else {
            Koni_ReactToDrillBonAndHoverGustaff(self);
        }
        self->velocity.y = -384;
        self->acceleration.y = 72;
        PlaySoundAt(SOUND_KONI_JUMP, &self->position.coordinates);
    }
}

/* 0x800F1D24 */
void Koni_ChaseTarget(Actor *self)
{
    uint32_t result;
    uint32_t heading;
    KoniData *data = KONI_DATA(self);
    heading = GetHeadingTo(&((EntityBody *)data->target)->position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, (uint32_t)heading, 32);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -614);
    result = Koni_MoveWithCollision(self);
    if ((data->wallHits & KONI_OFF_LEDGE) != 0) {
        self->step = 4;
        self->phase = 0;
        self->airborne = 1;
        data->status |= KONI_FALLING;
        return;
    }
    if ((data->wallHits & KONI_HIT_WALL) != 0) {
        ReflectAnglesOnCollision(&self->rotation, result);
        return;
    }
    result = FindEntityInNearbyCells((EntityBody *)self, &data->nearbyLink, 0);
    if (result != 0) {
        self->step = 6;
        self->phase = 0;
        self->velocity.z = 614;
        data->homeZData.extra.timer = 20;
        return;
    }
    if (self->variant < 2) {
        Koni_ChooseMoveByDistance(self);
        return;
    }
    Koni_ReactToDrillBonAndHoverGustaff(self);
}

/* 0x800F1E3C */
void Koni_FallOffLedge(Actor *self)
{
    KoniData *data = KONI_DATA(self);
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
    self->velocity.y += self->acceleration.y;
    if (2816 < self->velocity.y) {
        self->velocity.y = 2816;
    }
    Koni_MoveWithCollision(self);
    if ((data->wallHits & KONI_LANDED) != 0) {
        if (1 < self->variant) {
            self->step = 2;
            self->phase = 0;
            data->status |= KONI_DEFEATED;
            return;
        }
        data->status &= ~KONI_FALLING;
        self->step = 0;
        self->phase = 0;
        self->animation = 0;
    }
}

/* 0x800F1F0C */
void Koni_PounceOnTarget(Actor *self)
{
    uint16_t floorHeight;
    KoniData *data = KONI_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            data->status |= KONI_POUNCING;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, -614);
            self->velocity.y += self->acceleration.y;
            if (2816 < self->velocity.y) {
                self->velocity.y = 2816;
            }
            Koni_MoveWithCollision(self);
            if ((data->wallHits & KONI_LANDED) != 0) {
                data->status &= ~(KONI_POUNCING | KONI_FALLING);
                self->animation = 3;
                self->phase++;
                self->velocity.y = -32;
                self->acceleration.y = 7;
            }
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 4;
                self->phase++;
                if (self->variant < 2) {
                    data->homeZData.extra.timer = 60;
                } else {
                    data->homeZData.extra.timer = 180;
                }
                self->spawn.settings.spawnSetting4 |= 2;
                floorHeight = GetEntityFloorHeight(self);
                self->position.components.y.parts.units = floorHeight;
                return;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, g_koniHopMoveByFrame[self->animationFrame], 0);
            break;
        case 2:
            if (data->homeZData.extra.timer != 0) {
                data->homeZData.extra.timer--;
                return;
            }
            self->step = 0;
            self->phase = 0;
            self->spawn.settings.spawnSetting4 &= 0xfd;
            self->animation = 0;
            data->status &= ~KONI_POUNCING;
            break;
    }
}

/* 0x800F2B34 */
uint32_t Koni_MoveWithCollision(Actor *self)
{
    int result;
    uint8_t savedIndex;
    uint32_t collision;
    KoniData *data = KONI_DATA(self);
    collision = 0;
    savedIndex = 0;
    if ((data->status & KONI_THROWN) != 0) {
        savedIndex = self->index;
        self->index = 0x10;
    }
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->wallHits |= KONI_HIT_WALL;
        }
    }
    result = GetEntityFloorHeight((EntityBody *)self);
    if ((data->status & KONI_FALLING) == 0) {
        if (32 < (int32_t)((uint32_t)result - (uint32_t)(int32_t)self->position.components.y.parts.units)) {
            data->wallHits |= KONI_OFF_LEDGE;
            if ((data->status & KONI_THROWN) != 0) {
                self->index = savedIndex;
            }
            return collision;
        }
        self->position.components.y.parts.units = (short)result;
    } else if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->wallHits |= KONI_LANDED;
    }
    if ((data->status & KONI_THROWN) != 0) {
        self->index = savedIndex;
    }
    return collision;
}

/* 0x800F2480 */
void Koni_WanderNearHome(Actor *self)
{
    KoniData *data = KONI_DATA(self);
    uint32_t result;
    int distance;
    EntityPosition home = {0}; /* original stack */
    TurnEntityToward((EntityBody *)self, (int)(signed char)self->spawn.settings.spawnSetting2 * 16, 32);
    MoveEntityLocal((EntityBody *)self, 0, 0, -614);
    home.x.parts.units = data->homeZData.extra.targetHeading;
    home.z.parts.units = data->homeZData.extra.timer;
    home.y.parts.units = self->position.components.y.parts.units;
    result = self->spawn.settings.spawnSetting3 * 16;
    distance = GetDistanceXZ(&home, &self->position.coordinates);
    if (distance > (int)result) {
        self->variant = 0;
        self->step = 0;
        self->phase = 0;
        self->animation = 0;
    }
    result = Koni_MoveWithCollision(self);
    if ((data->wallHits & KONI_HIT_WALL) != 0) {
        ReflectAnglesOnCollision(&self->rotation, result);
    }
}

/* 0x800F1380 */
void Koni_Init(Actor *self)
{
    KoniData *data = KONI_DATA(self);
    uint16_t life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    data->unusedStartupByte = 0;
    self->previousAnimation = ANIMATION_NONE;
    life = g_entityStats[self->type]->life;
    self->collisionShape = &g_koniCollisionShape;
    self->extraCollisionShapes = g_koniExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.y = -384;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->acceleration.y = 72;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    KONI_DATA(self)->hit.flags = 0;
    self->maxLife = life;
    self->life = life;
    data->status = 0;
    data->spin = 0;
    data->damageTaken = 0;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    if (self->variant == 1) {
        data->homeZData.extra.targetHeading = self->position.components.x.parts.units;
        data->homeZData.extra.timer = self->position.components.z.parts.units;
        self->position.components.y.parts.units = GetEntityFloorHeight(self);
        data->target = (uint8_t *)&g_player;
    } else if (self->variant == 2) {
        self->step = 10;
        self->airborne = 1;
        data->status |= KONI_FALLING;
        data->homeZData.extra.targetHeading = self->position.components.x.parts.units;
        data->homeZData.extra.timer = self->position.components.z.parts.units;
    } else {
        self->position.components.y.parts.units = GetEntityFloorHeight(self);
        data->target = (uint8_t *)&g_player;
    }
    MarkEntityCell((uint32_t)self->index, 0);
}

/* 0x800F2CDC */
void Koni_ChooseMoveByDistance(Actor *self)
{
    int distance;
    uint32_t result;
    signed char spawnHeading;
    KoniData *data = KONI_DATA(self);
    distance = GetDistanceXZ(&((EntityBody *)data->target)->position.coordinates, &self->position.coordinates);
    if (self->variant == 1) {
        if (distance < 2048) {
            self->step = 8;
            self->phase = 0;
            self->animation = 1;
            spawnHeading = self->spawn.settings.spawnSetting2;
            self->velocity.z = 614;
            result = NEXT_RANDOM2();
            self->rotation.heading = ((signed char)spawnHeading * 16 + g_koniWanderAngles[result & 7]) & ANGLE_MASK;
            return;
        }
    } else if (distance < 256) {
        result = IsInFacingArc((struct EntityBody *)self, &((EntityBody *)data->target)->position.coordinates, 384);
        if ((signed char)result != 0) {
            self->step = 5;
            self->phase = 0;
            self->animation = 2;
            self->velocity.y = -640;
            self->acceleration.y = 72;
            data->status |= KONI_FALLING;
            self->airborne = 1;
            data->status &= ~KONI_STOPPED_FLEEING;
            data->hopTimer = 0;
            data->hopCount = 0;
            return;
        }
    } else {
        if (self->variant == 2) {
            if (distance < 1536 && (data->status & KONI_STOPPED_FLEEING) == 0) {
                if ((signed char)IsInFacingArc((struct EntityBody *)self,
                                               &((EntityBody *)data->target)->position.coordinates, 384) != 0) {
                    self->step = 9;
                    self->phase = 0;
                    self->animation = 1;
                    self->velocity.z = 614;
                    data->status |= KONI_PICK_FLEE_HEADING;
                }
            } else if ((data->status & KONI_STOPPED_FLEEING) != 0) {
                self->step = 3;
                self->phase = 0;
                self->animation = 1;
                self->velocity.z = 614;
                data->hopTimer = 0;
                data->hopCount = 0;
            } else {
                self->step = 0;
                self->phase = 0;
                self->animation = 0;
                data->status &= ~KONI_STOPPED_FLEEING;
            }
            return;
        }
        if (distance < 1024) {
            if ((signed char)IsInFacingArc((struct EntityBody *)self,
                                           &((EntityBody *)data->target)->position.coordinates, 384) != 0) {
                self->step = 3;
                self->phase = 0;
                self->animation = 1;
                self->velocity.z = 614;
                data->hopTimer = 0;
                data->hopCount = 0;
            }
        } else {
            self->step = 0;
            self->phase = 0;
            self->animation = 0;
            data->hopTimer = 0;
            data->hopCount = 0;
        }
    }
}

/* 0x800F2550 */
void Koni_FleeFromTarget(Actor *self)
{
    uint32_t result;
    uint32_t targetHeading;
    KoniData *data = KONI_DATA(self);
    if ((data->status & KONI_PICK_FLEE_HEADING) != 0) {
        targetHeading = GetHeadingTo(&((EntityBody *)data->target)->position.coordinates, &self->position.coordinates);
        data->homeZData.extra.targetHeading = targetHeading + (g_koniFleeAngles[NEXT_RANDOM2() & 7] + ANGLE_180);
        self->rotation.heading = ((EntityBody *)data->target)->rotation.heading;
        data->homeZData.extra.timer = 60;
        data->status &= ~KONI_PICK_FLEE_HEADING;
    } else if (data->homeZData.extra.timer != 0) {
        --data->homeZData.extra.timer;
    } else {
        data->status |= KONI_PICK_FLEE_HEADING;
    }
    TurnEntityToward((EntityBody *)self, data->homeZData.extra.targetHeading, 32);
    MoveEntityLocal((EntityBody *)self, 0, 0, -614);
    result = Koni_MoveWithCollision(self);
    if ((data->wallHits & KONI_HIT_WALL) || (data->wallHits & KONI_OFF_LEDGE)) {
        if (data->wallHits & KONI_HIT_WALL) {
            ReflectAnglesOnCollision(&self->rotation, result);
        } else {
            self->rotation.heading += ANGLE_180;
            self->position.components.x.value = self->previousPosition.x.value;
            self->position.components.z.value = self->previousPosition.z.value;
        }
        if (data->hopTimer == 0) {
            data->hopTimer = 24;
            return;
        }
        ++data->hopCount;
        data->hopTimer = 24;
        if (1 < data->hopCount) {
            targetHeading =
                GetHeadingTo(&((EntityBody *)data->target)->position.coordinates, &self->position.coordinates);
            data->homeZData.extra.targetHeading = targetHeading;
            self->rotation.heading = targetHeading;
            data->hopTimer = 0;
            data->hopCount = 0;
            self->step = 3;
            self->phase = 0;
            data->status |= KONI_STOPPED_FLEEING;
        }
        return;
    }
    if (data->hopTimer != 0) {
        --data->hopTimer;
    }
    result = FindEntityInNearbyCells((EntityBody *)self, &data->nearbyLink, 0);
    if (result != 0) {
        self->step = 6;
        self->phase = 0;
        self->velocity.z = 614;
        data->homeZData.extra.timer = 20;
        return;
    }
    if (self->variant < 2) {
        Koni_ChooseMoveByDistance(self);
        return;
    }
    Koni_ReactToDrillBonAndHoverGustaff(self);
}

/* 0x800F05DC */
void Koni_ReactToDrillBonAndHoverGustaff(Actor *self)
{
    uint8_t *drillBon;
    uint8_t *hoverGustaff;
    uint8_t *target;
    signed char targetCount;
    signed char i;
    int distance;
    KoniData *data = KONI_DATA(self);
    target = 0;
    drillBon = 0;
    hoverGustaff = 0;
    targetCount = self->step == 0 ? 3 : 1;
    for (i = 0; i < 24; i++) {
        if (g_actors[i].type == 0x48) {
            drillBon = (uint8_t *)&g_actors[i];
        }
        if (g_actors[i].type == 0x51) {
            hoverGustaff = (uint8_t *)&g_actors[i];
        }
        if (drillBon != 0 && hoverGustaff != 0) {
            i = 24;
        }
    }
    for (i = 0; i < targetCount; i++) {
        if (self->step == 0) {
            switch (i) {
                case 0:
                    target = (uint8_t *)&g_player;
                    break;
                case 1:
                    target = drillBon;
                    break;
                case 2:
                    target = hoverGustaff;
                    break;
            }
        } else {
            target = data->target;
        }
        distance = GetDistanceXZ(&((EntityBody *)target)->position.coordinates, &self->position.coordinates);
        if (distance < 256 &&
            self->position.components.y.parts.units - ((EntityBody *)target)->position.components.y.parts.units < 128) {
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &((EntityBody *)target)->position.coordinates,
                                           384) != 0) {
                self->step = 5;
                self->phase = 0;
                self->animation = 2;
                self->velocity.y = -640;
                self->acceleration.y = 72;
                data->status |= KONI_FALLING;
                self->airborne = 1;
                data->status &= ~KONI_STOPPED_FLEEING;
                data->hopTimer = 0;
                data->hopCount = 0;
                data->target = target;
                return;
            }
        } else if (distance < 1536 && (data->status & KONI_STOPPED_FLEEING) == 0) {
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &((EntityBody *)target)->position.coordinates,
                                           384) != 0) {
                self->step = 9;
                self->phase = 0;
                self->animation = 1;
                self->velocity.z = 614;
                data->target = target;
                data->status |= KONI_PICK_FLEE_HEADING;
                return;
            }
        } else if (data->status & KONI_STOPPED_FLEEING) {
            self->step = 3;
            self->phase = 0;
            self->animation = 1;
            self->velocity.z = 614;
            data->hopTimer = 0;
            data->hopCount = 0;
            data->target = target;
            return;
        } else {
            self->step = 0;
            self->phase = 0;
            self->animation = 0;
            data->status &= ~KONI_STOPPED_FLEEING;
        }
    }
}

/* 0x800F1A44 */
void Koni_RunLiftedPhase(Actor *self)
{
    g_koniLiftedPhases[self->phase](self);
}

/* 0x800F1500 */
void Koni_RunStep(Actor *self)
{
    KoniData *data;
    EntityStats *stats;
    uint8_t status;
    int lifeBefore;
    ShortVector sphereCenter;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    data = KONI_DATA(self);
    stats = &g_entityStats[self->type][self->subtype];
    data->wallHits = 0;
    if (self->animation == 1 && (self->animationFrame == 4 || self->animationFrame == 9)) {
        PlaySoundAt(SOUND_KONI_STEP, &self->position.coordinates);
    }
    if ((g_frameCounter & 3) == 0 && data->damageTaken != 0) {
        --data->damageTaken;
    }
    /* The second test reads wallHits and status as one word. */
    if ((data->hit.flags & HIT_FROM_PLAYER) && !(self->spawn.settings.spawnSetting4 & 0xc) &&
        !(data->status & KONI_DEFEATED)) {
        self->tint = ENTITY_TINT_FLASH;
        lifeBefore = self->life;
        if (AddEntityLife(self, -(data->hit.flags & HIT_DAMAGE)) != 0) {
            self->step = 2;
            self->phase = 0;
            data->status |= KONI_DEFEATED;
            CountEnemyDefeat();
        } else {
            data->damageTaken += lifeBefore - self->life;
            if (self->step != 7 && data->damageTaken > stats->hitRadiusData.damageLimit) {
                self->step = 7;
                self->phase = 0;
                data->damageTaken = 0;
            }
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    } else if ((*(uint32_t *)&data->wallHits & ((KONI_LIFTED | KONI_DEFEATED) << 8)) == 0) {
        if (self->spawn.spawnSettings & 0x0c000000) {
            data->status |= KONI_LIFTED;
            self->rotation.roll = 0;
            self->step = 11;
            self->phase = 0;
            self->spawn.settings.spawnSetting4 |= 1;
        } else if (TryPlayerLiftEntity(self, 0) != 0) {
            data->status |= KONI_LIFTED;
            self->step = 1;
            self->rotation.roll = 0;
            self->phase = 0;
            self->animation = 6;
            self->spawn.settings.spawnSetting4 |= 1;
        }
    }
    g_koniSteps[self->step](self);
    if (self->variant == 2 && !(data->status & KONI_DEFEATED) && !(self->spawn.settings.spawnSetting4 & 0xc) &&
        !(data->status & KONI_THROWN) && self->position.components.y.parts.units >= 48) {
        self->step = 2;
        self->phase = 0;
        data->status |= KONI_DEFEATED;
    }
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    status = data->status;
    data->hit.flags = 0;
    if (status & KONI_DEFEATED) {
        sphereCenter.x = self->position.components.x.parts.units;
        sphereCenter.y = self->position.components.y.parts.units - 88;
        sphereCenter.z = self->position.components.z.parts.units;
        if (self->spawn.settings.spawnSetting4 & 0x20) {
            AddHitSphere(&sphereCenter.x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0x19)),
                         stats->stunDamage | (HIT_FROM_PLAYER | HIT_KNOCKDOWN));
        } else {
            AddHitSphere(&sphereCenter.x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x200019),
                         stats->stunDamage | (HIT_FROM_PLAYER | HIT_KNOCKDOWN));
        }
        return;
    }
    if (!(status & KONI_LIFTED)) {
        if (status & KONI_POUNCING) {
            sphereCenter.x = self->position.components.x.parts.units;
            sphereCenter.y = self->position.components.y.parts.units;
        } else {
            sphereCenter.x = self->position.components.x.parts.units;
            sphereCenter.y = self->position.components.y.parts.units - 88;
        }
        sphereCenter.z = self->position.components.z.parts.units;
        if (self->variant < 2) {
            AddHitSphere(&sphereCenter.x, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | ((uint32_t)stats->hitStrength << 9) | 0x19,
                         stats->contactDamage | HIT_BODY);
            return;
        }
        status = data->status;
        if (status & KONI_POUNCING) {
            AddHitSphere(&sphereCenter.x, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_OBJECT | ((uint32_t)stats->hitStrength << 9) | 0x19,
                         stats->contactDamage | (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN));
            return;
        }
        if (status & KONI_THROWN) {
            if (self->spawn.settings.spawnSetting4 & 0x20) {
                AddHitSphere(&sphereCenter.x, &data->hit,
                             (uint32_t)self->index << 24 | HIT_CLASS_OBJECT | ((uint32_t)stats->hitStrength << 9) |
                                 0x19,
                             stats->contactDamage | (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN));
            } else {
                AddHitSphere(&sphereCenter.x, &data->hit,
                             (uint32_t)self->index << 24 | 0x200000 | ((uint32_t)stats->hitStrength << 9) | 0x19,
                             stats->contactDamage | (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN));
            }
            return;
        }
        AddHitSphere(&sphereCenter.x, &data->hit,
                     (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | ((uint32_t)stats->hitStrength << 9) | 0x19,
                     stats->contactDamage | HIT_BODY);
    }
}

/* 0x800FB3C8 */
int16_t g_koniWanderHeadings[8] = {
    0, 512, 1024, 1536, 2048, 2560, 3072, 3584,
};

/* 0x800F2798 */
void Koni_DropInAndWander(Actor *self)
{
    int range;
    int distanceXZ;
    EntityPosition home = {0}; /* original stack */
    signed char wanderHeading;
    KoniData *data = (KoniData *)&self->data;
    switch (self->phase) {
        case 0:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
            self->velocity.y += self->acceleration.y;
            if (2816 < self->velocity.y) {
                self->velocity.y = 2816;
            }
            Koni_MoveWithCollision(self);
            if ((data->wallHits & KONI_LANDED) != 0) {
                data->status &= ~KONI_FALLING;
                self->animation = 1;
                g_randomSeed = (((g_randomSeed * 2 + (g_randomSeed >> 31)) + 1) ^ RANDOM_SEED_XOR);
                /* Only the low byte of the heading is kept, and it is always 0. */
                self->spawn.settings.spawnSetting2 = g_koniWanderHeadings[g_randomSeed & 7];
                g_randomSeed = (((g_randomSeed * 2 + (g_randomSeed >> 31)) + 1) ^ RANDOM_SEED_XOR);
                self->spawn.settings.spawnSetting3 = g_koniWanderRanges[g_randomSeed & 7];
                self->phase++;
            }
            break;
        case 1:
            wanderHeading = self->spawn.settings.spawnSetting2;
            TurnEntityToward((struct EntityBody *)self, wanderHeading << 4, 32);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -614);
            home.x.parts.units = data->homeZData.extra.targetHeading;
            home.z.parts.units = data->homeZData.extra.timer;
            home.y.parts.units = self->position.components.y.parts.units;
            range = self->spawn.settings.spawnSetting3 * 16;
            distanceXZ = GetDistanceXZ(&home, &self->position.coordinates);
            if (distanceXZ > range) {
                self->step = 0;
                self->phase = 0;
                self->animation = 0;
            }
            range = Koni_MoveWithCollision(self);
            if ((data->wallHits & KONI_HIT_WALL) != 0) {
                ReflectAnglesOnCollision(&self->rotation, range);
                return;
            }
            break;
    }
}

/* 0x800F124C */
void UpdateKoni(Actor *self)
{
    KoniData *data = KONI_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_koniStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    if (self->animation == 9) {
        g_poseParts[0].heading += data->spin;
    } else {
        data->spin = 0;
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}

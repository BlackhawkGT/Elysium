#include "angles.h"
#include "collision_functions.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_drache_drops.h"
#include "hit_record.h"
#include "machine_functions.h"
#include "machines_small.h"
#include "math_macros.h"
#include "models_misc.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "rush_mammoo_update.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "servbot_mole.h"
#include "servbot_mole_states.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F4BC4 */
void ServbotMole_Init(Actor *self)
{
    uint16_t life;
    int result;

    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = 0;
    self->animation = 0;
    life = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 48;
    self->collisionShape = &g_servbotMoleCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    g_servbotMoleData->statusData.status = 1;
    result = GetEntityFloorHeight(self);
    self->position.components.y.value = (result + 256) * 0x10000;
    self->rotation.pitch = -ANGLE_90;
    *(signed char *)&self->parts[0].display |= PART_HIDDEN;
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F6348 */
void ServbotMole_SpawnFloorEffect(Actor *self)
{
    Unit *dust;
    NEXT_RANDOM2();
    g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed & 0xfff, 64);
    dust = CreateCommonUnit();
    if (dust != 0) {
        dust->flags = 1;
        dust->type = 0;
        dust->spawnFlags |= 5;
        dust->variant = 7;
        dust->position.x = self->position.components.x.parts.units + (short)g_workPoint.result.x << g_mapScaleShift;
        dust->position.y = GetEntityFloorHeight((EntityBody *)self);
        dust->position.z = self->position.components.z.parts.units + (short)g_workPoint.result.z << g_mapScaleShift;
        dust->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 128;
    }
}

/* 0x800F4ACC */
void UpdateServbotMole(Actor *self)
{
    EntityPosition *position;
    g_servbotMoleData = (ServbotMoleData *)&self->data;
    position = &self->position.coordinates;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_servbotMoleData->headingToPlayer = (short)GetHeadingTo(&g_player.position.coordinates, position);
    g_servbotMoleData->playerDistance = GetDistanceXZ(position, &g_player.position.coordinates);
    g_servbotMoleStates[self->state](self);
}

/* 0x800F4CDC */
void ServbotMole_RunStep(Actor *self)
{
    if (ServbotMole_TakeHit(self) == 0xffffffff) {
        g_servbotMoleData->statusData.status |= 1;
        self->step = 9;
        ENTITY_RESET_PHASE(self);
    }
    UpdateOffscreenFlag(self, 0);
    g_servbotMoleSteps[self->step](self);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    g_poseParts[1].roll += g_frameCounter << 6;
    UpdateAnimationRootTransform(self);
    if ((g_servbotMoleData->statusData.status & 1) == 0) {
        ServbotMole_SetHitSphere(self, 0);
        return;
    }
    g_servbotMoleData->hit.flags = 0;
}

/* 0x800F4FC4 */
void ServbotMole_WaitAfterSurfacing(Actor *self)
{
    if (self->phase == 0 && --g_servbotMoleData->timer == 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* 0x80101224 */
ActorFunc g_servbotMoleStates[3] = { ServbotMole_Init, ServbotMole_RunStep, RemoveActorState };

/* 0x80101258 */
CollisionShape g_servbotMoleCollisionShape = { -80, 80, -128, 0, -80, 80 };

/* 0x800F60D4 */
uint32_t ServbotMole_StickToFloor(Actor *self, uint32_t collisionGroups)
{
    int floorHeight;
    int collision;
    self->mapCollision = 0;
    if ((signed char)self->airborne == 0) {
        floorHeight = FindFloorHeightAt(&self->position.coordinates, self->collisionShape,
                                        self->position.components.y.parts.units - self->previousPosition.y.parts.units,
                                        collisionGroups);
        if ((uint32_t)(floorHeight - self->position.components.y.parts.units + 60) <= 120) {
            self->position.components.y.value = floorHeight << 16;
        } else if (self->position.components.y.parts.units > floorHeight) {
            collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups);
            self->mapCollision = collision;
            if (collision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            return 1;
        }
    } else {
        /* The game passes no collision groups here. */
        collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups); /* PS1 wrap */
        self->mapCollision = collision;
        if ((collision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
        }
        return 2;
    }
    return 0;
}

/* 0x800F4E0C */
void ServbotMole_Surface(Actor *self)
{
    int floorHeight;
    uint32_t seed;
    switch (self->phase) {
        case 0:
            g_servbotMoleData->timer = 0;
            self->velocity.z = -160;
            self->phase++;
        case 1:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            floorHeight = GetEntityFloorHeight(self);
            if (self->position.components.y.parts.units <= floorHeight) {
                self->position.components.y.value = floorHeight << 16;
                self->phase++;
            } else if (self->position.components.y.parts.units - floorHeight < 128) {
                self->parts[0].display &= ~PART_HIDDEN;
                self->parts[2].display &= ~PART_HIDDEN;
            }
            ServbotMole_SpawnFloorEffect(self);
            ServbotMole_SpawnFloorEffect(self);
            return;
        case 2:
            if (++g_servbotMoleData->timer == 15) {
                self->pitchSpeed = 64;
                self->phase++;
                return;
            }
            break;
        case 3:
            self->rotation.pitch += self->pitchSpeed;
            if (self->rotation.pitch >= 0) {
                self->rotation.pitch = 0;
                seed = NEXT_RANDOM2();
                g_servbotMoleData->timer = (seed & 0x1f) + 30;
                g_servbotMoleData->statusData.status &= ~1;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F5ED0 */
void ServbotMole_ExplodeAndReleaseServbot(Actor *self)
{
    Actor *spawnedActor;
    Model *spawnedModel;
    switch (self->phase) {
        case 0:
            ServbotMole_StickToFloor(self, 2);
            PlaySoundAt(g_servbotMoleVoices[NEXT_RANDOM2() & 3] + 0x302, &self->position.coordinates);
            spawnedModel = CreateCommonModel();
            if (spawnedModel != 0) {
                spawnedModel->flags = ENTITY_ACTIVE;
                spawnedModel->spawnFlags |= 2;
                spawnedModel->type = 7;
                spawnedModel->subtype = 0;
                spawnedModel->variant = 0;
                spawnedModel->statsRow = 0;
                spawnedModel->position = self->position;
                *(uint16_t *)&spawnedModel->spawn.values.spawnValue = 256;
                if ((g_servbotMoleData->statusData.status & 2) != 0) {
                    spawnedModel->spawn.values.spawnValue2 = g_entityStats[self->type][self->statsRow].attackDamage;
                }
            }
            if ((int)self->mapCollision >= 0) {
                spawnedActor = CreateActor();
                if (spawnedActor != 0) {
                    spawnedActor->flags = ENTITY_ACTIVE;
                    spawnedActor->type = 0xb;
                    spawnedActor->spawnFlags |= 2;
                    spawnedActor->subtype = 0;
                    spawnedActor->variant = 3;
                    spawnedActor->statsRow = 0;
                    spawnedActor->position = self->position;
                    spawnedActor->rotation.heading = self->rotation.heading - ANGLE_180;
                    spawnedActor->spawn.removedFlag = &g_servbotMoleData->servbotRemoved;
                }
            }
            self->flags &= ~ENTITY_VISIBLE;
            self->phase++;
            break;
        case 1:
            if (g_servbotMoleData->servbotRemoved != 0) {
                *self->spawn.removedFlag = 0;
                ENTITY_START_STATE(self, 2);
            }
            break;
    }
}

/* 0x800F5310 */
void ServbotMole_SteerAroundEdge(Actor *self)
{
    uint32_t floorResult;
    int angleDiff;
    uint32_t random;
    EntityPosition previousPosition;
    switch (self->phase) {
        case 0:
            self->velocity.z = -128;
            random = NEXT_RANDOM2();
            g_servbotMoleData->timer = (random & 0xf) + 15;
            self->phase++;
        case 1:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            previousPosition = self->position.coordinates;
            floorResult = ServbotMole_StickToFloor(self, 2);
            if (floorResult == 2) {
                g_servbotMoleData->moveHeading = (short)GetHeadingTo(&previousPosition, &self->position.coordinates);
                if (ShortestAngleDelta12(self->rotation.heading, g_servbotMoleData->moveHeading) < 0) {
                    self->turnSpeed = 48;
                } else {
                    self->turnSpeed = -48;
                }
                self->phase++;
                break;
            }
            self->phase = 3;
            break;
        case 2:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            floorResult = ServbotMole_StickToFloor(self, 2);
            if (floorResult == 2) {
                self->rotation.heading += self->turnSpeed;
            } else {
                self->rotation.heading -= self->turnSpeed;
                self->phase++;
            }
            break;
        case 3:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            floorResult = ServbotMole_StickToFloor(self, 2);
            if (floorResult == 2) {
                random = NEXT_RANDOM2();
                g_servbotMoleData->timer = (random & 0xf) + 15;
            }
            angleDiff = ShortestAngleDelta12(g_servbotMoleData->moveHeading, g_servbotMoleData->headingToPlayer);
            if (--g_servbotMoleData->timer == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            } else {
                if (angleDiff < 0) {
                    angleDiff = -angleDiff;
                }
                if (angleDiff > 1024) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
        default:
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* 0x800F5D8C */
void ServbotMole_RecoilBack(Actor *self)
{
    int floorResult;
    uint32_t seed;
    switch (self->phase) {
        case 0:
            self->acceleration.z = -52;
            self->velocity.z = -self->velocity.z;
            self->phase++;
        case 1:
            if (self->velocity.z != 0) {
                self->velocity.z += self->acceleration.z;
                if (self->velocity.z <= 0) {
                    self->velocity.z = 0;
                }
            } else {
                seed = NEXT_RANDOM2();
                g_servbotMoleData->timer = (seed & 0xf) + 30;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            floorResult = ServbotMole_StickToFloor(self, 2);
            if (floorResult == 2) {
                self->tint = ENTITY_TINT_FLASH;
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                g_servbotMoleData->statusData.status |= 3;
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* 0x800F6494 */
void SpawnAnimatedSpriteAtRandomGroundSpot(Actor *self)
{
    Unit *dust;
    uint32_t random;
    NEXT_RANDOM2();
    g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed & 0xfff, 16);
    dust = CreateCommonUnit();
    if (dust != 0) {
        dust->flags = 1;
        dust->type = 0;
        dust->spawnFlags |= 5;
        dust->variant = 7;
        dust->position.x = (uint32_t)(self->position.components.x.parts.units + g_workPoint.parts.x) << g_mapScaleShift;
        dust->position.y = GetEntityFloorHeight((EntityBody *)self);
        dust->position.z = (uint32_t)(self->position.components.z.parts.units + g_workPoint.parts.z) << g_mapScaleShift;
        random = NEXT_RANDOM2();
        dust->spawn.values.spawnValue = (random & 0xf) + 64;
    }
}

/* 0x800F5020 */
void ServbotMole_TurnAndApproachPlayer(Actor *self)
{
    int result;
    int turnSpeed;
    switch (self->phase) {
        case 0:
            self->velocity.z = -128;
            self->turnSpeed = 48;
            self->phase++;
        case 1:
            turnSpeed = self->turnSpeed;
            result = TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, turnSpeed);
            if (result < 0) {
                if (-TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed) <=
                    turnSpeed) {
                    self->phase++;
                }
                break;
            } else {
                if (turnSpeed <
                    TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed)) {
                    break;
                }
            }
            self->phase++;
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed);
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            result = ServbotMole_StickToFloor(self, 2);
            if (g_servbotMoleData->playerDistance <= 1536) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            if (result == 2) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                break;
            }
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* 0x800F5198 */
void ServbotMole_UnusedTurnAndApproachPlayer(Actor *self)
{
    int result;
    int turnSpeed;
    switch (self->phase) {
        case 0:
            self->velocity.z = -128;
            self->turnSpeed = 48;
            self->phase++;
        case 1:
            turnSpeed = self->turnSpeed;
            result = TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, turnSpeed);
            if (result < 0) {
                if (-TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed) <=
                    turnSpeed) {
                    self->phase++;
                }
                break;
            } else {
                if (turnSpeed <
                    TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed)) {
                    break;
                }
            }
            self->phase++;
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed);
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            result = ServbotMole_StickToFloor(self, 2);
            if (g_servbotMoleData->playerDistance <= 1536) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            if (result == 2) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                break;
            }
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* 0x800F61C0 */
uint32_t ServbotMole_TakeHit(Actor *self)
{
    int died;
    uint32_t damage;
    if ((g_servbotMoleData->statusData.status & 1) == 0 &&
        (damage = g_servbotMoleData->hit.flags & HIT_DAMAGE,
         (g_servbotMoleData->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) &&
        damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((g_servbotMoleData->statusData.status & 4) == 0) {
            died = AddEntityLife(self, -damage);
            if (died != 0) {
                return 0xffffffff;
            }
        }
        return 1;
    }
    return 0;
}

/* 0x800F5AA0 */
void ServbotMole_LeapAtPlayer(Actor *self)
{
    EntityPosition target;
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_SERVBOT_MOLE_LUNGE, &self->position.coordinates);
            PlaySoundAt(g_servbotMoleVoices[NEXT_RANDOM2() & 3] + 0x2ff, &self->position.coordinates);
            self->turnSpeed = 48;
            self->velocity.z = -512;
            self->acceleration.x = 0;
            self->acceleration.y = 20;
            self->acceleration.z = -20;
            self->phase++;
            self->subPhase = 0;
            g_servbotMoleData->timer = 20;
        case 2:
            if ((self->engineFlags & ENGINE_OUT_OF_VIEW) != 0) {
                NEXT_RANDOM2();
                target.x.value = g_player.position.components.x.value + ((g_randomSeed & 0x1ff) - 256) * 0x10000;
                target.y.value = g_player.position.components.y.value + (((g_randomSeed >> 9) & 0x1ff) - 384) * 0x10000;
                target.z.value =
                    g_player.position.components.z.value + (((g_randomSeed >> 18) & 0x1ff) - 256) * 0x10000;
            } else {
                target.x.value = g_player.position.components.x.value;
                target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
                target.z.value = g_player.position.components.z.value;
            }
            self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
            self->velocity.y =
                CalcArcSpeedY(&self->position.coordinates, &target, -self->velocity.z, self->acceleration.y, -1);
            self->airborne = 1;
            g_servbotMoleData->timer = 1;
            self->phase++;
        case 3:
            self->rotation.pitch = 0;
            self->velocity.y += self->acceleration.y;
            MoveEntityByRotation((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if (g_servbotMoleData->timer != 0) {
                g_servbotMoleData->timer--;
            } else {
                self->rotation.pitch = GetPitchTo(&self->previousPosition, &self->position.coordinates) + ANGLE_180;
            }
            if (TestEntityMapCollision((EntityBody *)self) != 0) {
                g_servbotMoleData->statusData.status |= 3;
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((g_servbotMoleData->hit.flags & HIT_TOUCH) != 0) {
        g_servbotMoleData->statusData.status |= 3;
        self->step = 9;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F6274 */
void ServbotMole_SetHitSphere(Actor *self, int harmless)
{
    uint32_t hi;
    uint32_t lo;
    uint32_t mid;
    g_servbotMoleData->hit.x = self->previousPosition.x.parts.units;
    g_servbotMoleData->hit.z = self->previousPosition.z.parts.units;
    g_servbotMoleData->hit.flags = 0;
    if (harmless == 0) {
        mid = 0xa0000;
        lo = g_entityStats[self->type][self->statsRow].contactDamage;
        hi = 0;
    } else {
        mid = 0x10000;
        lo = 0;
        hi = 0xff000000;
    }
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units - 64;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts.x, &g_servbotMoleData->hit, (uint32_t)self->index << 24 | 0x400014, hi | mid | lo);
}

/* 0x800F56EC */
void ServbotMole_ChargeAtPlayer(Actor *self)
{
    EntityPosition target;
    switch (self->phase) {
        case 0: {
            EntityPosition *position = &self->position.coordinates;
            PlaySoundAt(SOUND_SERVBOT_MOLE_LUNGE, position);
            PlaySoundAt(g_servbotMoleVoices[NEXT_RANDOM2() & 3] + 0x2ff, position);
            self->turnSpeed = 48;
            self->velocity.z = 0;
            self->acceleration.x = 0;
            self->acceleration.z = -20;
            if ((self->engineFlags & ENGINE_OUT_OF_VIEW) != 0) {
                NEXT_RANDOM2();
                target.x.value = g_player.position.components.x.value + ((g_randomSeed & 0x1ff) - 256) * 0x10000;
                target.y.value = g_player.position.components.y.value;
                target.z.value = g_player.position.components.z.value + ((g_randomSeed >> 9 & 0x1ff) - 256) * 0x10000;
            } else {
                target.x.value = g_player.position.components.x.value;
                target.y.value = g_player.position.components.y.value;
                target.z.value = g_player.position.components.z.value;
            }
            self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
            self->phase++;
        }
        case 1:
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z != 0 && self->velocity.z > -512) {
                self->velocity.z = -512;
            }
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (ABS(ShortestAngleDelta12(self->rotation.heading, g_servbotMoleData->headingToPlayer)) > 1024) {
                if (--g_servbotMoleData->timer == 0) {
                    self->acceleration.z = 52;
                    self->phase++;
                }
            } else {
                g_servbotMoleData->timer = 15;
            }
            break;
        case 2:
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z != 0) {
                if (self->velocity.z < 0) {
                    self->velocity.z = 0;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                }
            }
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            break;
    }
    if (ServbotMole_StickToFloor(self, 2) == 2) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ReflectAnglesOnCollision(&self->rotation, self->mapCollision);
        self->rotation.heading += ANGLE_180;
        self->step = 8;
        ENTITY_RESET_PHASE(self);
        if ((g_servbotMoleData->statusData.status & 4) == 0 && AddEntityLife(self, -24) != 0) {
            g_servbotMoleData->statusData.status |= 3;
            self->step = 9;
            ENTITY_RESET_PHASE(self);
        }
    } else if ((g_servbotMoleData->hit.flags & HIT_TOUCH) != 0) {
        g_servbotMoleData->statusData.status |= 3;
        self->step = 9;
        ENTITY_RESET_PHASE(self);
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* 0x800F5598 */
void ServbotMole_ShakeAndTurnToPlayer(Actor *self)
{
    int d;
    switch (self->phase) {
        case 0:
            self->turnSpeed = 48;
            g_servbotMoleData->timer = 20;
            self->subPhase = 0;
            self->phase++;
        case 1:
            self->position.components.y.value = GetEntityFloorHeight(self) << 16;
            if (++self->subPhase & 1)
                self->position.components.y.value += 0x40000;
            d = ABS(TurnEntityToward((struct EntityBody *)self, g_servbotMoleData->headingToPlayer, self->turnSpeed) <=
                    self->turnSpeed);
            if (g_servbotMoleData->timer != 0)
                g_servbotMoleData->timer--;
            if (d <= self->turnSpeed && g_servbotMoleData->timer == 0) {
                self->position.components.y.value = GetEntityFloorHeight(self) << 16;
                if (GetEntityFloorHeight((EntityBody *)&g_player) < 0) {
                    self->step = 7;
                } else {
                    self->step = 6;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

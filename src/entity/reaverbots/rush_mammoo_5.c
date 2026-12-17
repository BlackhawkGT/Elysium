#include "frame_counter.h"
#include "actor_animation_status.h"
#include "entity.h"
#include "entity_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mammoo.h"
#include "mammoo_combat.h"
#include "math_macros.h"
#include "player_struct.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "rush_mammoo_projectiles.h"
#include "scalar_types.h"
#include "collision_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800F25DC */
void RushMammoo_LobProjectiles(Actor *self)
{
    short i;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            if ((data->status & RUSH_MAMMOO_LIFE_LOW) != 0) {
                data->timer = 2;
            } else {
                data->timer = 10;
            }
            self->phase++;
        case 1:
            self->animation = 8;
            self->velocity.z = 0;
            self->turnSpeed = 64;
            self->phase++;
            return;
        case 2:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (int)data->headingToPlayer, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->animation = 25;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 26;
                self->phase++;
                return;
            }
            break;
        case 4:
            if (ACTOR_ANIMATION_POSE(self) == 7) {
                if ((data->status & RUSH_MAMMOO_LIFE_LOW) != 0) {
                    for (i = 0; i < 5; i++) {
                        RushMammoo_LobProjectileAtPlayer(self);
                    }
                } else {
                    RushMammoo_LobProjectileAtPlayer(self);
                }
                PlaySoundAt(SOUND_RUSH_MAMMOO_LOB, &self->position.coordinates);
            }
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                if ((data->status & RUSH_MAMMOO_PLAYER_AHEAD) == 0 || --data->timer == 0) {
                    self->animation = 27;
                    self->phase++;
                    return;
                }
                self->previousAnimation = ANIMATION_NONE;
                return;
            }
            break;
        case 5:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                data->status &= ~0x10u;
                if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F2A34 */
void RushMammoo_FireBeam(Actor *self)
{
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            data->goalHeading = data->headingToPlayer;
            self->animation = 8;
            self->velocity.z = 0;
            self->turnSpeed = 56;
            self->phase++;
            data->status |= RUSH_MAMMOO_STUNNED;
        case 1:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->animation = 22;
                self->phase++;
                return;
            }
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed);
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                RushMammoo_SpawnIcefieldBeamAtPart(self);
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 3:
            data->timer++;
            if (data->timer >= 16) {
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 4:
            data->timer++;
            if (data->timer >= 20) {
                self->animation = 23;
                self->phase++;
                return;
            }
            break;
        case 5:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->phase++;
                return;
            }
            break;
        case 6:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                data->status &= ~(RUSH_MAMMOO_KNOCKED_DOWN | RUSH_MAMMOO_STUNNED);
                if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F2CB8 */
void RushMammoo_SmokeFromBrokenPart(Actor *self)
{
    RushMammooData *data = (RushMammooData *)&self->data;
    PartPosition *partPosition;
    Model *smoke;
    uint32_t random;
    if ((g_frameCounter & 1) != 0) {
        self->tint = 0x421f;
    } else {
        self->tint = ENTITY_TINT_NORMAL;
    }
    if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
        partPosition = GetModelPartPosition(self, 3);
    } else {
        partPosition = GetModelPartPosition(self, 2);
    }
    g_workPoint.parts.x = partPosition->x + 128 - ((random = NEXT_RANDOM2()) & 0xff);
    g_workPoint.parts.y = partPosition->y + 128 - (random >> 8 & 0xff);
    g_workPoint.parts.z = partPosition->z + 128 - (random >> 16 & 0xff);
    switch (self->phase) {
        case 0:
            self->animation = 16;
            self->phase++;
            data->timer = 0;
            smoke = CreateCommonModel();
            if (smoke != 0) {
                uint32_t color;
                smoke->flags = 1;
                smoke->type = 7;
                smoke->variant = 0;
                smoke->spawnFlags |= 2;
                smoke->position.components.x.parts.units = g_workPoint.parts.x;
                smoke->position.components.y.parts.units = g_workPoint.parts.y;
                color = g_randomSeed >> 24;
                smoke->position.components.z.parts.units = g_workPoint.parts.z;
                smoke->spawn.values.spawnValue2 = 0;
                smoke->spawn.values.spawnValue = (color & 0x3f) + 0xc0;
            }
            break;
        case 1:
            if (++data->timer >= 3) {
                data->timer = 0;
                smoke = CreateCommonModel();
                if (smoke != 0) {
                    uint32_t color;
                    smoke->flags = 1;
                    smoke->type = 7;
                    smoke->variant = 0;
                    smoke->spawnFlags |= 2;
                    smoke->position.components.x.parts.units = g_workPoint.parts.x;
                    smoke->position.components.y.parts.units = g_workPoint.parts.y;
                    smoke->position.components.z.parts.units = g_workPoint.parts.z;
                    color = g_randomSeed >> 24;
                    smoke->spawn.values.spawnValue = (color & 0x3f) + 0xc0;
                    smoke->spawn.values.spawnValue2 = 0;
                }
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->timer = 0;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (++data->timer >= 15) {
                data->status &= ~(RUSH_MAMMOO_STUNNED | RUSH_MAMMOO_KNOCKED_DOWN);
                self->step = 13;
                data->weakSpotHits->staggerBuildup = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F3548 */
int RushMammoo_StickToFloor(Actor *self, int collisionGroups)
{
    int floorHeight;
    int collision;
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    if ((signed char)self->airborne == 0) {
        floorHeight = FindFloorHeightAt(&self->position.coordinates, self->collisionShape,
                                        self->position.components.y.parts.units - self->previousPosition.y.parts.units,
                                        collisionGroups);
        if ((uint32_t)(floorHeight - self->position.components.y.parts.units + 128) <= 256) {
            self->position.components.y.value = floorHeight << 16;
        } else if (self->position.components.y.parts.units > floorHeight) {
            if (ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups) < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            data->status |= RUSH_MAMMOO_AIRBORNE;
            return 1;
        }
    } else {
        /* No collision groups are passed, so the callee gets what the register still holds. A negative result does not
           restore the previous position here. */
        collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups); /* PS1 wrap */
        if ((collision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
            data->status &= ~RUSH_MAMMOO_AIRBORNE;
        }
        return 2;
    }
    return 0;
}

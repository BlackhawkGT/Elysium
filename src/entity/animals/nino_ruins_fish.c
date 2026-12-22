#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "cannon_fish_snowlbit.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "nino_ruins_fish_functions.h"
#include "nino_ruins_fish_scales.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "wrapped_weapon_updates.h"

/* 0x800EEB94 */
void NinoRuinsFish_RunStep(Actor *self)
{
    uint32_t hit;
    uint16_t *tint = &self->tint;
    *tint = ENTITY_TINT_NORMAL;
    if ((NINO_RUINS_FISH_DATA(self)->status & NINO_RUINS_FISH_IGNORES_HITS) == 0) {
        hit = NinoRuinsFish_CheckHit(self);
        if (hit != 0) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_ninoRuinsFishSteps[self->step](self);
    NinoRuinsFish_MoveWithCollision(self);
}

/* 0x800EEA98 */
void NinoRuinsFish_Init(Actor *self)
{
    NinoRuinsFishData *data = (NinoRuinsFishData *)&self->data;
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->collisionShape = &g_ninoRuinsFishCollisionShape;
    self->extraCollisionShapes = g_ninoRuinsFishExtraCollisionShapes;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    *(uint32_t *)data = 0;
    data->surfaceY = self->position.components.y.parts.units;
    data->animationStartFrame = 0;
    ENTITY_START_STATE(self, 1);
    MarkEntityCell(self->index, 0);
    NinoRuinsFish_SetScaleFromVariant(self);
}

/* 0x800EF434 */
uint32_t NinoRuinsFish_CheckHit(Actor *self)
{
    if ((NINO_RUINS_FISH_DATA(self)->hit.flags & HIT_DAMAGE) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        return 1;
    }
    return 0;
}

/* 0x800EF5B0 */
uint32_t NinoRuinsFish_SetWallAndFloorHitFlags(Actor *self)
{
    NinoRuinsFishData *data = NINO_RUINS_FISH_DATA(self);
    uint32_t collision;
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->contact |= 1;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->contact |= 2;
        }
        if ((data->status & NINO_RUINS_FISH_BOUNCES) != 0 || (collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contact |= 4;
        }
    }
    return 0;
}

/* 0x800EE908 */
void UpdateNinoRuinsFish(Actor *self)
{
    NinoRuinsFishData *data;
    int status;
    EntityStats *stats;
    PartPosition *modelPartPosition;
    uint32_t hitFlags;
    uint32_t contactDamage;
    data = (NinoRuinsFishData *)&self->data;
    NinoRuinsFish_SetWallAndFloorHitFlags(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ninoRuinsFishStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationStartFrame);
        }
        status = (signed char)data->status;
        stats = g_entityStats[self->type];
        modelPartPosition = GetModelPartPosition(self, 0);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((status & 1U) == 0) {
            contactDamage = stats->contactDamage;
            hitFlags = HIT_NO_DANGER_WARNING | HIT_BODY;
            if ((status & NINO_RUINS_FISH_STARTLED) != 0)
                hitFlags = HIT_NO_DANGER_WARNING | HIT_BODY | HIT_KNOCKDOWN;
            AddHitSphere(&modelPartPosition->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400008),
                         hitFlags | contactDamage);
        }
        AddShadow((struct EntityBody *)self, 48, 672, 0);
    }
}

/* 0x800FB6FC */
CollisionShape g_ninoRuinsFishCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800FB708 */
CollisionCylinder g_ninoRuinsFishExtraCollisionShapes[1] = { { 0, 0, 0, 16, -16, 16 } };

/* 0x800EF3BC */
void NinoRuinsFish_SetScaleFromVariant(Actor *self)
{
    self->scale.x = (signed char)g_ninoRuinsFishScales[*(signed char *)&self->spawn.settings.spawnSetting * 4] + 512;
    self->scale.y =
        (signed char)g_ninoRuinsFishScales[*(signed char *)&self->spawn.settings.spawnSetting * 4 + 1] + 512;
    self->scale.z =
        (signed char)g_ninoRuinsFishScales[*(signed char *)&self->spawn.settings.spawnSetting * 4 + 2] + 512;
}

/* 0x800EF308 */
void NinoRuinsFish_DropPickupsAndRemove(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    NinoRuinsFishData *data = NINO_RUINS_FISH_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    if (self->phase == 0) {
        self->phase = 1;
        data->timer = 1;
    }
    data->timer--;
    if (data->timer == 0) {
        DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    NinoRuinsFish_MoveWithCollision(self);
}

/* 0x800EEEE4 */
void NinoRuinsFish_Stunned(Actor *self)
{
    NinoRuinsFishData *data = NINO_RUINS_FISH_DATA(self);
    EntityBody *other;
    int i;
    int turn;
    uint16_t otherHeading;
    void *position;
    switch (self->phase) {
        case 0:
            data->status = 0x42;
            self->phase = 1;
            self->animation = 0;
            data->animationStartFrame = 4;
            self->rotation.roll = 0;
            self->velocity.y = -128;
            data->timer = 512;
#if MML2_REGION_JP
            if (AdjustReputation(-500) == 2) {
                data->timer = 20;
                data->dieAfterStun = 1;
            } else {
                data->timer = 512;
                data->dieAfterStun = 0;
            }
#else
            AdjustReputation(-500);
            data->timer = 512;
            data->dieAfterStun = 0;
#endif
        case 1:
            if (--data->timer == 0) {
                if (data->dieAfterStun != 0) {
                    ENTITY_START_STATE(self, 2);
                    return;
                }
                self->velocity.y = 32;
                self->velocity.z = -128;
                self->phase++;
                self->acceleration.z = 0;
                data->timer = 16;
                data->status &= ~NINO_RUINS_FISH_DARTING;
                return;
            }
            self->rotation.roll += 16;
            if (self->rotation.roll > ANGLE_90) {
                self->rotation.roll = ANGLE_90;
            }
            self->previousAnimation = ANIMATION_NONE;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            break;
        case 2:
            if (--data->timer == 0) {
                NEXT_RANDOM2();
                i = g_randomSeed & 0xff;
                data->timer = i + 16;
                if ((i & 1) != 0) {
                    self->rotation.heading += i;
                } else {
                    self->rotation.heading -= i;
                }
                data->status &= ~NINO_RUINS_FISH_DARTING;
            }
            self->rotation.roll -= 16;
            if (self->rotation.roll < 0) {
                self->rotation.roll = 0;
            }
            if ((data->status & NINO_RUINS_FISH_DARTING) == 0) {
                if (FindEntityInNearbyCells((EntityBody *)self, &data->targetLink, 0) != 0) {
                    other = (EntityBody *)GetEntityFromLink(data->targetLink);
                    self->rotation.heading = -self->rotation.heading;
                    if (other->velocity.z < self->velocity.z) {
                        self->velocity.z = -224;
                        self->acceleration.z = 96;
                    }
                    data->timer = 16;
                    data->status |= NINO_RUINS_FISH_DARTING;
                }
                if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 256) {
                    self->rotation.heading =
                        GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) - ANGLE_180;
                    self->velocity.z = -512;
                    self->acceleration.z = 384;
                    data->timer = 16;
                    data->status |= NINO_RUINS_FISH_DARTING;
                } else {
                    i = 16;
                    position = &self->position.coordinates;
                    while (i != 0) {
                        i--;
                        if (*(signed char *)&g_effects[i].flags != 0 &&
                            GetDistanceXZ(&g_effects[i].position.coordinates, position) < 512) {
                            turn = GetHeadingTo(&g_effects[i].position.coordinates, position);
                            otherHeading = g_effects[i].rotation.heading;
                            turn = (otherHeading & ANGLE_MASK) - (turn & ANGLE_MASK);
                            if ((uint32_t)(turn + 2048) > 4096) {
                                turn = (-turn ^ 0xfff) + 1;
                            }
                            if (turn < 0) {
                                self->rotation.heading = otherHeading - ANGLE_90;
                            } else {
                                self->rotation.heading = otherHeading + ANGLE_90;
                            }
                            self->velocity.z = -896;
                            self->acceleration.z = 768;
                            data->timer = 16;
                            data->status |= NINO_RUINS_FISH_DARTING;
                            break;
                        }
                    }
                }
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if (self->acceleration.z > 0) {
                self->acceleration.z -= 8;
                self->velocity.z += 8;
            }
            if (self->position.components.y.parts.units > data->surfaceY) {
                self->position.components.y.parts.units = data->surfaceY;
                self->life = self->maxLife;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800EEC0C */
void NinoRuinsFish_SwimAround(Actor *self)
{
    NinoRuinsFishData *data = (NinoRuinsFishData *)&self->data;
    EntityPosition *position;
    EntityPosition *playerPosition;
    uint32_t otherHeading;
    uint32_t found;
    EntityBody *entity;
    int i;
    int turn;
    int distance;
    uint32_t heading;
    uint16_t *nearbyLink;

    if (self->phase == 0) {
        data->status = 0x40;
        self->phase = 1;
        self->animation = 0;
        data->animationStartFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = -128;
        self->acceleration.z = 0;
        data->timer = 16;
    }
    data->timer--;
    if (data->timer == 0) {
        NEXT_RANDOM2();
        i = g_randomSeed & 0xff;
        data->timer = i + 16;
        if ((i & 1) != 0) {
            self->rotation.heading += i;
        } else {
            self->rotation.heading -= i;
        }
        data->status &= ~(NINO_RUINS_FISH_DARTING | NINO_RUINS_FISH_STARTLED);
    }
    if ((data->status & NINO_RUINS_FISH_DARTING) == 0) {
        nearbyLink = &data->targetLink;
        found = FindEntityInNearbyCells((EntityBody *)self, nearbyLink, 0);
        if (found != 0) {
            entity = (EntityBody *)GetEntityFromLink(*nearbyLink);
            self->rotation.heading = -self->rotation.heading;
            if (entity->velocity.z < self->velocity.z) {
                self->velocity.z = -224;
                self->acceleration.z = 96;
            }
            data->timer = 16;
            data->status |= NINO_RUINS_FISH_DARTING;
        }
        playerPosition = &g_player.position.coordinates;
        distance = GetDistanceXZ(playerPosition, &self->position.coordinates);
        if (distance < 256) {
            if (g_player.animation != 0) {
                heading = GetHeadingTo(playerPosition, &self->position.coordinates);
                self->rotation.heading = -heading;
                self->velocity.z = -512;
                self->acceleration.z = 384;
                data->timer = 16;
                data->status |= NINO_RUINS_FISH_DARTING | NINO_RUINS_FISH_STARTLED;
            }
        } else {
            i = 16;
            position = &self->position.coordinates;
            while (i != 0) {
                i--;
                if ((signed char)g_effects[i].flags != 0 &&
                    (distance = GetDistanceXZ(&g_effects[i].position.coordinates, position), distance < 256)) {
                    heading = GetHeadingTo(&g_effects[i].position.coordinates, position);
                    otherHeading = (uint16_t)g_effects[i].rotation.heading;
                    turn = (otherHeading & ANGLE_MASK) - (heading & ANGLE_MASK);
                    if (turn + 2048U > 4096) {
                        turn = (-turn ^ 0xfffU) + 1;
                    }
                    if (turn < 0) {
                        self->rotation.heading = otherHeading - ANGLE_90;
                    } else {
                        self->rotation.heading = otherHeading + ANGLE_90;
                    }
                    self->velocity.z = -896;
                    self->acceleration.z = 768;
                    data->timer = 16;
                    data->status |= NINO_RUINS_FISH_DARTING | NINO_RUINS_FISH_STARTLED;
                    break;
                }
            }
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    if (self->acceleration.z > 0) {
        self->acceleration.z -= 8;
        self->velocity.z += 8;
    }
}

/* 0x800EF480 */
uint32_t NinoRuinsFish_MoveWithCollision(Actor *self)
{
    NinoRuinsFishData *data = NINO_RUINS_FISH_DATA(self);
    int result;
    uint32_t collision;
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= 2;
        }
        if ((data->status & NINO_RUINS_FISH_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= 1;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= 2;
            }
        }
    }
    QueueCollisionBody(self);
    return 0;
}

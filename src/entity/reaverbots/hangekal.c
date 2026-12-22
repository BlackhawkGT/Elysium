#include "angles.h"
#include "callbacks_entity.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "hangekal_callbacks.h"
#include "long_vector_views.h"
#include "map_collision_ahead.h"
#include "menu_data.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
void Hangekal_CheckPlayerNear();


uint32_t Hangekal_TakeDamage(Actor *self, HangekalData *data);

/* 0x800F1E4C */
void Hangekal_RunCarriedSteps(Actor *self, HangekalData *data)
{
    g_hangekalCarriedSteps[self->step](self, data);
}

/* 0x800F2868 */
void Hangekal_Variant1_Init(Actor *self, HangekalData *data)
{
    EntityStats *stats;
    int life;
    int modelAttached;
    Unit *unit;
    modelAttached = AttachEntityModelDefault(self);
    if (modelAttached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(self->data.words, &self->data.words[7]);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    data->animationStartFrame = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->acceleration.z = 0;
    self->acceleration.x = 0;
    self->acceleration.y = 336;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_hangekalVariant1CollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    data->status |= HANGEKAL_UNSEEN;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->spawnFlags |= 6;
        unit->type = 6;
        unit->variant = 1;
        unit->phase = 16;
        unit->subPhase = 0;
        unit->spawn.owner = (EntityBody *)self;
        unit->position.x = 0;
        unit->position.y = 54;
        unit->position.z = -39;
        unit->extra.part = 0;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800F21A8 */
void Hangekal_GetCaught(Actor *self, HangekalData *data)
{
    Unit *effect;
    int flagSet;
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0;
        effect->variant = 3;
        effect->spawnFlags |= 5;
        effect->position.x = self->position.components.x.parts.units;
        effect->position.y = self->position.components.y.parts.units;
        effect->position.z = self->position.components.z.parts.units;
        effect->spawn.values.spawnValue = 0x40;
    }
    PlaySoundAt(SOUND_HANGEKAL_CRY, &self->position.coordinates);
    flagSet = IsGameFlagSet(FLAG_HANGEKAL_CAUGHT_FIRST);
    if (flagSet == 0) {
        SetGameFlag(FLAG_HANGEKAL_CAUGHT_FIRST);
        self->state = 4;
        return;
    }
    flagSet = IsGameFlagSet(FLAG_HANGEKAL_CAUGHT_SECOND);
    if (flagSet == 0) {
        SetGameFlag(FLAG_HANGEKAL_CAUGHT_SECOND);
        self->state = 4;
        return;
    }
    SetGameFlag(FLAG_HANGEKAL_CAUGHT_THIRD);
    self->state = 4;
}

/* 0x800F0C5C */
void Hangekal_RunStep(Actor *self, HangekalData *data)
{
    int result;
    uint32_t lifted;
    int caughtCount = 0;
    result = Hangekal_TakeDamage(self, data);
    if (result != 0) {
        if (data->totalHits < 32767) {
            data->totalHits++;
        }
        self->step = 5;
        self->phase = 0;
    }
    g_hangekalSteps[self->step](self, data);
    Hangekal_MoveWithCollision(self, data);
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        ENTITY_START_STATE(self, 2);
        data->status |= HANGEKAL_CARRIED;
    }
    result = IsPlayerExaminingEntity(self);
    if ((result != 0) && (g_dialogueEvent.active == 0)) {
        if (IsGameFlagSet(FLAG_HANGEKAL_CAUGHT_FIRST) != 0) {
            caughtCount++;
        }
        if (IsGameFlagSet(FLAG_HANGEKAL_CAUGHT_SECOND) != 0) {
            caughtCount++;
        }
        BeginDialogueWithEntity((EntityBody *)self, 0x30000, 0,
                                caughtCount + MESSAGE_CALINCA_RUINS_C_GOT_LAST_ROOM_KEY_1);
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800F227C */
void Hangekal_LookForPlayer(Actor *self, HangekalData *data)
{
    int outsideRange;
    int playerY, selfY;
    playerY = g_playerPosY.parts.units;
    selfY = self->position.components.y.parts.units;
    if ((playerY - selfY < 0 ? selfY - playerY : playerY - selfY) <= 160) {
        outsideRange = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 1408, 512);
        if (outsideRange == 0) {
            self->step = 7;
            self->phase = 0;
            data->status |= HANGEKAL_STARTLED;
            return;
        }
        outsideRange = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 1408, 1536);
        if (outsideRange == 0) {
            self->step = 4;
            self->phase = 0;
        }
    }
}

/* 0x800F2668 */
uint32_t Hangekal_TakeDamage(Actor *self, HangekalData *data)
{
    uint32_t hit;
    int damage;
    int cooldown;
    if ((data->status & HANGEKAL_STARTLED) == 0) {
        if (data->hitCooldown != 0) {
            data->hitCooldown--;
            return 0;
        }
        hit = data->hit.flags;
        damage = hit & HIT_DAMAGE;
        if (damage != 0) {
            if ((hit & HIT_HEAVY) != 0) {
                data->status |= HANGEKAL_STARTLED | HANGEKAL_HIT_HEAVY;
            } else {
                data->status |= HANGEKAL_STARTLED;
            }
            AddEntityLife(self, -damage);
            cooldown = data->status & HANGEKAL_LONG_HIT_COOLDOWN;
            if (cooldown == 0) {
                cooldown = 12;
            } else {
                cooldown = 20;
            }
            data->hitCooldown = cooldown;
            if (self->variant != 2) {
                data->recentHits++;
            }
            return 0xffffffff;
        }
        if ((hit & 0x1000000) != 0) {
            self->step = 4;
            self->phase = 0;
        }
    }
    return 0;
}

/* 0x800F2B34 */
void Hangekal_WanderRandomly(Actor *self, HangekalData *data)
{
    if (self->phase == 0) {
        self->velocity.y = 0;
        self->velocity.z = -64;
        self->animation = 0;
        data->timer = 30;
        NEXT_RANDOM2();
        data->randomTurn = (0xaaaaaaaa >> (g_randomSeed & 0x1f)) & 1;
        data->targetHeading = self->rotation.heading;
        self->phase++;
    }
    TurnEntityToward((struct EntityBody *)self, data->targetHeading, 32);
    if ((data->timer & 0x1f) == 0) {
        NEXT_RANDOM2();
    }
    if (data->timer-- == 0) {
        self->step = 0;
        self->phase = 0;
    }
    switch ((signed char)self->animationPose) {
        case 0:
        case 12:
            self->velocity.z = -64;
            break;
        case 6:
        case 18:
            self->velocity.z = 0;
            break;
    }
    Hangekal_StartleOnSetting2(self, data);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x800F24D8 */
uint32_t Hangekal_MoveWithCollision(Actor *self, HangekalData *data)
{
    int result;
    uint32_t collision;
    QueueCollisionBody(self);
    self->mapCollision = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if (((self->mapCollision & COLLISION_WALL) != 0) && ((data->status & HANGEKAL_BOUNCES_OFF_WALLS) != 0)) {
            ReflectAnglesOnCollision(&self->rotation, self->mapCollision);
            data->status = data->status & ~HANGEKAL_BOUNCES_OFF_WALLS;
            self->velocity.z = self->velocity.z >> 1;
        }
        if (((self->mapCollision & COLLISION_CEILING) != 0) && (self->velocity.y < 0)) {
            self->velocity.y = -(self->velocity.y >> 2);
        }
    }
    result = GetEntityFloorHeight(self);
    if ((signed char)self->airborne != 0) {
        if ((0 < self->velocity.y) && (self->position.components.y.parts.units >= result)) {
            self->velocity.y = 0;
            self->position.components.y.parts.units = (short)result;
            self->airborne = 0;
        } else {
            self->velocity.y += self->acceleration.y;
        }
    } else if (16 < result - self->position.components.y.parts.units) {
        data->status |= HANGEKAL_BOUNCES_OFF_WALLS;
        self->airborne = 1;
        return 0xffffffff;
    } else {
        self->position.components.y.value = (uint32_t)result << 16;
    }
    return 0;
}

/* 0x800F0ACC */
void Hangekal_Init(Actor *self, HangekalData *data)
{
    EntityStats *stats;
    int result;
    Unit *unit;
    int life;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    if (self->variant == 1) {
        result = IsGameFlagSet(g_hangekalCaughtFlags[(signed char)self->spawn.settings.spawnSetting]);
        if (result != 0) {
            RemoveActor(self);
            return;
        }
    }
    ZeroWordRange(self->data.words, &self->data.words[7]);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    data->animationStartFrame = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->acceleration.z = 0;
    self->acceleration.x = 0;
    self->acceleration.y = 336;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_hangekalCollisionShape;
    self->extraCollisionShapes = g_hangekalExtraCollisionShapes;
    self->extraCollisionShapeCount = 0;
    if (self->variant == 1) {
        self->extraCollisionShapeCount = 7;
    }
    self->airborne = 0;
    self->onEntity = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    data->spawnX = self->position.components.x.parts.units;
    data->spawnZ = self->position.components.z.parts.units;
    data->status |= HANGEKAL_UNSEEN;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->spawnFlags |= 6;
        unit->type = 6;
        unit->variant = 1;
        unit->phase = 16;
        unit->subPhase = 0;
        unit->spawn.owner = (EntityBody *)self;
        unit->position.x = 0;
        unit->position.y = 54;
        unit->position.z = -39;
        unit->extra.part = 0;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800F1AD0 */
void Hangekal_LieDownThenGetUp(Actor *self, HangekalData *data)
{
    switch (self->phase) {
        case 0:
            self->animation = 6;
            self->velocity.z = 0;
            if (self->life < 0) {
                NEXT_RANDOM2();
                data->timer = (signed char)g_hangekalRunTimes[g_randomSeed & 0xf] + 30;
                self->life = self->maxLife;
            } else if ((data->status & HANGEKAL_HIT_HEAVY) != 0) {
                NEXT_RANDOM2();
                data->timer = ((signed char)g_hangekalRunTimes[g_randomSeed & 0xf] >> 2);
            } else {
                NEXT_RANDOM2();
                data->timer = ((signed char)g_hangekalRunTimes[g_randomSeed & 0xf] >> 3);
            }
            self->phase++;
            break;
        case 1:
            if (data->timer-- == 0) {
                self->animation = 7;
                self->phase++;
                self->velocity.z = -11;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->recentHits = 0;
                data->status &= ~(HANGEKAL_STARTLED | HANGEKAL_HIT_HEAVY | HANGEKAL_LONG_HIT_COOLDOWN);
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                Hangekal_CheckPlayerNear(self, data);
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x800F34D0 */
void Hangekal_StartleOnSetting2(Actor *self, HangekalData *data)
{
    if ((signed char)self->spawn.settings.spawnSetting == 2) {
        self->step = 4;
        self->phase = 0;
    }
}

/* 0x800F19D4 */
void Hangekal_KnockedBack(Actor *self, HangekalData *data)
{
    switch (self->phase) {
        case 0:
            self->velocity.y = -578;
            self->velocity.z = -1184;
            self->animation = 4;
            data->targetHeading = data->hitHeading & ANGLE_MASK;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->airborne == 0) &&
                (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0)) {
                self->animation = 5;
                self->velocity.y = 0;
                self->velocity.z = -524;
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MovePositionAtHeading(&self->position.coordinates, data->targetHeading, 0, self->velocity.y, self->velocity.z);
}

/* 0x800F1808 */
void Hangekal_HopInSurprise(Actor *self, HangekalData *data)
{
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->animation = 0;
            data->targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            PlaySoundAt(SOUND_HANGEKAL_CRY, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            TurnEntityToward((struct EntityBody *)self, data->targetHeading, 384);
            self->animation = 3;
            self->phase++;
            break;
        case 2:
            if ((signed char)self->animationPose == 4) {
                self->velocity.y = -1008;
                self->phase++;
            }
            break;
        case 3:
            if ((signed char)self->airborne != 0)
                break;
            self->phase++;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                data->randomTurn = (0xaaaaaaaa >> (g_randomSeed & 0x1f)) & 1;
                data->targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                data->targetHeading += (data->randomTurn ? 2047 : -2047) & ANGLE_MASK;
                self->phase++;
            }
            break;
        case 5:
            TurnEntityToward((struct EntityBody *)self, data->targetHeading, 384);
            self->step = 3;
            ENTITY_RESET_PHASE(self);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x800F0F78 */
void Hangekal_WalkAndWatch(Actor *self, HangekalData *data)
{
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            self->velocity.z = -64;
            self->animation = 0;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            data->timer = g_hangekalWanderTimes[g_randomSeed & 0xf];
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            data->randomTurn = (0xaaaaaaaa >> (g_randomSeed & 0x1f)) & 1;
            data->targetHeading =
                (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0x1ff;
            data->targetHeading = data->randomTurn == 0 ? -data->targetHeading : data->targetHeading;
            data->targetHeading += self->rotation.heading;
            self->phase++;
            break;
        case 1:
            if ((self->mapCollision & COLLISION_WALL) != 0) {
                data->targetHeading = data->randomTurn ? 2047 : -2047;
                data->targetHeading = (self->rotation.heading + data->targetHeading) & ANGLE_MASK;
                data->timer += 64;
                self->phase++;
            }
            break;
        case 2:
            break;
    }
    TurnEntityToward((struct EntityBody *)self, data->targetHeading, 32);
    if ((data->timer & 0x1f) == 0) {
        g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
    }
    if (data->timer-- == 0) {
        self->step = 0;
        self->phase = 0;
    }
    switch ((signed char)self->animationPose) {
        case 0:
        case 12:
            self->velocity.z = -64;
            break;
        case 6:
        case 18:
            self->velocity.z = 0;
            break;
    }
    Hangekal_LookForPlayer(self, data);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x800F11D0 */
void Hangekal_RunAway(Actor *self, HangekalData *data)
{
    int targetHeading;
    int turnLeft;
    int openDirections;
    Unit *effect;
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            self->velocity.z = -960;
            self->acceleration.z = -40;
            self->animation = 1;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            data->timer = g_hangekalRunTimes[g_randomSeed & 0xf];
            if (self->subPhase) {
                self->phase = 2;
            } else {
                self->phase = 1;
            }
            self->subPhase = 0;
            break;
        case 1:
            targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_180;
            data->randomTurn = (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 7;
            if ((data->randomTurn & 6) == 0) {
                data->targetHeading = targetHeading;
            } else if (data->randomTurn & 1) {
                data->targetHeading = targetHeading - ANGLE_45;
            } else {
                data->targetHeading = targetHeading + ANGLE_45;
            }
            self->phase = 4;
            break;
        case 2:
            data->randomTurn = (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 7;
            if ((data->randomTurn & 6) == 0) {
                data->targetHeading = self->rotation.heading;
            } else if (data->randomTurn & 1) {
                data->targetHeading = self->rotation.heading - ANGLE_45;
            } else {
                data->targetHeading = self->rotation.heading + ANGLE_45;
            }
            self->phase = 4;
            self->subPhase = 1;
            break;
        case 4:
            turnLeft = TurnEntityTowardNoSnap((struct EntityBody *)self, data->targetHeading, 32);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 32) {
                self->velocity.z = -640;
                self->phase = 7;
            }
            break;
        case 5:
            turnLeft = TurnEntityTowardNoSnap((struct EntityBody *)self, data->targetHeading, 128);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 128) {
                self->velocity.z = -640;
                self->phase = 7;
            }
            break;
        case 7:
            if ((self->mapCollision & COLLISION_WALL) != 0) {
                targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_180;
                g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                data->randomTurn = 1 << (g_randomSeed & 3);
                self->phase = 4;
                openDirections = 0;
                if ((TestMoveAhead(self, self->rotation.heading + ANGLE_45, 48) & COLLISION_WALL) == 0) {
                    openDirections = 1;
                }
                if ((TestMoveAhead(self, self->rotation.heading, 48) & COLLISION_WALL) == 0) {
                    openDirections |= 2;
                }
                if ((TestMoveAhead(self, self->rotation.heading - ANGLE_45, 48) & COLLISION_WALL) == 0) {
                    openDirections |= 4;
                }
                if (openDirections != 0) {
                    if (openDirections == 5) {
                        self->rotation.heading += ANGLE_180;
                        self->velocity.y = -578;
                        self->velocity.z = -1184;
                        self->airborne = 1;
                        data->targetHeading = self->rotation.heading;
                        self->animation = 4;
                        self->state = 1;
                        self->step = openDirections;
                        self->phase = 1;
                    } else if (openDirections & 1) {
                        targetHeading = self->rotation.heading + 768;
                    } else if (openDirections & 4) {
                        targetHeading = self->rotation.heading - 768;
                    }
                } else {
                    targetHeading = self->rotation.heading + ((data->randomTurn & 4) ? 1792 : -1792);
                    self->velocity.z = -80;
                    self->phase = 5;
                    data->timer = 1;
                }
                data->targetHeading = targetHeading & ANGLE_MASK;
            } else {
                if (data->timer-- == 0) {
                    g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                    data->timer = g_hangekalRunTimes[g_randomSeed & 0xf];
                    self->phase = 2;
                }
                if (self->subPhase != 0 &&
                    GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) > 3072) {
                    self->phase = 10;
                }
            }
            break;
        case 10:
            self->velocity.z -= self->acceleration.z;
            if (self->velocity.z >= -64) {
                self->velocity.z = -64;
                data->targetHeading =
                    (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & ANGLE_MASK;
                self->phase++;
            }
            break;
        case 11:
            turnLeft = TurnEntityTowardNoSnap((struct EntityBody *)self, data->targetHeading, 128);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 128) {
                self->step = 0;
                self->phase = 0;
            }
            break;
    }
    if ((g_frameCounter & 0xf) == 0) {
        g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
        if (g_randomSeed & 1) {
            PlaySoundAt(SOUND_HANGEKAL_RUN, &self->position.coordinates);
        }
    }
    switch (self->phase) {
        case 1:
        case 2:
        case 4:
        case 10:
            if (g_frameCounter & 1) {
                effect = CreateCommonUnit();
                if (effect != 0) {
                    effect->flags = 1;
                    effect->type = 0;
                    effect->variant = 3;
                    effect->spawnFlags |= 5;
                    effect->position.x = self->position.components.x.parts.units;
                    effect->position.y = self->position.components.y.parts.units;
                    effect->position.z = self->position.components.z.parts.units;
                    effect->spawn.values.spawnValue = 0x40;
                }
            }
            break;
    }
    self->rotation.heading &= ANGLE_MASK;
    data->targetHeading &= ANGLE_MASK;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x800F09A0 */
void UpdateHangekal(Actor *self)
{
    HangekalData *data = (HangekalData *)&self->data.words;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data->status = data->status & ~HANGEKAL_BOUNCES_OFF_WALLS;
    g_hangekalStates[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationStartFrame);
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 56, 160, 0);
        }
        Hangekal_SetHitSphere(self, data);
    }
}

/* 0x800F2754 */
void UpdateHangekal_Variant1(Actor *self)
{
    HangekalData *data = (HangekalData *)&self->data.words;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data->status = data->status & ~HANGEKAL_BOUNCES_OFF_WALLS;
    g_hangekalVariant1States[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationStartFrame);
        }
        AddShadow((struct EntityBody *)self, 56, 160, 0);
    }
}

/* 0x800F2990 */
void Hangekal_Variant1_RunStep(Actor *self, HangekalData *data)
{
    g_hangekalVariant1Steps[self->step](self, data);
    Hangekal_MoveWithCollision(self, data);
}

/* 0x800F29E8 */
void Hangekal_Variant1_ChooseWaitOrWander(Actor *self, HangekalData *data)
{
    uint32_t random;
    random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
    g_randomSeed = random;
    self->phase = 0;
    self->subPhase = 0;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        self->step = 1;
        return;
    }
    data->randomTurn = (char)(0xaaaaaaaa >> ((random >> 3) & 0x1f)) & 1;
    self->step = 2;
}

/* 0x800F2A5C */
void Hangekal_WaitRandomTime(Actor *self, HangekalData *data)
{
    if (self->phase == 0) {
        self->animation = 0;
        self->velocity.y = 0;
        self->velocity.z = 0;
        NEXT_RANDOM2();
        data->timer = (short)(signed char)g_hangekalVariant1WaitTimes[g_randomSeed & 0xf] * 2;
        self->phase++;
    }
    if (--data->timer == -1) {
        self->step = 0;
        self->phase = 0;
    }
    Hangekal_StartleOnSetting2(self, data);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x800F0EA0 */
void Hangekal_WaitAndWatch(Actor *self, HangekalData *data)
{
    if (self->phase == 0) {
        self->velocity.y = 0;
        self->velocity.z = 0;
        self->animation = 0;
        NEXT_RANDOM2();
        data->timer = (short)(signed char)g_hangekalWaitTimes[g_randomSeed & 0xf] * 2;
        self->phase++;
    }
    if (--data->timer == -1) {
        self->step = 0;
        self->phase = 0;
    }
    Hangekal_LookForPlayer(self, data);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x8010380C */
signed char g_hangekalRunTimes[16] = {
    30, 15, 30, 45, 30, 15, 30, 45, 15, 30, 45, 30, 15, 30, 45, 30,
};

/* 0x80103858 */
signed char g_hangekalWaitTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};

/* 0x801037E4 */
CollisionShape g_hangekalCollisionShape = { -42, 42, -56, 0, -42, 42 };

/* 0x80103878 */
CollisionShape g_hangekalVariant1CollisionShape = { -42, 42, -56, 0, -42, 42 };

/* 0x80103884 */
int16_t g_unusedHangekalVariant1Data[8] = {
    7740, 23100, 7740, 23100, 15390, 15450, 15390, 15450,
};

/* 0x800F1E88 */
void Hangekal_Carried(Actor *self, HangekalData *data)
{
    short wiggleTimer;
    int release;
    uint32_t random;
    LongVectorHalves throwVelocity;
    Player *player = &g_player;
    if (self->phase == 0) {
        self->animation = 2;
        random = g_randomSeed;
        random = g_randomSeed = (random * 2 + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
        data->timer = (random & 7) + 12;
        self->phase++;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    wiggleTimer = (short)((uint16_t)data->timer - 1);
    data->timer = wiggleTimer;
    if (wiggleTimer == -1) {
        random = g_randomSeed;
        random = g_randomSeed = (random * 2 + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
        data->timer = (random & 7) + 12;
    }
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status = data->status & ~HANGEKAL_CARRIED;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -576, -1024);
            self->velocity.y = throwVelocity.halves.y.low;
            self->velocity.z = throwVelocity.halves.z.low;
            data->status |= HANGEKAL_THROWN;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
        }
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Hangekal_MoveWithWallBounce(self, data);
    }
}

/* 0x800F2CC0 */
void Hangekal_Variant1_RunAway(Actor *self, HangekalData *data)
{
    int targetHeading;
    int turnLeft;
    int openDirections;
    Unit *effect;
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            self->velocity.z = -960;
            self->acceleration.z = -40;
            self->animation = 1;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            data->timer = g_hangekalVariant1RunTimes[g_randomSeed & 0xf];
            if (self->subPhase) {
                self->phase = 2;
            } else {
                self->phase = 1;
            }
            self->subPhase = 0;
            break;
        case 1:
            targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_180;
            data->randomTurn = (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 7;
            if ((data->randomTurn & 6) == 0) {
                data->targetHeading = targetHeading;
            } else if (data->randomTurn & 1) {
                data->targetHeading = targetHeading - ANGLE_45;
            } else {
                data->targetHeading = targetHeading + ANGLE_45;
            }
            self->phase = 4;
            break;
        case 2:
            data->randomTurn = (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 7;
            if ((data->randomTurn & 6) == 0) {
                data->targetHeading = self->rotation.heading;
            } else if (data->randomTurn & 1) {
                data->targetHeading = self->rotation.heading - ANGLE_45;
            } else {
                data->targetHeading = self->rotation.heading + ANGLE_45;
            }
            self->phase = 4;
            self->subPhase = 1;
            break;
        case 4:
            turnLeft = TurnEntityTowardNoSnap((struct EntityBody *)self, data->targetHeading, 32);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 32) {
                self->velocity.z = -640;
                self->phase = 7;
            }
            break;
        case 5:
            turnLeft = TurnEntityTowardNoSnap((struct EntityBody *)self, data->targetHeading, 128);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 128) {
                self->velocity.z = -640;
                self->phase = 7;
            }
            break;
        case 7:
            if ((self->mapCollision & COLLISION_WALL) != 0) {
                targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_180;
                g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                data->randomTurn = 1 << (g_randomSeed & 3);
                self->phase = 4;
                openDirections = 0;
                if ((TestMoveAhead(self, self->rotation.heading + ANGLE_45, 48) & COLLISION_WALL) == 0) {
                    openDirections = 1;
                }
                if ((TestMoveAhead(self, self->rotation.heading, 48) & COLLISION_WALL) == 0) {
                    openDirections |= 2;
                }
                if ((TestMoveAhead(self, self->rotation.heading - ANGLE_45, 48) & COLLISION_WALL) == 0) {
                    openDirections |= 4;
                }
                if (openDirections != 0) {
                    if (openDirections == 5) {
                        self->rotation.heading += ANGLE_180;
                        self->velocity.y = -578;
                        self->velocity.z = -1184;
                        self->airborne = 1;
                        data->targetHeading = self->rotation.heading;
                        self->animation = 4;
                        self->state = 1;
                        self->step = openDirections;
                        self->phase = 1;
                    } else if (openDirections & 1) {
                        targetHeading = self->rotation.heading + 768;
                    } else if (openDirections & 4) {
                        targetHeading = self->rotation.heading - 768;
                    }
                } else {
                    targetHeading = self->rotation.heading + ((data->randomTurn & 4) ? 1792 : -1792);
                    self->velocity.z = -80;
                    self->phase = 5;
                    data->timer = 1;
                }
                data->targetHeading = targetHeading & ANGLE_MASK;
            } else {
                if (data->timer-- == 0) {
                    g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                    data->timer = g_hangekalVariant1RunTimes[g_randomSeed & 0xf];
                    self->phase = 2;
                }
                if (self->subPhase != 0 &&
                    GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) > 3072) {
                    self->phase = 10;
                }
            }
            break;
        case 10:
            self->velocity.z -= self->acceleration.z;
            if (self->velocity.z >= -64) {
                self->velocity.z = -64;
                data->targetHeading =
                    (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & ANGLE_MASK;
                self->phase++;
            }
            break;
        case 11:
            turnLeft = TurnEntityTowardNoSnap((struct EntityBody *)self, data->targetHeading, 128);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 128) {
                self->step = 0;
                self->phase = 0;
            }
            break;
    }
    if ((g_frameCounter & 0xf) == 0) {
        g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
        if (g_randomSeed & 1) {
            PlaySoundAt(SOUND_HANGEKAL_RUN, &self->position.coordinates);
        }
    }
    switch (self->phase) {
        case 1:
        case 2:
        case 4:
        case 10:
            if (g_frameCounter & 1) {
                effect = CreateCommonUnit();
                if (effect != 0) {
                    effect->flags = 1;
                    effect->type = 0;
                    effect->variant = 3;
                    effect->spawnFlags |= 5;
                    effect->position.x = self->position.components.x.parts.units;
                    effect->position.y = self->position.components.y.parts.units;
                    effect->position.z = self->position.components.z.parts.units;
                    effect->spawn.values.spawnValue = 0x40;
                }
            }
            break;
    }
    self->rotation.heading &= ANGLE_MASK;
    data->targetHeading &= ANGLE_MASK;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x80103894 */
signed char g_hangekalVariant1RunTimes[16] = {
    30, 15, 30, 45, 30, 15, 30, 45, 15, 30, 45, 30, 15, 30, 45, 30,
};

/* 0x800F1CD4 */
void Hangekal_FacePlayerAndLeap(Actor *self, HangekalData *data)
{
    int turnLeft;
    int heading;
    switch ((uint8_t)self->phase) {
        case 0:
            self->animation = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            data->targetHeading = (short)heading;
            self->phase++;
            break;
        case 1:
            turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->targetHeading, 384);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 32) {
                self->animation = 8;
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 9;
                self->velocity.y = -768;
                self->velocity.z = -952;
                self->phase++;
            }
            break;
        case 3:
            if ((self->airborne == 0) && (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0)) {
                self->animation = 10;
                self->velocity.y = 0;
                self->velocity.z = 0;
                self->phase++;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->status &= ~(HANGEKAL_STARTLED | HANGEKAL_HIT_HEAVY | HANGEKAL_LONG_HIT_COOLDOWN);
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
}

/* 0x800F32F8 */
void Hangekal_Variant1_HopInSurprise(Actor *self, HangekalData *data)
{
    uint32_t random;
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->animation = 0;
            data->targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            PlaySoundAt(SOUND_HANGEKAL_CRY, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            TurnEntityToward((struct EntityBody *)self, data->targetHeading, 384);
            self->animation = 3;
            self->phase++;
            break;
        case 2:
            if ((signed char)self->animationPose == 4) {
                self->velocity.y = -1008;
                self->phase++;
            }
            break;
        case 3:
            if (self->airborne != 0)
                break;
            self->phase++;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                random = NEXT_RANDOM_SEED2(g_randomSeed);
                g_randomSeed = random;
                data->randomTurn = (uint8_t)(0xaaaaaaaa >> (random & 0x1f)) & 1;
                data->targetHeading = (self->rotation.heading ^ ANGLE_180) + (rand() & 0xff) - 128;
                self->phase++;
            }
            break;
        case 5:
            if (TurnEntityToward((struct EntityBody *)self, data->targetHeading, 384) == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x800F2028 */
void Hangekal_MoveWithWallBounce(Actor *self, HangekalData *data)
{
    short heading;
    if (((self->entityCollision & COLLISION_WALL) != 0) && ((data->status & HANGEKAL_BOUNCES_OFF_WALLS) != 0)) {
        ReflectAnglesOnCollision(&self->rotation, self->entityCollision);
        data->status = data->status & ~HANGEKAL_BOUNCES_OFF_WALLS;
        self->velocity.z = self->velocity.z >> 1;
    }
    switch (self->phase) {
        case 0:
            if ((data->hit.flags & HIT_BODY) != 0) {
                self->rotation.heading = self->rotation.heading + ANGLE_180 & ANGLE_MASK;
                AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                         self->position.components.y.parts.units,
                                         self->position.components.z.parts.units);
            }
            if (self->airborne == 0) {
                self->velocity.y = 0;
                self->velocity.z = self->velocity.z >> 1;
                self->phase++;
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                heading = self->rotation.heading;
                self->animation = 6;
                ENTITY_START_STATE(self, 1);
                self->rotation.heading = heading + ANGLE_90 & ANGLE_MASK;
                data->recentHits = 0;
                data->status &=
                    ~(HANGEKAL_THROWN | HANGEKAL_STARTLED | HANGEKAL_HIT_HEAVY | HANGEKAL_LONG_HIT_COOLDOWN);
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
    data->status |= HANGEKAL_BOUNCES_OFF_WALLS;
    Hangekal_MoveWithCollision(self, data);
}

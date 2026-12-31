#include "actor_animation_status.h"
#include "angles.h"
#include "audio_listener.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_sight_checks.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "jagd_krabbe.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "roll.h"
#include "roll_abandoned_mine.h"
#include "roll_collision.h"
#include "roll_ending.h"
#include "roll_flying_ship_dock_dispatch.h"
#include "roll_head_look.h"
#include "roll_roof_repair.h"
#include "roll_talker.h"
#include "roll_tundra.h"
#include "roll_tundra_dialogue.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "tron_story.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

void Roll_NinoRoof_JumpOffRoof(Actor *self);

extern ActorSceneFunc g_rollEndingSteps[];

extern ActorSceneFunc g_rollSulphurBottomVariants[];

/* 0x800EA274 */
void ResetScale(Actor *self)
{
    self->scale.x = 512;
    self->scale.y = 512;
    self->scale.z = 512;
}

/* 0x800EA168 */
void Roll_StartTalker(Actor *self)
{
    int attached;
    uint32_t *data;
    attached = AttachEntityModelVariant(self, &self->variant);
    data = self->data.words;
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 6;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_rollTalkerCollisionShape;
    self->extraCollisionShapes = g_rollTalkerExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->airborne = 0;
    self->onEntity = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    ZeroWordRange(data, &data[7]);
    UpdateMotionVectorState(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EA21C */
void Roll_RunTalkerSteps(Actor *self, RollData *data)
{
    int flags;
    int examined;
    if ((data->behavior & ROLL_IGNORES_EXAMINE) == 0) {
        examined = IsPlayerExaminingEntity(self);
        if ((examined != 0) && (g_dialogueEvent.active == 0)) {
            if (self->spawn.settings.spawnSetting2 & 0x40)
                flags = 0x10;
            else
                flags = 0;
            BeginDialogueWithEntity((EntityBody *)self, flags, 0, self->spawn.settings.spawnSetting4);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_rollTalkerSteps[self->step](self, data);
}

/* 0x800EA55C */
void Roll_StepAnimation(Actor *self)
{
    if (((signed char)self->spawn.settings.spawnSetting2 & 0x80) != 0) {
        ProcessPrimaryAnimationFrame(self);
        return;
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        return;
    }
    AdvancePrimaryAnimationFrame(self);
    UpdateAnimationRootTransform(self);
}

/* 0x800ED2B4 */
uint32_t Roll_MoveWithCollision(Actor *self, uint16_t *collisionOut, uint16_t *wallAngleOut)
{
    uint32_t collision;
    int floorY;
    int bounced;
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    data->contact = 0;
    collision = TestEntityMapCollision(self);
    if ((int)collision < 0) {
        *wallAngleOut = (short)((collision & 0x7ff) << 1);
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        *collisionOut = (short)collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= ROLL_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= ROLL_CONTACT_WALL_Z;
        }
        if ((data->behavior & ROLL_BOUNCES) != 0) {
            bounced = ReflectAnglesOnCollision(&self->rotation, collision);
            if (bounced != 0) {
                data->contact |= ROLL_CONTACT_BOUNCE;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= ROLL_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= ROLL_CONTACT_WALL_Z;
            }
        }
    }
    floorY = GetEntityFloorHeight(self);
    if (self->airborne == 0) {
        if (floorY - self->position.components.y.parts.units > 32) {
            data->contact |= ROLL_CONTACT_LEDGE;
            return 1;
        }
        self->position.components.y.parts.units = floorY;
        return 0;
    }
    if (((data->behavior & ROLL_BOUNCES) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = floorY;
        data->contact |= ROLL_CONTACT_BOUNCE;
    }
    return 0;
}

/* 0x800EA2C4 */
void Roll_StartIdle(Actor *self, RollData *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    if (self->phase == 0) {
        self->animation = 6;
        data->lookMode = 2;
        data->behavior = 4;
        ENTITY_START_PHASE(self, 1);
    }
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer = 60;
    }
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EA31C */
void Roll_IdleAndLookAtPlayer(Actor *self, RollData *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Player *player = &g_player;
    int distance;
    int angleDifference;
    uint32_t heading;
    switch (self->phase) {
        case 0:
            self->animation = 6;
            data->behavior = 6;
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->lookMode = 1;
            distance = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)player);
            if (distance < 256) {
                heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                angleDifference = ShortestAngleDelta12(self->rotation.heading, heading);
                if (angleDifference + 512U < 1024) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            data->lookMode = 2;
            distance = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)player);
            heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angleDifference = ShortestAngleDelta12(self->rotation.heading, heading);
            if ((384 < distance) || (1280 < angleDifference + 640U)) {
                data->lookHoldTimer = 0;
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer = 60;
    }
}

/* 0x800EA450 */
void Roll_TalkToPlayer(Actor *self, RollData *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    switch (self->phase) {
        case 0:
            data->behavior = 7;
            self->animation = 6;
            g_dialogueEvent.npcAnimation = -1;
            if ((self->spawn.settings.spawnSetting2 & 0x20) == 0) {
                data->lookMode = 1;
            } else {
                data->lookMode = 2;
            }
            data->unusedTalkingByte = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (g_dialogueEvent.npcAnimation != 0xff) {
                self->animation = g_dialogueEvent.npcAnimation;
                g_dialogueEvent.npcAnimation = -1;
            } else if ((signed char)self->animationStatus == -1) {
                self->animation = 4;
            }
            if (g_dialogueEvent.active == 0) {
                self->animation = 5;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            data->lookHoldTimer = 60;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800EE14C */
void Roll_NinoRoof_RunRepairSteps(Actor *self)
{
    signed char command;
    if ((ROLL_NINO_ROOF_DATA(self)->status & 2) == 0) {
        command = ROLL_NINO_ROOF_DATA(self)->roof->spawn.settings.spawnSetting;
        switch (command) {
            case 1:
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                ENTITY_START_STATE(self, 2);
                Roll_NinoRoof_JumpOffRoof(self);
                return;
        }
    }
    g_rollNinoRoofRepairSteps[self->step](self);
}

/* 0x800EE064 */
void Roll_NinoRoof_Init(Actor *self)
{
    RollNinoRoofData *data = ROLL_NINO_ROOF_DATA(self);
    uint8_t part3Display;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    part3Display = self->parts[3].display;
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    self->collisionShape = &g_rollNinoRoofCollisionShape;
    self->parts[3].display = part3Display | PART_HIDDEN;
    ZeroWordRange(data, &self->data.words[7]);
    data->roof = &g_actors[(signed char)self->spawn.settings.spawnSetting - ACTOR_FIRST_INDEX];
    *(volatile uint32_t *)&self->state = 1;
}

/* 0x800EDEC4 */
void UpdateRoll_NinoRoof(Actor *self)
{
    EntityBody *parent;
    RollNinoRoofData *data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data = ROLL_NINO_ROOF_DATA(self);
    g_rollNinoRoofStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (data->toolInHand == 0) {
            self->parts[11].display &= ~PART_HIDDEN;
            self->parts[12].display |= PART_HIDDEN;
        } else {
            self->parts[11].display |= PART_HIDDEN;
            self->parts[12].display &= ~PART_HIDDEN;
        }
        if ((data->status & 1) == 0) {
            LongVector shift;
            parent = (EntityBody *)data->roof;
            RotateVectorY(&shift, parent->rotation.heading, 3328, 64, 64);
            self->position.components.x.value = parent->position.components.x.value + shift.x;
            self->position.components.y.value = parent->position.components.y.value + shift.y;
            self->position.components.z.value = parent->position.components.z.value + shift.z;
            self->rotation.heading = parent->rotation.heading;
        }
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
}

/* 0x800EE45C */
void Roll_NinoRoof_JumpOffRoof(Actor *self)
{
    int mapHit;
    RollNinoRoofData *data = ROLL_NINO_ROOF_DATA(self);
    switch (self->step) {
        case 0:
            self->animation = 8;
            data->status = 1;
            self->velocity.y = -1280;
            self->step++;
        case 1:
            self->velocity.y += 64;
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
            mapHit = TestEntityMapCollision(self);
            if (mapHit < 0) {
                self->step++;
            }
            break;
        case 2:
            break;
    }
}

/* 0x800EE1E0 */
void Roll_NinoRoof_RepairRoof(Actor *self)
{
    char animation;
    RollNinoRoofData *data = ROLL_NINO_ROOF_DATA(self);
    Actor *parent = data->roof;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 1;
            NEXT_RANDOM2();
            data->repeatsLeft = g_rollNinoRoofRepairRepeats[(g_randomSeed & 0xf) +
                                                            (signed char)parent->spawn.settings.spawnSetting2 * 16];
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            data->repeatsLeft--;
            if (data->repeatsLeft == 0) {
                NEXT_RANDOM2();
                animation = g_rollNinoRoofRepairAnimations[(g_randomSeed & 0xf) +
                                                           (signed char)parent->spawn.settings.spawnSetting2 * 16];
                self->animation = animation;
                if ((animation == 4) || (animation == 12)) {
                    ENTITY_START_PHASE(self, 2);
                    return;
                }
                ENTITY_START_PHASE(self, 3);
                return;
            }
            break;
        case 2:
            if ((self->animationEvents & 1) != 0) {
                data->toolInHand ^= 1;
            }
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EE378 */
void Roll_NinoRoof_InterruptRepair(Actor *self)
{
    uint8_t animation;
    switch (self->phase) {
        case 0:
            self->animation = 7;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                NEXT_RANDOM2();
                animation = (g_randomSeed & 1) ? 6 : 5;
                self->animation = animation;
                if ((signed char)ROLL_NINO_ROOF_DATA(self)->roof->spawn.settings.spawnSetting2 != 0) {
                    self->animation = animation + 8;
                }
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F1444 */
void Roll_AbandonedMine_TalkToPlayer(Actor *self, RollTalkerData *data)
{
    DialogueEvent *dialogue;
    switch (self->phase) {
        case 0:
            data->behavior |= ROLL_IGNORES_EXAMINE;
            self->spawn.settings.spawnSetting2 = 0;
            g_dialogueEvent.npcAnimation = -1;
            self->headPitchData.headPitch = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            dialogue = &g_dialogueEvent;
            if (dialogue->npcAnimation != 0xff) {
                self->spawn.settings.spawnSetting2 = dialogue->npcAnimation;
                dialogue->npcAnimation = -1;
            } else {
                if ((signed char)self->animationStatus == -1) {
                    self->spawn.settings.spawnSetting2 = 4;
                }
            }
            if (g_dialogueEvent.active == 0) {
                self->spawn.settings.spawnSetting2 = 4;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            data->behavior &= ~ROLL_IGNORES_EXAMINE;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800F1684 */
void Roll_AbandonedMine_WalkPath(Actor *self, RollTalkerData *data)
{
    short dx;
    short dz;
    RollPathPoint *path;
    uint32_t heading;
    ShortVector position;
    if (self->spawn.settings.spawnSetting == 1) {
        path = g_rollAbandonedMineArea0Path;
    } else {
        path = g_rollAbandonedMineArea1Path;
    }
    if (path[data->pathPoint].command == -1) {
        return;
    }
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    dx = position.x - path[data->pathPoint].x;
    dz = position.z - path[data->pathPoint].z;
    if ((dx < 0 ? -dx : dx) < 32 && (dz < 0 ? -dz : dz) < 32) {
        (data->pathPoint)++;
        if (path[data->pathPoint].command < 0) {
            if (path[data->pathPoint].command == -2) {
                ENTITY_START_STATE(self, 2);
            } else {
                self->step = 0;
                self->phase = 0;
            }
        }
    } else {
        self->velocity.z = 608;
    }
    heading = GetHeadingToShort(&position.x, &path[data->pathPoint].x);
    TurnEntityToward((EntityBody *)self, (short)((heading + ANGLE_180) << 4) >> 4, 56);
    if (self->velocity.z > 0) {
        self->spawn.settings.spawnSetting2 = 2;
    } else {
        self->spawn.settings.spawnSetting2 = 0;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, -(int)self->velocity.z);
}

/* 0x800F128C */
void Roll_AbandonedMine_Init(Actor *self, void *context)
{
    RollTalkerData *data = context;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_rollAbandonedMineCollisionShape;
    self->extraCollisionShapes = g_rollAbandonedMineExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->animation = self->spawn.settings.spawnSetting2;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    *(uint32_t *)&self->pitchAcceleration = 0;
    self->scale.z = 512;
    self->scale.y = 512;
    self->scale.x = 512;
    InitializeDualMotionTrack(data, 0, 0);
    data->behavior = 0;
    data->lookMode = 0;
    data->animationFrame = 0;
    data->pose = 0;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F1368 */
void Roll_AbandonedMine_RunTalkerOrWalkerSteps(Actor *self, void *data)
{
    if (self->spawn.settings.spawnSetting == 0) {
        g_rollAbandonedMineTalkerSteps[self->step](self, data);
        return;
    }
    g_rollAbandonedMineWalkerSteps[self->step](self, data);
}

/* 0x800F13C0 */
void Roll_AbandonedMine_WaitForExamine(Actor *self, RollTalkerData *data)
{
    int flags;
    if ((data->behavior & ROLL_IGNORES_EXAMINE) == 0) {
        if ((IsPlayerExaminingEntity(self) != 0) && (g_dialogueEvent.active == 0)) {
            flags = 2;
            if ((self->spawn.settings.spawnSetting3 & 0x80) != 0) {
                flags = 0x12;
            }
            BeginDialogueWithEntity((EntityBody *)self, flags, 0, self->spawn.settings.spawnSetting4);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* JP 0x800F1538; US 0x800F1560 */
void Roll_AbandonedMine_TurnAlongPath(Actor *self, RollTalkerData *data)
{
    RollPathPoint *path;
    int turnLeft;
    switch (self->phase) {
        case 0:
            self->spawn.settings.spawnSetting2 = 0;
            self->velocity.z = 0;
            self->phase++;
        case 1:
            if (self->spawn.settings.spawnSetting == 1) {
                path = g_rollAbandonedMineArea0Path;
            } else {
                path = g_rollAbandonedMineArea1Path;
            }
            if (path[data->pathPoint].command >= 0) {
                self->step = 2;
                self->phase = 0;
                break;
            }
            turnLeft = TurnEntityToward((struct EntityBody *)self, path[data->pathPoint].heading, 128);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 56) {
                self->phase++;
            }
            break;
        case 2:
            break;
    }
    if ((data->behavior & ROLL_IGNORES_EXAMINE) == 0) {
        if ((IsPlayerExaminingEntity(self) != 0) && (g_dialogueEvent.active == 0)) {
            BeginDialogueWithEntity((EntityBody *)self, self->spawn.settings.spawnSetting3 & 0x80 ? 0x12 : 2, 0,
                                    self->spawn.settings.spawnSetting4);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800F10B8 */
void UpdateRoll_AbandonedMine(Actor *self)
{
    int mapHit;
    uint8_t lookMode;
    RollTalkerData *data = ROLL_TALKER_DATA(self);
    EventScene *scene = &g_eventScene;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    data->pose = self->animationPose;
    g_rollAbandonedMineStates[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    mapHit = TestEntityMapCollision((EntityBody *)self);
    if (mapHit != 0) {
        MoveEntityWithMapCollision((EntityBody *)self);
    }
    self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
    if (self->animation != self->spawn.settings.spawnSetting2) {
        self->animation = self->spawn.settings.spawnSetting2;
    }
    AdvanceFaceAnimation(self, &data->face);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    lookMode = self->spawn.settings.spawnSetting3 & 0x60;
    if (lookMode == 0x40) {
        if (scene->entitiesData.entities[self->spawn.settings.spawnSetting3 & 0x1f] != 0)
            Roll_TurnHeadToward(
                self, (int *)&((EntityBody *)scene->entitiesData.entities[self->spawn.settings.spawnSetting3 & 0x1f])->position, 1);
        else
            Roll_TurnHeadToward(self, 0, 0);
    } else if (lookMode == 0x20) {
        Roll_TurnHeadToward(self, 0, 0);
    } else {
        Roll_TurnHeadToward(self, &g_playerPosX, 1);
    }
    UpdateAnimationRootTransform(self);
    QueueCollisionProbe(self, 1, -1, 0);
    AddShadow((EntityBody *)self, 48, 352, 0);
}

/* 0x800EC974 */
void Roll_CalincaTundra_FallToFloor(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    int landed;
    switch (self->phase) {
        case 0:
            data->behavior = 0x49;
            self->phase = 1;
            self->acceleration.y = 64;
            ResetScale(self);
            break;
        case 1:
            break;
        default:
            return;
    }
    landed = Tarble_FallAndBounce(self, self->rotation.heading);
    if (landed != 0) {
        self->airborne = 0;
        self->velocity.y = 0;
        switch (self->animation) {
            case 1:
                self->step = 1;
                break;
            case 2:
                self->step = 2;
                break;
            default:
                self->step = 0;
        }
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ECB8C */
void Roll_CalincaTundra_FlinchFromHit(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);

    switch (self->phase) {
        case 0:
            data->behavior = 0x26;
            ENTITY_START_PHASE(self, 1);
            self->rotation.heading = data->fallHeadingData.timer - ANGLE_180;
            self->animation = 8;
            *(uint32_t *)&self->velocity = 0;
            *(uint32_t *)&self->velocity.z = 0;
            *(uint32_t *)&self->acceleration = 0;
            *(uint32_t *)&self->acceleration.z = 0;
            PlaySoundAt(SOUND_ROLL_YELL, &self->position.coordinates);
            ResetScale(self);
            break;
        case 1:
            break;
        default:
            return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        if (self->life < 0) {
            self->animation = 14;
            ENTITY_START_STATE(self, 3);
            return;
        }
        data->wallCooldown = 64;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ECA18 */
void Roll_CalincaTundra_KnockedFlying(Actor *self)
{
    int landed;
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->behavior = 0x4e;
            self->animation = 9;
            self->rotation.heading = data->fallHeadingData.timer;
            self->velocity.z = -256;
            self->acceleration.z = 32;
            self->acceleration.y = 64;
            self->velocity.x = 0;
            self->velocity.y = -256;
            self->airborne = 1;
            PlaySoundAt(SOUND_ROLL_YELL, &self->position.coordinates);
            ResetScale(self);
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 10;
                self->phase = 2;
            }
        case 2:
            landed = Tarble_FallAndBounce(self, data->fallHeadingData.timer);
            if (landed != 0) {
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase = 3;
                self->animation = 11;
                data->behavior &= ~(ROLL_IGNORES_WALLS | ROLL_BOUNCES);
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (self->life < 0) {
                    self->animation = 13;
                    ENTITY_START_STATE(self, 3);
                    return;
                }
                data->wallCooldown = 64;
                self->animation = 16;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EC1E4 */
void Roll_CalincaTundra_WaitNearPlayer(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    int playerDistance;
    switch (self->phase) {
        case 0:
            data->behavior = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->phase = 2;
            }
            break;
    }
    playerDistance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if ((512 < playerDistance) && (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0)) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC288 */
void Roll_CalincaTundra_WalkAfterPlayer(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    short currentX;
    signed char toLastSeen;
    int heading;
    int playerDistance;
    EntityPosition target;

    READ_ORIGINAL_STACK_FRACTIONS(target, 0x1F800360); /* original stack */
    toLastSeen = 0;
    switch (self->phase) {
        case 0:
            data->behavior = 0;
            self->animation = 1;
            ENTITY_START_PHASE(self, 1);
            self->velocity.z = -128;
        case 1:
            if (g_playerPosXHigh16 > -2048) {
                currentX = self->position.components.x.parts.units;
                if (currentX < -4608) {
                    target.x.parts.units = -4608;
                    target.z.parts.units = -4864;
                } else if (currentX < -2048) {
                    target.x.parts.units = -2048;
                    target.z.parts.units = -4864;
                } else {
                    target.x.parts.units = data->targetX;
                    target.z.parts.units = data->targetZ;
                    toLastSeen = 1;
                }
            } else if (g_playerPosXHigh16 > -4608) {
                currentX = self->position.components.x.parts.units;
                if (currentX < -4608) {
                    target.x.parts.units = -4608;
                    target.z.parts.units = -4864;
                } else if (currentX > -2048) {
                    target.x.parts.units = -2048;
                    target.z.parts.units = -4864;
                } else {
                    target.x.parts.units = data->targetX;
                    target.z.parts.units = data->targetZ;
                    toLastSeen = 1;
                }
            } else {
                currentX = self->position.components.x.parts.units;
                if (currentX > -2048) {
                    target.x.parts.units = -2048;
                    target.z.parts.units = -4864;
                } else if (currentX > -4608) {
                    target.x.parts.units = -4608;
                    target.z.parts.units = -4864;
                } else {
                    target.x.parts.units = data->targetX;
                    target.z.parts.units = data->targetZ;
                    toLastSeen = 1;
                }
            }
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
    }
    playerDistance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if ((data->contact & (ROLL_CONTACT_WALL_X | ROLL_CONTACT_WALL_Z)) != 0) {
        if (((data->sight & SIGHT_CHECK_BLOCKED) != 0) && (toLastSeen != 0)) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        if (playerDistance < 256) {
            self->step = 0;
            self->animation = 5;
            ENTITY_RESET_PHASE(self);
            return;
        }
        if (playerDistance > 1024) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800EC4A4 */
void Roll_CalincaTundra_RunAfterPlayer(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    signed char toLastSeen;
    short currentX;
    EntityPosition target;

    READ_ORIGINAL_STACK_FRACTIONS(target, 0x1F800360); /* original stack */
    toLastSeen = 0;
    switch (self->phase) {
        case 0:
            data->behavior = 0;
            self->animation = 2;
            self->velocity.z = -384;
        case 1: {
            int turnRate = g_player.velocity.z != 0 ? 48 : 96;
            int heading;
            if (g_player.position.components.x.parts.units > -2048) {
                currentX = self->position.components.x.parts.units;
                if (currentX < -4608) {
                    target.x.parts.units = -4608;
                    target.z.parts.units = -4864;
                } else if (currentX < -2048) {
                    target.x.parts.units = -2048;
                    target.z.parts.units = -4864;
                } else {
                    target.x.parts.units = data->targetX;
                    target.z.parts.units = data->targetZ;
                    toLastSeen = 1;
                }
            } else if (g_player.position.components.x.parts.units > -4608) {
                currentX = self->position.components.x.parts.units;
                if (currentX < -4608) {
                    target.x.parts.units = -4608;
                    target.z.parts.units = -4864;
                } else if (currentX > -2048) {
                    target.x.parts.units = -2048;
                    target.z.parts.units = -4864;
                } else {
                    target.x.parts.units = data->targetX;
                    target.z.parts.units = data->targetZ;
                    toLastSeen = 1;
                }
            } else {
                currentX = self->position.components.x.parts.units;
                if (currentX > -2048) {
                    target.x.parts.units = -2048;
                    target.z.parts.units = -4864;
                } else if (currentX > -4608) {
                    target.x.parts.units = -4608;
                    target.z.parts.units = -4864;
                } else {
                    target.x.parts.units = data->targetX;
                    target.z.parts.units = data->targetZ;
                    toLastSeen = 1;
                }
            }
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, heading, turnRate);
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
        }
    }
    if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
        if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 512) {
            self->step = 0;
            self->animation = 6;
            ENTITY_RESET_PHASE(self);
            return;
        }
        if (GetDistanceXZ(&target, &self->position.coordinates) < 256 && toLastSeen) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
        if ((data->contact & (ROLL_CONTACT_WALL_X | ROLL_CONTACT_WALL_Z)) && (data->sight & SIGHT_CHECK_BLOCKED) &&
            toLastSeen) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800ECC64 */
void Roll_CalincaTundra_ShakeOffWater(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = 0x26;
            ENTITY_START_PHASE(self, 1);
            self->animation = 8;
            *(uint32_t *)&self->velocity = 0;
            *(uint32_t *)&self->velocity.z = 0;
            *(uint32_t *)&self->acceleration = 0;
            *(uint32_t *)&self->acceleration.z = 0;
            ResetScale(self);
            PlaySoundAt(SOUND_ROLL_YELL, &self->position.coordinates);
            data->animationFrame = -1;
        case 1:
            if ((data->hit.flags & HIT_WATER) != 0) {
                data->fallHeadingData.timer = 3;
            } else {
                data->fallHeadingData.timer--;
                if (data->fallHeadingData.timer == 0) {
                    self->phase = 2;
                }
            }
            self->previousAnimation = ANIMATION_NONE;
            switch (self->subPhase) {
                case 0:
                    if (++data->animationFrame > 4) {
                        self->subPhase = 1;
                    }
                    break;
                case 1:
                    if (--data->animationFrame < 3) {
                        self->subPhase = 0;
                        return;
                    }
                    break;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            if (self->life < 0) {
                self->animation = 14;
                ENTITY_START_STATE(self, 3);
            } else {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            return;
    }
}

/* 0x800ECDFC */
void Roll_CalincaTundra_HitPlayerWhenLifted(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    uint32_t heading;
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = (signed char)0x82;
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->rotation.heading = heading;
            self->animation = 7;
            ResetScale(self);
            NEXT_RANDOM2();
            if ((g_randomSeed & 3) != 0) {
                PlaySoundAt(SOUND_ROLL_YELL, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_ROLL_YELL_2, &self->position.coordinates);
            }
            self->tint = ENTITY_TINT_NORMAL;
            self->phase = 1;
            break;
        case 1:
            if ((signed char)self->animationPose > 3) {
                data->behavior |= 0x10;
                self->phase = 2;
            }
            break;
        case 2:
            data->behavior &= ~0x10;
            self->phase = 3;
            break;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800EC8D8 */
void Roll_CalincaTundra_TalkToPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    int animation;
    if (self->phase == 0) {
        data->behavior = 0x26;
        self->animation = 3;
        g_dialogueEvent.npcAnimation = -1;
        ENTITY_START_PHASE(self, 1);
    }
    animation = g_dialogueEvent.npcAnimation;
    if (animation != 0xff) {
        self->animation = animation;
        self->previousAnimation = ANIMATION_NONE;
        g_dialogueEvent.npcAnimation = -1;
    } else if ((signed char)self->animationStatus == -1) {
        self->animation = 3;
    }
    if (g_dialogueEvent.active == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E7614 */
void Roll_Ending_Init(Actor *self, void *scene)
{
    uint8_t *track;
    int attached;
    track = self->data.bytes;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= (ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_rollEndingCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    InitializeDualMotionTrack(track, g_rollEndingEyeAnimations, g_rollEndingMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    Roll_Ending_RunStep(self, scene);
}

/* 0x800E7700 */
void Roll_Ending_RunStep(Actor *self, void *context)
{
    g_rollEndingSteps[self->step](self, &g_eventScene);
}

/* 0x800E9EC8 */
void UpdateRoll_Variant0(Actor *self)
{
    RollData *data;
    int collisionChecks;
    uint32_t collision;
    ShortVector hitCenter;

    self->previousAnimation = self->animation;
    data = (RollData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    collisionChecks = self->entityCollision;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((collisionChecks & COLLISION_WALL) != 0 || self->touchedEntity != 0) {
        data->contact |= 0x21;
    }
    g_rollStates[self->state](self, data);
    data->contact = 0;
    collision = TestEntityMapCollision(self);
    if ((collision & 0x2600000) != 0) {
        data->contact |= 8;
    }
    if ((int)collision < 0) {
        collisionChecks = MoveEntityWithMapCollision(self);
        self->mapCollision = collisionChecks;
        if (collisionChecks < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collisionChecks & COLLISION_WALL) != 0) {
            data->contact |= 1;
        }
    }
    self->position.components.y.parts.units = GetEntityFloorHeight(self);
    *(signed char *)&self->parts[3].display |= PART_HIDDEN;
    *(signed char *)&self->parts[11].display |= PART_HIDDEN;
    *(signed char *)&self->parts[12].display |= PART_HIDDEN;
    switch ((signed char)self->spawn.settings.spawnSetting3) {
        case 1:
            self->parts[11].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[12].display &= ~PART_HIDDEN;
            break;
        default:
            self->parts[3].display &= ~PART_HIDDEN;
    }
    Roll_StepAnimation(self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    hitCenter.x = self->position.components.x.parts.units;
    hitCenter.y = self->position.components.y.parts.units - 100;
    hitCenter.z = self->position.components.z.parts.units;
    AddHitSphere(&hitCenter.x, &data->hit, ((uint32_t)self->index << 24) | 0x400010, HIT_NO_DANGER_WARNING);
    AddShadow(self, 48, 352, 0);
    collisionChecks = data->behavior;
    if ((collisionChecks & 4) != 0) {
        QueueCollisionProbe(self, 0, -1, 0);
    } else {
        self->touchedEntity = 0;
    }
    if ((collisionChecks & 8) != 0) {
        QueueCollisionBody(self);
        return;
    }
    self->entityCollision = 0;
}

/* 0x800EA5D8 */
void UpdateRoll_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short oldHeadAngle;
    short *headAngle;
    short turnSpeed;
    int difference;
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    short headPitch;
    short headTurn;
    short pitchSpeed;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_rollVariant1Scenes[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        }
        if ((self->animation != self->previousAnimation) ||
            ((data->animationFlags & TOWNSPERSON_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
        if (data->headFollows == 0) {
            headAngle = &self->headTurnData.headTurn;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
        } else {
            headAngle = &self->headTurnData.headTurn;
            headTurn = *headAngle;
            difference = ((self->rotation.heading + headTurn) & ANGLE_MASK) - (data->lookHeading & ANGLE_MASK);
            if (difference + 2048U > 4096) {
                difference = (-difference ^ 0xfffU) + 1;
            }
            turnSpeed = data->headTurnSpeed;
            if (difference < -(turnSpeed >> 1)) {
                *headAngle = headTurn + turnSpeed;
                if (*headAngle > 768) {
                    *headAngle = 768;
                }
            } else if (difference > (turnSpeed >> 1)) {
                *headAngle = headTurn - turnSpeed;
                if (*headAngle < -768) {
                    *headAngle = -768;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            headPitch = *headAngle;
            difference = headPitch + ((self->position.components.y.parts.units - data->lookY) >> 1);
            pitchSpeed = data->headTurnSpeed;
            if (difference < -(pitchSpeed >> 1)) {
                *headAngle = headPitch + pitchSpeed;
                if (*headAngle > ANGLE_45) {
                    *headAngle = ANGLE_45;
                }
            } else if (difference > (pitchSpeed >> 1)) {
                *headAngle = headPitch - pitchSpeed;
                if (*headAngle < -ANGLE_45) {
                    *headAngle = -ANGLE_45;
                }
            }
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        g_poseParts[1].heading += self->headTurnData.headTurn;
        UpdateAnimationRootTransform(self);
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800EA908 */
void Roll_Variant1_PlayAnimationWhenFlagSet(Actor *self, EventScene *scene)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int result;
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            result = AttachEntityModelVariant(self, &self->variant);
            if (result == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_rollVariant1CollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            *(signed char *)&self->parts[12].display |= PART_HIDDEN;
            self->parts[3].display &= ~PART_HIDDEN;
            self->headTurnData.headTurn = 0;
            self->headPitchData.headPitch = 0;
            break;
        case 1:
            switch (self->step) {
                case 0:
                    result = IsGameFlagSet(0x5e3);
                    if (result != 0) {
                        self->animation = 3;
                        self->step = 1;
                        return;
                    }
                    break;
                case 1:
                    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                        ClearGameFlag(0x5e3);
                        self->animation = 0;
                        self->step = 0;
                        return;
                    }
                    break;
            }
            break;
    }
}

/* 0x800E9A6C */
void Roll_FlyingShipDockScene_RunVariant(Actor *self)
{
    if (self->variant == 0) {
        Roll_FlyingShipDockScene_RunTalkStep(self);
        return;
    }
    Roll_FlyingShipDockScene_RunWalkAwayStep(self);
}

/* 0x800E7D4C */
void Roll_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_rollSulphurBottomVariants[self->variant](self, &g_eventScene);
}

/* 0x800ED184 */
uint32_t Roll_CalincaTundra_TakeHit(Actor *self)
{
    uint32_t hit;
    int hitsLeft;
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    int died;
    int lifeLost;
    uint32_t value;
    hit = data->hit.flags;
    value = hit & HIT_DAMAGE;
    if (value != 0) {
        lifeLost = 0;
        if ((hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->fallHeadingData.timer = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            if ((hit & HIT_HEAVY) != 0) {
                AdjustUpgradeCostMeter(-100);
                SetGameFlag(FLAG_ROLL_HIT_IN_THIS_STAGE);
                SetGameFlag(FLAG_ROLL_HIT_IN_CALINCA_TUNDRA);
                data->hitsLeft = 1;
                lifeLost = value;
            } else if ((hit & HIT_FROM_PLAYER) != 0) {
                AdjustUpgradeCostMeter(-100);
                SetGameFlag(FLAG_ROLL_HIT_IN_THIS_STAGE);
                SetGameFlag(FLAG_ROLL_HIT_IN_CALINCA_TUNDRA);
                lifeLost = value;
            }
            hitsLeft = data->hitsLeft - 1;
            data->hitsLeft = hitsLeft;
            if ((signed char)hitsLeft != 0) {
                value = 1;
            } else {
                data->hitsLeft = 3;
                value = 2;
            }
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            AdjustUpgradeCostMeter(-1000);
            SetGameFlag(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART);
            SetGameFlag(FLAG_ROLL_KNOCKED_OUT_IN_CALINCA_TUNDRA);
        }
        return value;
    }
    if ((hit & HIT_WATER) != 0) {
        return 3;
    }
    return 0;
}

/* 0x8010762C */
CollisionShape g_rollNinoRoofCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* JP 0x800F1FE8; US 0x800F2568 */
CollisionShape g_rollTalkerCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F1FF4 */
CollisionCylinder g_rollTalkerExtraCollisionShapes[1] = {
    /* 0 */ { 0, 0, 0, 64, -64, 64 },
};

/* 0x8010764C */
uint8_t g_rollNinoRoofRepairRepeats[48] = {
    6, 2, 4, 8, 5, 6, 4, 3, 6, 2, 4, 8, 5, 6, 4, 3, 3, 4, 2, 4, 2, 3, 2, 1,
    3, 2, 2, 4, 3, 3, 2, 2, 2, 1, 2, 3, 2, 2, 2, 1, 2, 1, 2, 3, 1, 2, 2, 2,
};

/* JP 0x80100EF4; US 0x80100F1C */
CollisionShape g_rollAbandonedMineCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* JP 0x80100F0C; US 0x80100F34 */
RollPathPoint g_rollAbandonedMineArea0Path[6] = {
    /* 0 */ { -621, 0, 680, 3072 },
    /* 1 */ { 128, 0, 1312, 3072 },
    /* 2 */ { 1792, 0, 1536, 3072 },
    /* 3 */ { 2944, 0, 2432, 3072 },
    /* 4 */ { 3181, 0, 2736, 1024 },
    /* 5 */ { 3072, -1, 2912, 1024 },
};

/* JP 0x80100F3C; US 0x80100F64 */
RollPathPoint g_rollAbandonedMineArea1Path[5] = {
    /* 0 */ { -3904, 0, -986, 3072 },
    /* 1 */ { -3440, 0, -416, 3072 },
    /* 2 */ { -2560, 0, -128, 3072 },
    /* 3 */ { 4783, 0, 80, 3072 },
    /* 4 */ { 4783, -1, 80, 656 },
};

/* JP 0x800F2018; US 0x800F2598 */
CollisionShape g_rollVariant1CollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x80100F70 */
RollTalkerFunc g_rollAbandonedMineTalkerSteps[2] = {
    Roll_AbandonedMine_WaitForExamine,
    Roll_AbandonedMine_TalkToPlayer,
};

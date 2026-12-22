#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_model_parts.h"
#include "entity_sight_checks.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "random.h"
#include "roll.h"
#include "roll_tundra.h"
#include "roll_tundra_dialogue.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_spawn_helpers.h"
#include "ps1_libgte.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "wrapped_weapon_updates.h"
uint32_t Roll_CalincaTundra_TakeHit();
uint32_t Roll_MoveWithCollision();


/* 0x800ED048 */
void Roll_CalincaTundra_TalkThenGetUp(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    if (self->phase == 0) {
        data->behavior = 0x26;
        self->animation = 15;
        g_dialogueEvent.npcAnimation = 0xff;
        ENTITY_START_PHASE(self, 1);
    }
    if (g_dialogueEvent.active == 0) {
        if (IsGameFlagSet(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART) != 0) {
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            return;
        }
        self->animation = 16;
        self->life = self->maxLife;
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800EBD78 */
void Roll_CalincaTundra_Init(Actor *self)
{
    RollTundraData *data;
    EntityStats *stats;
    int result;
    PartPosition *lookFrom;
    int life;
    data = ROLL_TUNDRA_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    result = AttachEntityModelVariant(self, &self->variant);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    ResetScale(self);
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 0;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = (uint16_t)life;
    result = IsGameFlagSet(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART);
    if (result != 0) {
        self->life = 0;
        ENTITY_START_STATE(self, 3);
    } else {
        ENTITY_START_STATE(self, 1);
        self->life = self->maxLife;
    }
    self->collisionShape = &g_rollCalincaTundraCollisionShape;
    self->extraCollisionShapes = g_rollCalincaTundraExtraCollisionShapes;
    self->extraCollisionShapeCount = 3;
    self->position.components.y.parts.units = GetEntityFloorHeight(self);
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->wallCooldown = 0;
    data->hitsLeft = 3;
    data->targetX = self->position.components.x.parts.units;
    data->targetZ = self->position.components.z.parts.units;
    data->playerX = g_player.position.components.x.parts.units;
    data->playerZ = g_player.position.components.z.parts.units;
    MarkEntityCell(self->index, 0);
    lookFrom = GetModelPartPosition(self, 0);
    lookFrom->y -= 256;
    StartSightCheckToPlayer(self, 2, lookFrom, 0x400040, &data->sight, 8);
}

/* 0x800ECF38 */
void Roll_CalincaTundra_RunKnockedOutStep(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    int examined;
    self->tint = ENTITY_TINT_NORMAL;
    g_rollCalincaTundraKnockedOutSteps[self->step](self);
    if ((data->behavior & 4) == 0) {
        examined = IsPlayerExaminingEntity(self);
        if ((examined != 0) && (g_dialogueEvent.active == 0)) {
            BeginDialogueWithEntity((EntityBody *)self, 0x10, 0, (signed char)self->spawn.settings.spawnSetting3);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800ECFDC */
void Roll_CalincaTundra_CollapseKnockedOut(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = 4;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 15;
                self->phase = 2;
                data->behavior &= 0xfb;
            }
    }
}

CollisionShape g_rollCalincaTundraCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F0F48 */
ActorFunc g_rollCalincaTundraKnockedOutSteps[2] = {
    Roll_CalincaTundra_CollapseKnockedOut,
    Roll_CalincaTundra_TalkThenGetUp,
};

/* 0x800EBF34 */
void Roll_CalincaTundra_RunFollowStep(Actor *self)
{
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    PartPosition *lookFrom;
    RollCollisionResult collision;
    self->tint = ENTITY_TINT_NORMAL;
    if (data->wallCooldown != 0) {
        if (--data->wallCooldown != 0) {
            if ((data->wallCooldown & 3) != 0) {
                self->flags |= ENTITY_VISIBLE;
            } else {
                self->flags &= ~ENTITY_VISIBLE;
            }
        } else {
            self->flags |= ENTITY_VISIBLE;
            data->behavior &= 0xfe;
        }
    } else if ((data->behavior & 2) == 0) {
        int hit = Roll_CalincaTundra_TakeHit(self);
        if (hit != 0) {
            switch (hit) {
                case 1:
                    self->step = 7;
                    break;
                case 2:
                    self->step = 6;
                    break;
                case 3:
                    self->step = 8;
                    break;
            }
            ENTITY_RESET_PHASE(self);
        }
    }
    g_rollCalincaTundraFollowSteps[self->step](self);
    if (data->wallCooldown != 0) {
        data->behavior |= 1;
    }
    if (Roll_MoveWithCollision(self, &collision.collision, &collision.wallAngle) != 0) {
        self->airborne = 1;
        if ((data->behavior & 8) == 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (TryPlayerLiftEntity(self, 0x80) != 0 && (data->behavior & 0x80) == 0) {
        data->wallCooldown = 0;
        ENTITY_START_STATE(self, 2);
        self->flags |= ENTITY_VISIBLE;
        data->behavior |= 1;
    } else if ((data->behavior & 4) == 0 && IsPlayerExaminingEntity(self) != 0 && g_dialogueEvent.active == 0) {
        BeginDialogueWithEntity((EntityBody *)self, 0, 0, self->spawn.settings.spawnSetting4);
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    if ((data->sight & SIGHT_CHECK_DONE) != 0) {
        if ((data->sight & SIGHT_CHECK_BLOCKED) == 0) {
            data->targetX = data->playerX;
            data->targetZ = data->playerZ;
        }
        data->playerX = g_player.position.components.x.parts.units;
        data->playerZ = g_player.position.components.z.parts.units;
        lookFrom = GetModelPartPosition(self, 0);
        lookFrom->y -= 256;
        StartSightCheckToPlayer(self, 2, lookFrom, 0x400040, &data->sight, 8);
    }
}

/* 0x800F1860 */
void Roll_TurnHeadToward(Actor *self, int *target, int hasTarget)
{
    int turnStep;
    int difference;
    int halfStep;
    turnStep = (ROLL_TALKER_DATA(self)->behavior & 1) ? 128 : 64;
    if (hasTarget == 0) {
        if (self->headTurnData.headTurn < 0) {
            self->headTurnData.headTurn += 64;
            if (self->headTurnData.headTurn > 0) {
                self->headTurnData.headTurn = 0;
            }
        } else {
            self->headTurnData.headTurn -= 64;
            if (self->headTurnData.headTurn < 0) {
                self->headTurnData.headTurn = 0;
            }
        }
        if (self->headPitchData.headPitch < 0) {
            self->headPitchData.headPitch += 64;
            if (self->headPitchData.headPitch > 0) {
                self->headPitchData.headPitch = 0;
            }
        } else {
            self->headPitchData.headPitch -= 64;
            if (self->headPitchData.headPitch < 0) {
                self->headPitchData.headPitch = 0;
            }
        }
    } else {
        difference = ratan2((int)((uint32_t)self->position.components.x.value - target[0]),
                            (int)((uint32_t)self->position.components.z.value - target[2])) &
                     ANGLE_MASK;
        difference = ((self->rotation.heading + self->headTurnData.headTurn) & ANGLE_MASK) - (difference & ANGLE_MASK);
        if ((uint32_t)(difference + ANGLE_180) > ANGLE_360) {
            difference = (-difference ^ 0xfff) + 1;
        }
        halfStep = turnStep >> 1;
        if (difference < -halfStep) {
            self->headTurnData.headTurn += turnStep;
            if (self->headTurnData.headTurn > 768) {
                self->headTurnData.headTurn = 768;
            }
        } else if (difference > halfStep) {
            self->headTurnData.headTurn -= turnStep;
            if (self->headTurnData.headTurn < -768) {
                self->headTurnData.headTurn = -768;
            }
        }
        difference =
            self->headPitchData.headPitch + ((self->position.components.y.parts.units - ((short *)target)[3]) >> 1);
        if (difference < -32) {
            self->headPitchData.headPitch += 64;
            if (self->headPitchData.headPitch > 512) {
                self->headPitchData.headPitch = 512;
            }
        } else if (difference > 32) {
            self->headPitchData.headPitch -= 64;
            if (self->headPitchData.headPitch < -512) {
                self->headPitchData.headPitch = -512;
            }
        }
    }
    g_poseParts[1].pitch += self->headPitchData.headPitch;
    g_poseParts[1].heading += self->headTurnData.headTurn;
}

/* 0x800EB9BC */
void UpdateRoll_CalincaTundra(Actor *self)
{
    RollTundraData *data;
    int behavior;
    short angle;
    short pitch;
    PartPosition *headPosition;
    int delta;
    EntityStats *stats;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data = ROLL_TUNDRA_DATA(self);
    g_rollCalincaTundraStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
    }
    if ((data->behavior & ROLL_HOLD_FRAME) != 0) {
        angle = self->headTurnData.headTurn;
        if (angle < 0) {
            self->headTurnData.headTurn = angle + 64;
            if ((short)(angle + 64) > 0) {
                self->headTurnData.headTurn = 0;
            }
        } else {
            self->headTurnData.headTurn = angle - 64;
            if ((short)(angle - 64) < 0) {
                self->headTurnData.headTurn = 0;
            }
        }
        angle = self->headPitchData.headPitch;
        if (angle < 0) {
            self->headPitchData.headPitch = angle + 64;
            if ((short)(angle + 64) > 0) {
                self->headPitchData.headPitch = 0;
            }
        } else {
            self->headPitchData.headPitch = angle - 64;
            if ((short)(angle - 64) < 0) {
                self->headPitchData.headPitch = 0;
            }
        }
    } else {
        delta = ratan2(self->position.coordinates.x.value - g_player.position.coordinates.x.value,
                       self->position.coordinates.z.value - g_player.position.coordinates.z.value) &
                ANGLE_MASK;
        delta = ((self->rotation.heading + self->headTurnData.headTurn) & ANGLE_MASK) - delta;
        if ((uint32_t)(delta + ANGLE_180) > ANGLE_360) {
            delta = (-delta ^ 0xfff) + 1;
        }
        angle = self->headTurnData.headTurn;
        if (delta < -32) {
            self->headTurnData.headTurn = angle + 64;
            if ((short)(angle + 64) > 768) {
                self->headTurnData.headTurn = 768;
            }
        } else if (delta > 32) {
            self->headTurnData.headTurn = angle - 64;
            if ((short)(angle - 64) < -768) {
                self->headTurnData.headTurn = -768;
            }
        }
        delta = self->headPitchData.headPitch +
                ((self->position.coordinates.y.parts.units - g_player.position.coordinates.y.parts.units) >> 1);
        pitch = self->headPitchData.headPitch;
        if (delta < -32) {
            self->headPitchData.headPitch = pitch + 64;
            if ((short)(pitch + 64) > 512) {
                self->headPitchData.headPitch = 512;
            }
        } else if (delta > 32) {
            self->headPitchData.headPitch = pitch - 64;
            if ((short)(pitch - 64) < -512) {
                self->headPitchData.headPitch = -512;
            }
        }
    }
    g_poseParts[1].pitch += self->headPitchData.headPitch;
    g_poseParts[1].heading += self->headTurnData.headTurn;
    UpdateAnimationRootTransform(self);
    behavior = data->behavior;
    stats = g_entityStats[self->type];
    headPosition = GetModelPartPosition(self, 0);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    if ((behavior & 1) == 0) {
        if ((behavior & 0x10) == 0) {
            AddHitSphere(&headPosition->x, &data->hit, (uint32_t)self->index << 24 | 0xa8800a,
                         HIT_NO_DANGER_WARNING | HIT_BODY | HIT_TOUCH);
        } else {
            AddHitSphere(&headPosition->x, &data->hit, (uint32_t)self->index << 24 | 0x40803c,
                         stats->stunDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
        }
    }
    if (*(uint16_t *)&self->state != 2) {
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
    QueueCollisionProbe(self, 0, -1, 0);
}

/* 0x800EC6E8 */
void Roll_CalincaTundra_WanderUntilPlayerSeen(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int angleGap;
    int headingToPlayer;
    RollTundraData *data = ROLL_TUNDRA_DATA(self);

    switch (self->phase) {
        case 0:
            data->behavior = ROLL_HOLD_FRAME | ROLL_BOUNCES;
            self->animation = 1;
            self->velocity.z = -128;
            self->phase = 1;
        case 1:
            self->phase = 2;
            data->fallHeadingData.timer = 64;
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->moveHeading = headingToPlayer;
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->moveHeading = headingToPlayer;
            angleGap = (self->rotation.heading & ANGLE_MASK) - (headingToPlayer & ANGLE_MASK);
            if (ANGLE_360 < angleGap + 2048U) {
                angleGap = (-angleGap ^ ANGLE_MASK) + 1;
            }
            if (angleGap < 0) {
                self->moveHeading -= NEXT_RANDOM2() & 0x3FF;
            } else {
                self->moveHeading += NEXT_RANDOM2() & 0x3FF;
            }
        case 2:
            if (--data->fallHeadingData.timer == 0) {
                self->phase = 1;
            }
            break;
    }
    TurnEntityToward((EntityBody *)self, self->moveHeading, 64);
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
    if ((data->contact & (ROLL_CONTACT_WALL_X | ROLL_CONTACT_WALL_Z)) != 0) {
        self->moveHeading = self->rotation.heading;
        data->fallHeadingData.timer = 64;
    }
    if ((data->sight & SIGHT_CHECK_DONE) != 0 && (data->sight & SIGHT_CHECK_BLOCKED) == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

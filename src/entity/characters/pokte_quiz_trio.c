#include "angles.h"
#include "pose.h"
#include "ps1_libgte.h"
#include "zimmerman_glyde_gun.h"
#include "machine_master_callbacks.h"
#include "player.h"
#include "pokte_quiz_animation.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "machine_functions.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "save_state_views.h"
#include "scene_data.h"
#include "weapon_functions.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"

/* 0x800E7720 */
void PokteQuizTrio_Init(Actor *self, PokteQuizTrioData *data)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    self->collisionShape = &g_pokteQuizTrioCollisionShape;
    if (self->spawn.settings.spawnSetting4 != 0xff) {
        self->extraCollisionShapes = g_pokteQuizTrioExtraCollisionShape;
        self->extraCollisionShapeCount = 1;
    } else {
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
    }
    self->spawn.settings.spawnSetting3 = 0;
    SetEyesFrame(self, 0);
    ZeroWordRange(&self->data, &self->data.words[7]);
    UpdateMotionVectorState(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E7BDC */
uint32_t PokteQuizTrio_UpdateTalkPoses(Actor *self, PokteQuizTrioData *data)
{
    if (self->subPhase == 0) {
        data->behavior |= 0x10;
        self->subPhase++;
    } else if (!(data->behavior & 0x10) && ((signed char)self->animationStatus & ANIMATION_FINISHED)) {
        return 1;
    }
    switch (self->type) {
        case 0x58:
            switch (self->spawn.settings.spawnSetting) {
                case 1:
                    switch (data->talkPoseStep) {
                        case 0:
                            SetEyesFrame(self, 2);
                            self->animation = 2;
                            data->talkPoseStep++;
                            break;
                        case 1:
                            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                                self->animation = 3;
                                data->talkPoseStep++;
                            }
                            break;
                        case 2:
                            data->behavior &= ~0x10;
                            break;
                    }
                    break;
                case 2:
                    if (data->talkPoseStep == 0) {
                        SetEyesFrame(self, 2);
                        self->animation = 4;
                        data->talkPoseStep++;
                    }
                    if (data->talkPoseStep < 6) {
                        if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                            data->talkPoseStep++;
                        }
                    } else {
                        data->behavior &= ~0x10;
                    }
                    break;
                case 4:
                    switch (data->talkPoseStep) {
                        case 0:
                            SetEyesFrame(self, 1);
                            self->animation = 5;
                            data->talkPoseStep++;
                            break;
                        case 1:
                            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                                self->animation = 6;
                                data->talkPoseStep++;
                            }
                            break;
                        case 2:
                            data->behavior &= ~0x10;
                            break;
                    }
                    break;
                case 5:
                    if (data->talkPoseStep == 0) {
                        SetEyesFrame(self, 1);
                        self->animation = 7;
                        data->talkPoseStep++;
                    }
                    if (data->talkPoseStep < 6) {
                        if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                            data->talkPoseStep++;
                        }
                    } else {
                        data->behavior &= ~0x10;
                    }
                    break;
            }
            break;
        case 0x5f:
            switch (self->spawn.settings.spawnSetting) {
                case 1:
                    SetEyesFrame(self, 2);
                    self->animation = 4;
                    data->behavior &= ~0x10;
                    break;
                case 2:
                    SetEyesFrame(self, 2);
                    self->animation = 5;
                    data->behavior &= ~0x10;
                    break;
                case 4:
                    SetEyesFrame(self, 3);
                    self->animation = 6;
                    data->behavior &= ~0x10;
                    break;
                case 5:
                    SetEyesFrame(self, 3);
                    self->animation = 7;
                    data->behavior &= ~0x10;
                    break;
            }
            break;
        default:
            switch (self->spawn.settings.spawnSetting) {
                case 1:
                    SetEyesFrame(self, 1);
                    self->animation = 2;
                    data->behavior &= ~0x10;
                    break;
                case 2:
                    SetEyesFrame(self, 1);
                    self->animation = 3;
                    data->behavior &= ~0x10;
                    break;
                case 3:
                    SetEyesFrame(self, 1);
                    self->animation = 6;
                    data->behavior &= ~0x10;
                    break;
                case 4:
                    SetEyesFrame(self, 2);
                    self->animation = 4;
                    data->behavior &= ~0x10;
                    break;
                case 5:
                    SetEyesFrame(self, 2);
                    self->animation = 5;
                    data->behavior &= ~0x10;
                    break;
            }
            break;
    }
    return 0;
}

/* 0x800E7A48 */
void PokteQuizTrio_TalkToPlayer(Actor *self, PokteQuizTrioData *data)
{
    char phase;
    short lookTarget[4];
    phase = self->phase;
    switch ((uint8_t)phase) {
        case 0:
            data->behavior |= 1;
            self->animation = 0;
            g_dialogueEvent.npcAnimation = -1;
            *(uint8_t *)&data->talkStarted = 0;
            data->lookMode = 2;
            data->goalTilt = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (*(char *)&data->talkStarted == 0) {
                if (g_dialogueEvent.npcAnimation != 0xff) {
                    self->animation = g_dialogueEvent.npcAnimation;
                    g_dialogueEvent.npcAnimation = -1;
                    *(uint8_t *)&data->talkStarted = 1;
                }
            } else {
                if ((signed char)self->animationStatus == -1) {
                    if (self->type == 0x58) {
                        self->animation = 0;
                    } else if (self->type == 0x5f) {
                        self->animation = 2;
                    } else {
                        self->animation = 0;
                    }
                }
            }
            GetTargetEntityPosition(0, lookTarget);
            SetHeadTurnTowardPoint(self, data, lookTarget);
            if (g_dialogueEvent.active == 0) {
                if (self->type == 0x58) {
                    self->animation = 0;
                } else if (self->type == 0x5f) {
                    self->animation = 3;
                } else {
                    self->animation = 0;
                }
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            data->lookHoldTimer = 60;
            data->behavior &= ~1;
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800E74F4 */
void UpdatePokteQuizTrio_MayorsHome(Actor *self)
{
    PokteQuizTrioData *data;
    int floorHeight;
    uint32_t collision;
    uint32_t mapCollision;
    ShortVector hitCenter;
    self->previousAnimation = self->animation;
    data = (PokteQuizTrioData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    collision = self->entityCollision;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((collision & COLLISION_WALL) != 0 || self->touchedEntity != 0) {
        data->collisionFlags |= 0x21;
    }
    g_pokteQuizTrioMayorsHomeStates[self->state](self, data);
    data->collisionFlags = 0;
    if (self->variant == 0) {
        mapCollision = TestEntityMapCollision(self);
        if ((mapCollision & COLLISION_OFF_MAP) != 0) {
            data->collisionFlags |= 8;
        }
        if ((int)mapCollision < 0) {
            collision = MoveEntityWithMapCollision((struct EntityBody *)self);
            self->mapCollision = collision;
            if ((int)collision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            if ((collision & COLLISION_WALL) != 0) {
                data->collisionFlags |= 1;
            }
        }
        floorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = floorHeight;
    }
    PokteQuizTrio_StepAnimation(self, data);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    hitCenter.x = self->position.components.x.parts.units;
    hitCenter.y = self->position.components.y.parts.units - 48;
    hitCenter.z = self->position.components.z.parts.units;
    AddHitSphere(&hitCenter.x, &data->hit, (uint32_t)self->index << 24 | 0x400010, HIT_NO_DANGER_WARNING);
    collision = data->behavior;
    if ((collision & 4) != 0) {
        QueueCollisionProbe(self, 0, -1, 0);
    } else {
        self->touchedEntity = 0;
    }
    if ((collision & 8) != 0) {
        QueueCollisionBody(self);
        return;
    }
    self->entityCollision = 0;
}

/* 0x800E7F90 */
void PokteQuizTrio_SteerByMode(Actor *self, PokteQuizTrioData *data)
{
    EntityPosition targetFixed;
    short target[3];
    targetFixed.x.value = data->lookX * 0x10000;
    targetFixed.z.value = data->lookZ * 0x10000;
    target[0] = data->lookX;
    target[2] = data->lookZ;
    switch ((uint8_t)data->lookMode) {
        case 1:
            data->goalTilt = 0;
            data->goalTurn = 0;
            break;
        case 2:
            GetTargetEntityPosition(0, target);
            SetHeadTurnTowardPoint(self, data, target);
            break;
        case 3:
            data->goalTilt = 0;
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading,
                                                GetHeadingTo(&targetFixed, &self->position.coordinates)) +
                           256) < ANGLE_45) {
                SetHeadTurnTowardPoint(self, data, target);
            } else {
                data->goalTurn = 0;
            }
            break;
        case 4:
            target[1] = self->position.components.y.parts.units;
            PokteQuizTrio_SetHeadPitchTowardPoint(self, data, (ShortVector *)target);
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading,
                                                GetHeadingTo(&targetFixed, &self->position.coordinates)) +
                           256) < ANGLE_45) {
                SetHeadTurnTowardPoint(self, data, target);
            } else {
                data->goalTurn = 0;
            }
            break;
    }
}

/* 0x800E80F8 */
void GetTargetEntityPosition(uint32_t handle, short *position)
{
    EntityBody *entity;
    entity = 0;
    switch (GetEntityPool(handle)) {
        case 0:
            entity = (EntityBody *)&g_player;
            position[1] = g_player.partPositions[2].y >> g_mapScaleShift;
            break;
        case 0x20:
            entity = (EntityBody *)(g_actors + (int)(handle - ACTOR_FIRST_INDEX));
            position[1] = GetModelPartPosition(entity, 2)->y >> g_mapScaleShift;
            break;
    }
    position[0] = entity->position.components.x.parts.units;
    position[1] &= ~0x1f;
    position[2] = entity->position.components.z.parts.units;
}

/* 0x800E81D0 */
void PokteQuizTrio_StepAnimation(Actor *self, PokteQuizTrioData *data)
{
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    } else {
        if (self->spawn.settings.spawnSetting3 != 0) {
            ProcessPrimaryAnimationFrame(self);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
    }
    if (self->type == 0x82) {
        g_poseParts[3].pitch = ((int16_t)(data->headTilt << 8) >> 4) + g_poseParts[3].pitch;
        g_poseParts[3].heading = ((int16_t)(data->headTurn << 8) >> 4) + g_poseParts[3].heading;
    } else {
        g_poseParts[2].pitch = ((int16_t)(data->headTilt << 8) >> 4) + g_poseParts[2].pitch;
        g_poseParts[2].heading = ((int16_t)(data->headTurn << 8) >> 4) + g_poseParts[2].heading;
    }
    UpdateAnimationRootTransform(self);
}

/* 0x800E82A4 */
void SetHeadTurnTowardPoint(Actor *self, PokteQuizTrioData *data, short *point)
{
    int turn;
    int heading;
    heading =
        ratan2(self->position.components.x.parts.units - point[0], self->position.components.z.parts.units - point[2]);
    turn = ShortestAngleDelta12(self->rotation.heading, heading);
    if (turn > 768) {
        turn = 768;
    }
    if (turn < -768) {
        turn = -768;
    }
    data->goalTurn = turn >> 4;
}

/* 0x800E8324 */
void PokteQuizTrio_SetHeadPitchTowardPoint(Actor *self, PokteQuizTrioData *data, ShortVector *point)
{
    PartPosition *headPosition;
    int heightGap;
    int pitch;
    headPosition = GetModelPartPosition(self, 2);
    pitch = 0;
    heightGap = headPosition->y - point->y;
    if (heightGap > 64) {
        pitch = -192;
    }
    if (heightGap < -64) {
        pitch = 192;
    }
    data->goalTilt = pitch >> 4;
}

/* 0x800E77E0 */
void PokteQuizTrio_RunStateAndTurn(Actor *self, PokteQuizTrioData *data)
{
    g_pokteQuizTrioSteps[self->step](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        PokteQuizTrio_SteerByMode(self, data);
        if (data->lookHoldTimer != 0) {
            data->lookHoldTimer--;
        }
        TurnByteAngleFast(self, data);
        TurnByteAngleSlow(self, data);
    }
}

/* 0x800E7874 */
void PokteQuizTrio_TalkWhenExamined(Actor *self, PokteQuizTrioData *data)
{
    Player *player = &g_player;
    int result;
    int angleToPlayer;
    uint32_t headingToPlayer;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    if (self->spawn.settings.spawnSetting != 0) {
        result = PokteQuizTrio_UpdateTalkPoses(self, data);
        if (result == 0) {
            return;
        }
        SetEyesFrame(self, 0);
        self->spawn.settings.spawnSetting = 0;
        self->animation = 0;
        self->subPhase = 0;
        data->talkPoseStep = 0;
        return;
    }
    switch (self->phase) {
        case 0:
            self->animation = 0;
            data->behavior = 6;
            if (data->lookMode == 2) {
                ENTITY_START_PHASE(self, 2);
                break;
            }
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->lookMode = 1;
            result = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)player);
            if (result < 256) {
                headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                result = ShortestAngleDelta12(self->rotation.heading, headingToPlayer);
                if (result + 512U < 1024) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            data->lookMode = 2;
            result = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)player);
            headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angleToPlayer = ShortestAngleDelta12(self->rotation.heading, headingToPlayer);
            if (result > 384 || angleToPlayer + 640U > 1280) {
                data->lookHoldTimer = 0;
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer = 60;
    }
    if ((data->behavior & 1) == 0 && (result = IsPlayerExaminingEntity(self)) != 0 && g_dialogueEvent.active == 0) {
        BeginDialogueWithEntity((EntityBody *)self, 0x12, 0, self->spawn.settings.spawnSetting4);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED4E0 */
int TurnByteAngleFast(Actor *self, PokteQuizTrioData *data)
{
    int maxStep = 6;
    int step;
    step = ShortestAngleDelta12(data->headTurn, data->goalTurn);
    if ((uint32_t)(step + maxStep) > (uint32_t)(maxStep * 2)) {
        if (step > 0) {
            step = maxStep;
        }
        if (step < 0) {
            step = -maxStep;
        }
    }
    data->headTurn += step;
    return step;
}

/* 0x800ED550 */
int TurnByteAngleSlow(Actor *self, PokteQuizTrioData *data)
{
    int step;
    step = ShortestAngleDelta12(data->headTilt, data->goalTilt);
    if ((uint32_t)(step + 2) > 4) {
        if (step > 0) {
            step = 2;
        }
        if (step < 0) {
            step = -2;
        }
    }
    data->headTilt += step;
    return step;
}

#include "actor_damage_data.h"
#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "cannon_fish_snowlbit.h"
#include "carryable_actor_data.h"
#include "character_attack_tables.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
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
#include "jagd_krabbe.h"
#include "machine_master_callbacks.h"
#include "menu_data.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "object_functions.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "servbot.h"
#include "servbot_common_collision.h"
#include "servbot_ending.h"
#include "servbot_helpers.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "tron_story.h"
#include "walk_routes.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F0D54 */
CollisionShape g_servbotThrowerCollisionShape = {
    -16, 16, -64, 0, -16, 16,
};

/* 0x800F0D84 */
int16_t g_servbotBombMissDistances[4] = {
    128,
    -128,
    256,
    -256,
};

CollisionShape g_servbotCommonCollisionShape = {
    -16, 16, -64, 0, -16, 16,
};

extern ActorSceneFunc g_servbotEndingSteps[];

extern ActorSceneFunc g_servbotCutsceneScripts[];

/* 0x800ED474 */
void Servbot_TiltTowardTargetHeight(Actor *self, ServbotData *data, short *target)
{
    PartPosition *modelPartPosition;
    int heightDifference;
    int tilt;
    modelPartPosition = GetModelPartPosition(self, 1);
    tilt = 0;
    heightDifference = (int)modelPartPosition->y - (int)target[1];
    if (64 < heightDifference) {
        tilt = -192;
    }
    if (heightDifference < -64) {
        tilt = 192;
    }
    data->goalTilt = (char)(tilt >> 4);
}

/* 0x800EB934 */
void PickServbotRouteNode(Actor *self)
{
    uint8_t *links;
    uint8_t previousNode;
    int nextNode;
    int i;
    unsigned linkIndex;
    int linkCount;
    uint32_t seed;
    ServbotData *data = SERVBOT_DATA(self);
    linkCount = 0;
    links =
        (uint8_t *)&g_stageWalkRoutes[(signed char)self->spawn.settings.spawnSetting][(signed char)data->routePoint];
    linkIndex = 3;
    do {
        linkCount += ((links[linkIndex] ^ 0x80) >> 7);
    } while (linkIndex-- > 0);
    if (linkCount <= 1) {
        nextNode = (signed char)*links;
    } else {
        seed = NEXT_RANDOM_SEED2(g_randomSeed);
        i = (int)(seed & 0xffff) % linkCount;
        g_randomSeed = seed;
        if ((signed char)links[i] == data->previousRoutePoint) {
            i = (i + 1) % linkCount;
        }
        nextNode = (signed char)links[i];
    }
    previousNode = data->routePoint;
    data->routePoint = (uint8_t)nextNode;
    data->previousRoutePoint = previousNode;
}

/* 0x800EE7F8 */
void Servbot_PickRandomTurn(Actor *self)
{
    uint32_t turnKind;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    ServbotData *data = SERVBOT_DATA(self);
    if (((signed char)self->spawn.settings.spawnSetting2 & 0x80) == 0) {
        turnKind = self->spawn.settings.spawnSetting2 & 7;
        switch (turnKind) {
            case 0:
            case 4:
                data->lookMode = 1;
                break;
            case 1:
            case 2:
            case 5:
            case 6:
                data->lookMode = g_servbotTurnChoices[turnKind][NEXT_RANDOM2() & 7];
                break;
        }
    }
}

/* 0x800EB3D4 */
void Servbot_RunStep(Actor *self)
{
    int dialogueMode;
    ServbotData *data;
    int hitResult;
    data = SERVBOT_DATA(self);
    if ((data->behavior & SERVBOT_NO_TALK) == 0) {
        if (IsPlayerExaminingEntity(self) != 0 && g_dialogueEvent.active == 0) {
            if (self->spawn.settings.spawnSetting2 & 0x40)
                dialogueMode = 0x10;
            else
                dialogueMode = 0;
            BeginDialogueWithEntity((EntityBody *)self, dialogueMode, 0, self->spawn.settings.spawnSetting4);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->behavior & SERVBOT_IGNORES_HITS) == 0 && g_dialogueEvent.active == 0) {
        hitResult = Servbot_CheckHit(self);
        if ((data->behavior & SERVBOT_NO_HIT_REACTION) == 0) {
            switch (hitResult) {
                case 1:
                    data->lookMode = 1;
                    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, self->headTurnData.hitHeading) +
                                   ANGLE_90) < ANGLE_180) {
                        self->step = 6;
                    } else {
                        self->step = 8;
                    }
                    ENTITY_RESET_PHASE(self);
            }
        }
    }
    g_servbotSteps[self->step](self);
    Servbot_SteerByMode(self);
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer--;
        data->goalTurn = 0;
        data->goalTilt = 0;
    }
    TurnByteAngleFast(self, (PokteQuizTrioData *)data);
    TurnByteAngleSlow(self, (PokteQuizTrioData *)data);
    if (Servbot_MoveWithCollision(self) != 0) {
        switch (data->ledgeReaction) {
            case 1:
                self->step = 10;
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                self->step = 11;
                ENTITY_RESET_PHASE(self);
                break;
        }
    }
    if ((self->flags & ENTITY_ACTIVE) != 0 && g_dialogueEvent.active == 0) {
        if (TryPlayerLiftEntity(self, 0) != 0) {
            ENTITY_START_STATE(self, 2);
            SERVBOT_DATA(self)->behavior |= 8;
        }
    }
}

/* 0x800EDDF8 */
void FireJagdKrabbeShot(Actor *self)
{
    SceneObject *shot;
    PartPosition *partPosition;
    EntityPosition *shotPosition;
    EntityPosition target;
    LongVector muzzle;
    EntityRotation aim;
    int sideOffset;
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - WORLD_UNITS(100);
    target.z.value = g_player.position.components.z.value;
    aim.pitch = self->rotation.pitch;
    aim.roll = self->rotation.roll;
    if ((data->battleData.battle.status & JAGD_KRABBE_FIRE_BACKWARD) == 0) {
        aim.heading = self->rotation.heading;
        muzzle = RotateVectorYXZ(&aim, self->moveHeading << 4, 0, -5120);
    } else {
        if (self->step != 5) {
            aim.heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
        } else {
            aim.heading =
                (((int16_t)((NEXT_RANDOM2() << 6) & 0xf800) >> 8) + self->rotation.heading + ANGLE_180) & ANGLE_MASK;
        }
        sideOffset = self->moveHeading << 4;
        muzzle = RotateVectorYXZ(&aim, (self->moveHeading << 5) + sideOffset, 0, -5120);
    }
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        shot->type = 9;
        shot->variant = 3;
        shot->spawnFlags |= 2;
        shot->spawn.values.spawnValue = 0x40;
        shot->spawn.values.spawnValue2 = data->battleData.battle.stats->attackDamage;
        partPosition = GetModelPartPosition(self, 0);
        shot->position.components.x.value = (partPosition->x << 16) + muzzle.x;
        if ((data->battleData.battle.status & JAGD_KRABBE_FIRE_BACKWARD) == 0) {
            shot->position.components.y.value = (partPosition->y + 240 << 16) + muzzle.y;
        } else {
            shot->position.components.y.value = (partPosition->y - 192 << 16) + muzzle.y;
        }
        shot->position.components.z.value = (partPosition->z << 16) + muzzle.z;
        shotPosition = &shot->position.coordinates;
        aim.pitch = ANGLE_180 - GetPitchTo(&target, shotPosition);
        shot->rotation.pitch = aim.pitch;
        shot->rotation.heading = aim.heading;
        shot->rotation.roll = aim.roll;
    }
}

/* 0x800EB278 */
void Servbot_Init(Actor *self)
{
    int liveActors;
    Actor *actor;
    ServbotData *data = SERVBOT_DATA(self);
    ENTITY_START_STATE(self, 1);
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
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
    self->collisionShape = &g_servbotCollisionShape;
    if ((self->spawn.settings.spawnSetting2 & 8) == 0) {
        self->extraCollisionShapes = g_servbotSmallExtraShapes;
    } else {
        self->extraCollisionShapes = g_servbotLargeExtraShapes;
    }
    if ((signed char)self->spawn.settings.spawnSetting4 != -1) {
        self->extraCollisionShapeCount = 1;
    } else {
        self->extraCollisionShapeCount = 0;
    }
    self->extraCollisionShapeCount |= 2;
    ZeroWordRange(&self->data, &self->data.words[7]);
    if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting3) {
        actor = g_actors;
        for (liveActors = g_actorLiveMask; liveActors != 0; liveActors <<= 1) {
            if (liveActors < 0 && actor->type == 0xb &&
                (signed char)actor->spawn.settings.spawnSetting == (signed char)self->spawn.settings.spawnSetting3) {
                data->lookTarget = actor->index;
                break;
            }
            actor++;
        }
    }
    ENTITY_START_STATE(self, 1);
    Servbot_ChooseInitialState(self);
}

/* 0x800EBAE8 */
void Servbot_Thrower_Init(Actor *self)
{
    int life;
    EntityStats *stats;
    ServbotThrowerData *data = SERVBOT_THROWER_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->animation = 0;
    stats = g_entityStats[self->type];
    life = (uint16_t)stats[2].life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->rotation.heading &= ANGLE_MASK;
    self->collisionShape = &g_servbotThrowerCollisionShape;
    self->extraCollisionShapes = g_servbotThrowerExtraCollisionShapes;
    self->scale.z = 563;
    self->scale.y = 563;
    self->scale.x = 563;
    ZeroWordRange(data, &self->data.words[7]);
    data->homeHeading = self->rotation.heading;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EBDF0 */
void Servbot_Thrower_ThrowAtPlayer(Actor *self)
{
    EntityPosition *position;
    ServbotThrowerData *data = SERVBOT_THROWER_DATA(self);
    int heading;
    int distance;
    int target[3];
    ResidualVector shift;
    EntityBody *player = &g_playerEntity;
    switch (self->phase) {
        case 0:
            data->throwsLeft = 3;
            self->phase++;
        case 1:
            self->animation = 12;
            self->previousAnimation = ANIMATION_NONE;
            self->phase++;
            return;
        case 2:
            position = &self->position.coordinates;
            heading = GetHeadingTo(&player->position.coordinates, position);
            TurnEntityToward((EntityBody *)self, heading, 32);
            if (self->rotation.heading > data->homeHeading + 416) {
                self->rotation.heading = data->homeHeading + 416;
            }
            if (self->rotation.heading < data->homeHeading - 416) {
                self->rotation.heading = data->homeHeading - 416;
            }
            if ((signed char)self->animationFrame == 11) {
                PlaySoundAt(g_servbotThrowCries[(signed char)self->spawn.settings.spawnSetting], position);
                if (--data->throwsLeft == 0) {
                    distance = GetDistanceXZ(position, &player->position.coordinates);
                    if (distance < 48) {
                        distance = 48;
                    }
                    shift = MakeHeadingVectorXZ(self->rotation.heading, distance);
                    shift.y = -100;
                } else {
                    shift = MakeHeadingVectorXZ(self->rotation.heading, g_servbotBombMissDistances[NEXT_RANDOM2() & 3]);
                    shift.y = 0;
                }
                {
                    SceneObject *bomb;
                    target[0] = (uint32_t)player->position.components.x.value + ((uint32_t)shift.x << 16);
                    target[1] = (uint32_t)player->position.components.y.value + ((uint32_t)shift.y << 16);
                    target[2] = (uint32_t)player->position.components.z.value + ((uint32_t)shift.z << 16);
                    bomb = CreateStageObject();
                    if (bomb != 0) {
                        bomb->flags = ENTITY_ACTIVE;
                        bomb->type = 7;
                        bomb->variant = 0;
                        bomb->position.components.x.value = self->position.components.x.value;
                        bomb->position.components.y.value = self->position.components.y.value - WORLD_UNITS(64);
                        bomb->position.components.z.value = self->position.components.z.value;
                        bomb->rotation.pitch = 0;
                        bomb->rotation.heading = self->rotation.heading;
                        bomb->rotation.roll = 0;
                        bomb->moveHeading = 48;
                        *(ArcVelocity *)&bomb->velocity =
                            CalcArcVelocityAtAngle((uint8_t *)&bomb->position, target, -128, 64, 1024);
                        bomb->velocity.z = -bomb->velocity.z;
                        bomb->acceleration.y = 64;
                        bomb->spawn.values.spawnValue = g_entityStats[self->type][2].contactDamage;
                        bomb->spawn.values.spawnValue2 = -1;
                    }
                }
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                self->phase = 1;
                if (data->throwsLeft == 0) {
                    self->animation = 0;
                    data->throwTimer = (NEXT_RANDOM2() & 0xf) + 45;
                    self->phase = 4;
                    return;
                }
            }
            break;
        case 4:
            if (--data->throwTimer == 0) {
                self->phase = 0;
            }
            break;
    }
}

/* 0x800EC94C */
void Servbot_CalincaTundra_Variant1_PaceOnPerch(Actor *self)
{
    uint8_t *perchObject;
    uint32_t heading;
    PaddedShortVector partPoint;
    PaddedShortVector spot;
    PaddedShortVector *spots = g_servbotPerchSpots;
    ServbotPerchedData *data = SERVBOT_PERCHED_DATA(self);
    perchObject = g_stageEntities.bytes;
    partPoint.x = spots[self->variant].x;
    partPoint.y = spots[self->variant].y;
    partPoint.z = spots[self->variant].z;
    TransformPointByModelPart(perchObject, 2, &partPoint, &spot);
    if (data->timer != 0) {
        self->position.components.x.value = data->perchX << 16;
        self->position.components.y.value = data->perchY << 16;
        self->position.components.z.value = data->perchZ << 16;
        MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
        data->perchX = self->position.components.x.parts.units;
        data->perchY = self->position.components.y.parts.units;
        data->perchZ = self->position.components.z.parts.units;
        data->timer--;
    } else {
        data->timer = self->pitchSpeed;
        heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        TurnEntityToward((EntityBody *)self, (short)heading, 32);
        self->step++;
        self->phase = 0;
        self->subPhase ^= 1;
    }
    self->position.components.x.value = (spot.x + data->perchX) * 0x10000;
    self->position.components.y.value = (spot.y + data->perchY) * 0x10000;
    self->position.components.z.value = (spot.z + data->perchZ) * 0x10000;
}

/* 0x800E849C */
void Servbot_Ending_Init(Actor *self, void *context)
{
    uint8_t firstStep;
    ServbotSceneTrackData *data = SERVBOT_SCENE_TRACK_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    firstStep = self->spawn.settings.spawnSetting;
    self->flags |= (ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_servbotEndingCollisionShape;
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
    self->state = 1;
    self->step = firstStep;
    self->phase = 0;
    self->subPhase = 0;
    data->cue = 0;
    InitializeDualMotionTrack(data, g_servbotEndingEyeAnimations, 0);
    SetEyeAnimation(data, 0, 0);
    Servbot_Ending_RunStep(self, context);
}

/* 0x800E8584 */
void Servbot_Ending_RunStep(Actor *self, void *context)
{
    g_servbotEndingSteps[self->step](self, &g_eventScene);
}

/* 0x800EB658 */
void Servbot_Common_Init(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    Actor *actor;
    EntityStats *stats;
    uint32_t i;
    int liveActors;
    int life;
    if (AttachEntityModelDefault(self) == 0) {
        if ((self->variant & 0x7f) == 3)
            *self->spawn.removedFlag = 1;
        RemoveActor(self);
        return;
    }
    if (self->variant & 0x80) {
        liveActors = g_actorLiveMask;
        i = 23;
        actor = g_actors;
        do {
            if (liveActors < 0 && actor->type == 0xb && actor->index != self->index) {
                if ((self->variant & 0x7f) == 3)
                    *self->spawn.removedFlag = 1;
                RemoveActor(self);
                return;
            }
            liveActors <<= 1;
            actor++;
        } while (i-- > 0);
    }
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->animation = 0;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_servbotCommonCollisionShape;
    self->extraCollisionShapes = g_servbotCommonExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->scale.z = 563;
    self->scale.y = 563;
    self->scale.x = 563;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->moodData.behavior.offScreenTimer = 90;
    ENTITY_START_STATE(self, 1);
    switch (self->variant & 0x7f) {
        case 0:
        case 3:
            self->velocity.y = -768;
            self->velocity.z = -256;
            self->rotation.heading = NEXT_RANDOM2() & 0xff;
            self->rotation.heading <<= 4;
            break;
        case 1:
            self->step = 13;
            break;
        case 2:
            break;
    }
}

/* 0x800EC394 */
int Servbot_Kimotoma_ApplyDamage(Actor *self)
{
    int died;
    uint32_t damage;
    damage = SERVBOT_THROWER_DATA(self)->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}

/* 0x800EBFC4 */
void Servbot_Cutscene_RunVariant(Actor *self, EventScene *scene)
{
    g_servbotCutsceneScripts[self->variant](self, &g_eventScene);
}

/* 0x800EB01C */
void Servbot_Common_DoNothing(Actor *self)
{
}

/* 0x800EB024 */
void Servbot_Common_DoNothing2(Actor *self)
{
}

/* JP 0x800F449C; US 0x800F4A1C */
CollisionShape g_servbotCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

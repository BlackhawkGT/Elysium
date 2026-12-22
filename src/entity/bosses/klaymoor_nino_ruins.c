#include "actor_animation_status.h"
#include "angles.h"
#include "audio_state.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "character_attack_tables.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_model_parts.h"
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
#include "jagd_krabbe.h"
#include "klaymoor.h"
#include "klaymoor_aim_tables.h"
#include "klaymoor_calls.h"
#include "klaymoor_nino_step_calls.h"
#include "klaymoor_path_tests.h"
#include "klaymoor_pokte_states.h"
#include "klaymoor_pokte_step_calls.h"
#include "klaymoor_scene_states.h"
#include "klaymoor_train_scene_dispatch.h"
#include "klaymoor_work.h"
#include "libgpu.h"
#include "main_tables.h"
#include "map_floor_height.h"
#include "map_piece.h"
#include "map_sweep_runtime.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_group.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "packet_tags.h"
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
#include "retained_part_fade.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "shaded_quad.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_sparks.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "tron_story.h"
#include "weapon_functions.h"
#include "world_functions.h"
void ShowPurpleTopLifeGauge();


void Klaymoor_DrawSpriteAbovePart(Actor *self, KlaymoorVariant4Data *unusedStateData);
uint32_t Klaymoor_TakeDamage(Actor *self);

/* 0x800ED920 */
void Klaymoor_NinoRuins_SetDefeatedFlag(Actor *self)
{
    ENTITY_START_STATE(self, 3);
    if (self->variant == 0) {
        SetGameFlag(FLAG_FIRST_KLAYMOOR_DEFEATED);
        return;
    }
    SetGameFlag(FLAG_SECOND_KLAYMOOR_DEFEATED);
}

/* 0x800EDD50 */
void Klaymoor_NinoRuins_Variant1_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 18;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    ENTITY_SET_STATE(self, 1);
}

/* 0x800EDDB4 */
void Klaymoor_NinoRuins_Variant1_PlayAnimationForStep(Actor *self)
{
    switch (self->step) {
        case 1:
            self->animation = 20;
            self->animationPose = 0;
            break;
        case 2:
            self->animation = 21;
            self->animationPose = 0;
            break;
        case 3:
            self->animation = 19;
            self->animationPose = 0;
            break;
        case 4:
            self->animation = 22;
            self->animationPose = 0;
            break;
        case 5:
            self->animation = 23;
            self->animationPose = 0;
            break;
        case 6:
            self->animation = 24;
            self->animationPose = 0;
            break;
        case 7:
            self->animation = 25;
            self->animationPose = 0;
    }
    self->step = 0;
}

/* 0x800EDF18 */
void Klaymoor_NinoRuins_Variant2_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 28;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    ENTITY_SET_STATE(self, 1);
}

/* 0x800EE100 */
void Klaymoor_NinoRuins_Variant3_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->collisionShape = &g_klaymoorNinoRuinsVariant3CollisionShape;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->animation = 29;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    ENTITY_SET_STATE(self, 1);
}

/* 0x800EE470 */
void Klaymoor_NinoRuins_Variant4_Init(Actor *self, KlaymoorVariant4Data *data)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_klaymoorNinoRuinsVariant4CollisionShape;
    self->animation = 32;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    data->frameCount = 0;
    data->ringCount = 0;
    data->sparkPart = 0;
    ENTITY_SET_STATE(self, 1);
}

/* 0x800E92C8 */
void Klaymoor_TrainScenes_TalkOnCue5(Actor *self, void *data, EventScene *scene)
{
    int cueTime;
    cueTime = scene->actorTimeData.actor.actorTime;
    switch (cueTime) {
        /* Any number below 10 compiles the same here. */
        case 0:
            break;
        case 10:
            scene->actorTimeData.actor.speaker = 1;
            break;
        case 25:
            self->animation = 9;
            break;
        case 105:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800EE8AC */
void Klaymoor_Pokte_WalkInOnActorTime(Actor *self)
{
    EventScene *scene = &g_eventScene;
    KlaymoorPokteData *data = KLAYMOOR_POKTE_DATA(self);
    switch (self->phase) {
        case 0:
            data->timer = 63;
            data->holdAnimationFrame = 1;
            self->phase++;
        case 1:
            if ((uint8_t)scene->actorTimeData.actor.actorTime == 0) {
                break;
            }
            self->phase++;
            data->holdAnimationFrame = 0;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -80);
            if (data->timer != 0) {
                data->timer--;
            }
            if (data->timer == 0 && (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 1;
                self->phase++;
            }
            break;
        case 3:
            if (self->animationFrame < 10) {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -80);
            }
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

#define FADE_RING_FRAMES 0x8212c0

/* 0x800EE5C0 */
void Klaymoor_NinoRuins_ShadePartsWithRings(Actor *self, KlaymoorVariant4Data *data)
{
    switch (self->step) {
        case 1:
            self->animation = 33;
            self->animationPose = 0;
            self->step++;
            return;
        case 2:
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                Klaymoor_DrawSpriteAbovePart(self, data);
                self->step = 0;
                return;
            }
            break;
        case 3:
            self->animation = 34;
            self->animationPose = 0;
            self->step++;
            return;
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                self->animation = 35;
                self->animationPose = 0;
                self->step = 0;
                return;
            }
            break;
        case 5:
            Bola_NinoRuins_StartMotion1(self, (short *)data);
            self->step++;
        case 6:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->frameCount) < 0) {
                SpawnDustPuffRingScaledRaised(self, data->ringCount * 256, 0xf);
                data->ringCount++;
            }
            if (Klaymoor_SetModelPartShades(self, data) != 0) {
                self->step = 0;
            }
    }
}

/* 0x800EEB0C */
void Klaymoor_Pokte_TurnAndLeaveOnCue4(Actor *self)
{
    EventScene *scene = &g_eventScene;
    if (scene->cue == 4) {
        switch (self->phase) {
            case 0:
            case 1:
                if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                    self->position.components.x.parts.units += 73;
                    self->position.components.z.parts.units -= 43;
                    self->rotation.heading += 1792;
                    self->animation = 0;
                    self->phase = 2;
                }
                break;
            case 2:
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -80);
                if (scene->cueTime == 100) {
                    self->phase++;
                    self->flags &= ~ENTITY_VISIBLE;
                }
                break;
        }
    }
}

/* 0x800EC4A8 */
void Klaymoor_NinoRuins_ChooseAttack(Actor *self)
{
    KlaymoorData *data = KLAYMOOR_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 0;
            data->timer = (rand() & 7) + 10;
            break;
        case 1:
            if (--data->timer == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (self->variant == 0) {
                if ((g_playerStateBits & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) != 0 &&
                    (int16_t)self->life >= (int16_t)((int16_t)self->maxLife / 3)) {
                    ENTITY_START_STATE(self, 0x101);
                } else if (g_klaymoorAttackChoices[rand() & 0xf] == 0) {
                    ENTITY_START_STATE(self, 0x101);
                } else if ((uint32_t)(ShortestAngleDelta12(
                                          self->rotation.heading,
                                          GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates)) +
                                      ANGLE_135) < ANGLE_270) {
                    ENTITY_START_STATE(self, 0x201);
                } else {
                    ENTITY_START_STATE(self, 0x101);
                }
            } else {
                switch (g_klaymoorVariantAttackChoices[rand() & 7]) {
                    case 0:
                        ENTITY_START_STATE(self, 0x101);
                        break;
                    case 1:
                        if ((uint32_t)(ShortestAngleDelta12(
                                           self->rotation.heading,
                                           GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates)) +
                                       ANGLE_135) < ANGLE_270) {
                            ENTITY_START_STATE(self, 0x401);
                        } else {
                            ENTITY_START_STATE(self, 0x101);
                        }
                        break;
                    case 2:
                        if (ReadAreaSignal(data->wakeSignal, 2) != 0) {
                            ENTITY_START_STATE(self, 0x601);
                        } else if (data->roundCount > 8) {
                            ENTITY_START_STATE(self, 0x101);
                        } else {
                            ENTITY_START_STATE(self, 0x501);
                        }
                        break;
                    case 3:
                        ENTITY_START_STATE(self, 0x701);
                        break;
                }
            }
            break;
    }
}

/* 0x800EE820 */
uint32_t Klaymoor_SetModelPartShades(Actor *self, KlaymoorVariant4Data *data)
{
    int fadeStart;
    PartPosition *part;
    int shade;
    int color;
    signed char *fadeStarts;
    int partIndex;
    int fadeTimer;
    int fadeLevel;
    fadeTimer = (int)data->frameCount;
    partIndex = 15;
    fadeStarts = (signed char *)&g_klaymoorPartFadeStarts;
    self->tint = 0;
    fadeLevel = fadeTimer + 16;
    do {
        fadeStart = *fadeStarts;
        fadeStarts++;
        part = GetModelPartPosition(self, 0xf - partIndex);
        if (fadeTimer <= fadeStart) {
            shade = fadeLevel - fadeStart;
            if (shade < 0) {
                shade = 0;
            }
            color = shade | (shade << 5) | (shade << 10);
        } else {
            color = ENTITY_TINT_NORMAL;
        }
        part->blend = color;
        partIndex--;
    } while (partIndex != 0);
    fadeTimer--;
    if (fadeTimer < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    data->frameCount = (short)fadeTimer;
    return 0;
}

/* 0x800EC354 */
void Klaymoor_NinoRuins_Fight(Actor *self)
{
    int value;
    KlaymoorData *data = KLAYMOOR_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    g_klaymoorNinoRuinsSteps[self->step](self);
    if ((data->status & 2) == 0) {
        value = Klaymoor_TakeDamage(self);
        if (value < 0) {
            ENTITY_START_STATE(self, 2);
        }
    }
    if ((uint16_t)data->hitCooldown != 0) {
        data->hitCooldown--;
    }
    switch ((uint8_t)(data->frameCount)) {
        case 0:
            value = (short)self->maxLife * 3;
            if ((int)(int16_t)self->life < ((int)value / 4)) {
                data->frameCount++;
                PlaySoundAt(0x1fa, &self->position.coordinates);
            }
            break;
        case 1:
            if ((int)(int16_t)self->life < (short)self->maxLife * 2) {
                data->frameCount++;
                PlaySoundAt(0x1fb, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            if (((int)(int16_t)self->life < (short)self->maxLife * 4)) {
                data->frameCount++;
                PlaySoundAt(0x1fc, &self->position.coordinates);
                return;
            }
            break;
    }
}

/* 0x800EDBB4 */
uint32_t Klaymoor_StepAngle(Actor *self, int delta, int maxStep)
{
    KlaymoorData *data = KLAYMOOR_DATA(self);
    if ((uint32_t)(delta + maxStep) <= (uint32_t)(maxStep * 2)) {
        data->aimHeading += (short)delta;
        return 0;
    }
    if (delta > maxStep) {
        data->aimHeading += (short)maxStep;
    } else {
        data->aimHeading -= (short)maxStep;
    }
    return 1;
}

/* 0x800EDC0C */
uint32_t AddClampedDelta(Actor *self, int delta, int maxStep)
{
    KlaymoorData *data = KLAYMOOR_DATA(self);
    if ((unsigned)((uint32_t)(delta + maxStep)) <= (uint32_t)(maxStep * 2)) {
        data->aimPitch += (short)delta;
        return 0;
    }
    if (delta > maxStep) {
        data->aimPitch += (short)maxStep;
    } else {
        data->aimPitch -= (short)maxStep;
    }
    return 1;
}

/* 0x800EE35C */
void UpdateKlaymoor_NinoRuins_Variant4(Actor *self)
{
    KlaymoorVariant4Data *data = (KlaymoorVariant4Data *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_klaymoorNinoRuinsVariant4States[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (int)(signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        if (data->sparkPart != 0) {
            Klaymoor_SpawnSmokeNearPart(self, data);
        }
        AddShadow((struct EntityBody *)self, 128, 352, 0);
    }
}

/* 0x800EE660 */
void UpdateKlaymoor_Pokte(Actor *self)
{
    KlaymoorPokteData *data;
    self->previousAnimation = self->animation;
    data = KLAYMOOR_POKTE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_klaymoorPokteStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->holdAnimationFrame == 0) {
                StepPrimaryAnimation(self);
            } else {
                ProcessPrimaryAnimationFrame(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 96, 256, 0);
        }
    }
}

/* 0x800EDF7C */
void Klaymoor_NinoRuins_Variant2_PlayAnimationForStep(Actor *self, uint16_t *sinkTimer)
{
    uint8_t step;
    step = self->step;
    switch (step) {
        case 1:
            self->animation = 26;
            self->animationPose = 0;
            self->step = 0;
            break;
        case 2:
            self->animation = 27;
            self->animationPose = 0;
            self->step = 0;
            return;
        case 3:
            *sinkTimer = 128;
            ENTITY_SET_STATE(self, 2);
            return;
    }
}

/* 0x800EDFDC */
void Klaymoor_NinoRuins_Variant2_Slide(Actor *self, short *sinkTimer)
{
    *sinkTimer -= 1;
    if (*sinkTimer != 0) {
        self->position.components.z.value -= 0x80000;
        return;
    }
    ENTITY_SET_STATE(self, 1);
}

/* 0x800EE85C */
void Klaymoor_Pokte_RunStep(Actor *self)
{
    uint16_t floorHeight;
    g_klaymoorPokteSceneSteps[self->step](self);
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
}

/* 0x800EEA04 */
void Klaymoor_Pokte_AnimateOnCue1(Actor *self)
{
    EventScene *scene = &g_eventScene;
    if (scene->cue == 1) {
        switch (scene->cueTime) {
            case 0:
                self->animation = 2;
                break;
            case 46:
                self->animation = 3;
                break;
            case 180:
                self->animation = 4;
                break;
            case 220:
                self->animation = 5;
                break;
            case 256:
                self->animation = 6;
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                break;
        }
        return;
    }
}

/* 0x800EE4F8 */
void Klaymoor_NinoRuins_Variant4_SparkFromParts(Actor *self, KlaymoorVariant4Data *data)
{
    switch ((data->frameCount)++) {
        case 0:
            data->sparkSetting = 1;
            data->sparkKind = 4;
            data->sparkPart = 11;
            return;
        case 10:
            data->sparkSetting = -1;
            data->sparkKind = 4;
            data->sparkPart = 14;
            return;
        case 20:
            data->sparkSetting = 1;
            data->sparkKind = 4;
            data->sparkPart = 9;
            return;
        case 30:
            data->sparkSetting = -1;
            data->sparkKind = 4;
            data->sparkPart = 8;
            ENTITY_SET_STATE(self, 2);
    }
}

/* 0x800E91E4 */
void Klaymoor_TrainScenes_TalkOnCue2(Actor *self, void *data, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 5;
            self->previousAnimation = ANIMATION_NONE;
            self->turnSpeed = 0;
            return;
        case 48:
            self->animation = 6;
            scene->actorTimeData.actor.speaker = 1;
            return;
        case 150:
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 224:
            self->animation = 7;
    }
}

/* 0x800E8D14 */
void UpdateKlaymoor_TrainScenes(Actor *self)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_klaymoorTrainScenesStates[self->state](self, data, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              (uint32_t)data->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((struct EntityBody *)self, 128, 256, 0);
    }
}

/* 0x800E9268 */
void Klaymoor_TrainScenes_TalkOnCue4(Actor *self, void *data, EventScene *scene)
{
    int cueTime;
    cueTime = scene->actorTimeData.actor.actorTime;
    switch (cueTime) {
        case 0:
            self->animation = 7;
            return;
        case 50:
            self->animation = 8;
            scene->actorTimeData.actor.speaker = 1;
            return;
        case 117:
            scene->actorTimeData.actor.speaker = 0;
            return;
    }
}

/* 0x800EE2FC */
void Klaymoor_NinoRuins_Variant3_PlayCuedAnimation(Actor *self)
{
    switch (self->step) {
        case 1:
            self->animation = 31;
            self->animationPose = 0;
            self->step++;
            break;
        case 2:
            if (ACTOR_ANIMATION_STATUS(self) == -1) {
                self->animation = 32;
                self->animationPose = 0;
                self->step = 0;
                return;
            }
            break;
    }
}

/* 0x800ECE0C */
void Klaymoor_NinoRuins_FireWave(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int targetHeading;
    SceneObject *shot;
    KlaymoorData *data = KLAYMOOR_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            self->animation = 1;
            self->phase++;
            data->timer = g_klaymoorAimTimes[rand() & 7];
        case 1:
            targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, targetHeading) + ANGLE_45) < ANGLE_90) {
                self->phase++;
                self->animation = 11;
                PlaySoundAt(0x1f5, &self->position.coordinates);
                return;
            }
            if (--data->timer == 0) {
                ENTITY_START_STATE(self, 0x101);
            }
            TurnEntityToward((struct EntityBody *)self, targetHeading, 64);
            return;
        case 2:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->animation = 12;
                self->phase++;
                data->timer = 30;
                shot = CreateStageObject();
                if (shot != 0) {
                    shot->flags = 1;
                    shot->type = 0x26;
                    shot->variant = 3;
                    shot->spawnFlags |= 2;
                    shot->spawn.spawnSettings = 5;
                    KLAYMOOR_PROJECTILE_DATA(shot)->parent = self;
                    PlaySoundAt(SOUND_KLAYMOOR_WAVE_SHOT, &shot->position.coordinates);
                    return;
                }
            }
            break;
        case 3:
            if (--data->timer == 0) {
                self->animation = 13;
                self->phase++;
                PlaySoundAt(0x1f6, &self->position.coordinates);
                return;
            }
            break;
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                ENTITY_START_STATE(self, 1);
            }
            break;
    }
}

uint8_t g_klaymoorAttackChoices[16] = {
    0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0,
};

uint8_t g_klaymoorVariantAttackChoices[8] = {
    0, 0, 0, 1, 1, 2, 2, 3,
};

/* 0x800F460C */
ActorFunc g_klaymoorPokteStates[] = {
    Klaymoor_Pokte_Init,
    Klaymoor_Pokte_RunStep,
};

/* 0x800EE910 */
void Klaymoor_SpawnSmokeNearPart(Actor *self, KlaymoorVariant4Data *data)
{
    PartPosition *partPoint;
    ModelPartGroup *partGroup;
    Model *spark;
    partGroup = GetModelPartGroup(self, data->sparkPart >> 2);
    partPoint = &partGroup->positions[data->sparkPart & 3];
    spark = CreateStageModel();
    if (spark != 0) {
        spark->flags = 1;
        *(uint32_t *)&spark->type = 0x120003;
        spark->spawnFlags |= SPAWN_LATE_UPDATE;
        spark->position.components.x.value = (partPoint->x + ((int)(NEXT_RANDOM2() & 0x7f) - 64)) * 0x10000;
        spark->position.components.y.value = (partPoint->y + ((int)(NEXT_RANDOM2() & 0x7f) - 64)) * 0x10000;
        spark->position.components.z.value = (partPoint->z + ((int)(NEXT_RANDOM2() & 0x7f) - 64)) * 0x10000;
        spark->spawn.settings.spawnSetting = data->sparkSetting;
        spark->spawn.settings.spawnSetting2 = data->sparkKind;
        *(signed char *)&spark->spawn.settings.spawnSetting3 = -0x20;
        spark->spawn.settings.spawnSetting4 = 0;
    }
    data->sparkPart = 0;
}

/* 0x800EDA10 */
uint32_t Klaymoor_NinoRuins_AimAheadOfPlayer(Actor *self)
{
    EntityPosition aimPoint;
    EntityPosition headPosition = {0}; /* original stack */
    PaddedShortVector headSpot;
    PaddedShortVector playerSpot;
    Player *player = &g_player;
    KlaymoorData *data = KLAYMOOR_DATA(self);
    PartPosition *head;
    int delta;
    int z;
    uint32_t turning;
    aimPoint = player->position.coordinates;
    head = GetModelPartPosition(self, 7);
    headPosition.x.parts.units = head->x;
    headPosition.y.parts.units = head->y;
    headPosition.z.parts.units = head->z;
    READ_ORIGINAL_STACK_FRACTIONS(headPosition, 0x1F800310); /* original stack */
    playerSpot.x = player->position.coordinates.y.parts.units - 100;
    playerSpot.z = (short)GetDistanceXZ(&aimPoint, &headPosition);
    headSpot.x = head->y;
    headSpot.z = 0;
    delta = ShortestAngleDelta12(data->aimPitch, GetHeadingToShort(&headSpot.x, &playerSpot.x));
    if (delta < 0) {
        delta = 0;
    }
    turning = AddClampedDelta(self, delta, 128);
    delta = playerSpot.z >> 8;
    if (delta > 7) {
        delta = 7;
    }
    delta = g_klaymoorLeadFactors[delta];
    z = delta * (player->position.coordinates.z.parts.units - player->previousPosition.z.parts.units);
    delta *= (player->position.coordinates.x.parts.units - player->previousPosition.x.parts.units);
    MovePositionAtHeading(&aimPoint, player->rotation.heading, delta << 4, 0, z << 4);
    delta = ShortestAngleDelta12(self->rotation.heading + data->aimHeading, GetHeadingTo(&aimPoint, &headPosition));
    delta += data->aimLead;
    return turning | Klaymoor_StepAngle(self, delta, 128);
}

/* 0x800EC068 */
void UpdateKlaymoor_NinoRuins(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    KlaymoorData *data;
    EntityStats *stats;
    uint32_t noLockOn;
    void *headPoint;
    self->previousAnimation = self->animation;
    data = KLAYMOOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_klaymoorNinoRuinsStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        g_poseParts[3].pitch += data->aimPitch;
        g_poseParts[6].pitch += data->aimPitch;
        g_poseParts[2].heading += data->aimHeading;
        UpdateAnimationRootTransform(self);
        WriteOriginalStackLoopRegisters(0x1F800348); /* original stack */
        stats = g_entityStats[self->type] + self->variant;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((data->status & KLAYMOOR_NO_HIT_SPHERE) == 0) {
            noLockOn = (data->status >> 7) << 19;
            headPoint = GetModelPartPosition(self, 2);
            AddHitSphere(headPoint, &data->hit,
                         (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                             stats->hitStrength << 9 | stats->stunDamage >> 2,
                         stats->contactDamage | HIT_BODY);
        }
        WriteOriginalStackForShadowFloor(self, 0x1F800348, 256, 0); /* original stack */
        AddShadow((struct EntityBody *)self, 100, 256, 0);
    }
}

/* 0x800ED000 */
void Klaymoor_NinoRuins_FireDriftingShots(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int heading;
    SceneObject *shot;
    KlaymoorData *data = KLAYMOOR_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->animation = 2;
            data->timer = 8;
            PlaySoundAt(SOUND_KLAYMOOR_DRIFTING_SHOTS_START, &self->position.coordinates);
            break;
        case 1:
            self->phase++;
            heading = self->subPhase++;
            heading <<= 9;
            heading -= (rand() & 0x1ff) + 1;
            self->moveHeading = heading;
        case 2:
            if (Klaymoor_StepAngle(self, ShortestAngleDelta12(data->aimHeading, self->moveHeading), 128) == 0 &&
                ACTOR_ANIMATION_STATUS(self) < 0) {
                self->animation = 3;
                self->phase++;
                shot = CreateStageObject();
                if (shot != 0) {
                    data->roundCount++;
                    shot->flags = 1;
                    shot->type = 0x26;
                    shot->variant = 4;
                    shot->rotation.heading = self->rotation.heading + data->aimHeading;
                    shot->spawnFlags |= 2;
                    shot->spawn.settings.spawnSetting = 6;
                    KLAYMOOR_PROJECTILE_DATA(shot)->parent = self;
                    PlaySoundAt(SOUND_KLAYMOOR_DRIFTING_SHOT, &shot->position.coordinates);
                }
            }
            break;
        case 3:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                if (--data->timer == 0) {
                    self->animation = 4;
                    self->phase++;
                } else {
                    self->phase = 1;
                    self->animation = 2;
                }
            }
            break;
        case 4:
            if (Klaymoor_StepAngle(self, ShortestAngleDelta12(data->aimHeading, 0), 128) == 0 &&
                ACTOR_ANIMATION_STATUS(self) < 0) {
                ENTITY_START_STATE(self, 1);
            }
            break;
    }
}

/* 0x800EC9E0 */
void Klaymoor_NinoRuins_FireElectricShots(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int headingToPlayer;
    int value;
    SceneObject *shot;
    KlaymoorData *data = KLAYMOOR_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            self->animation = 1;
            self->phase++;
            data->timer = g_klaymoorAimTimes[rand() & 7];
            PlaySoundAt(g_klaymoorAimSounds[rand() & 1], &self->position.coordinates);
        case 1:
            value = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, value) + ANGLE_45) < ANGLE_90) {
                self->animation = 5;
                self->phase++;
                return;
            }
            if (--data->timer == 0) {
                ENTITY_START_STATE(self, 0x101);
            }
            TurnEntityToward((struct EntityBody *)self, value, 64);
            return;
        case 2:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase++;
                if (self->life < (short)((short)self->maxLife / 3) && (rand() & 1) != 0 &&
                    (g_playerStateBits & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) != 0) {
                    self->animation = 7;
                    self->velocity.y = -256;
                    self->acceleration.y = 21;
                    data->aimLead = 64 - (rand() & 0x7f);
                } else {
                    self->animation = 6;
                }
                for (value = 0; value < 4; value++) {
                    shot = CreateStageObject();
                    if (shot != 0) {
                        shot->flags = 1;
                        shot->type = 0x26;
                        shot->variant = 1;
                        shot->spawnFlags |= 2;
                        shot->spawn.settings.spawnSetting = value;
                        shot->spawn.settings.spawnSetting2 = 0;
                        KLAYMOOR_PROJECTILE_DATA(shot)->parent = self;
                        PlaySoundAt(SOUND_KLAYMOOR_ELECTRIC_SHOT, &shot->position.coordinates);
                    }
                }
                return;
            }
            break;
        case 3:
            if (self->animation == 7) {
                if (ACTOR_ANIMATION_STATUS(self) < 0) {
                    self->phase++;
                    self->animation = 8;
                    data->volleysLeft = GetEntityFloorHeight((struct EntityBody *)self);
                }
                self->position.components.y.parts.units += self->velocity.y >> 4;
                self->velocity.y += self->acceleration.y;
                headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, headingToPlayer + data->aimLead, 32);
                return;
            }
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                ENTITY_START_STATE(self, 1);
                return;
            }
            break;
        case 4:
            self->position.components.y.parts.units += self->velocity.y >> 4;
            self->velocity.y += self->acceleration.y;
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, headingToPlayer, 32);
            if (data->volleysLeft <= self->position.components.y.parts.units) {
                self->animation = 9;
                self->phase++;
                self->position.components.y.parts.units = data->volleysLeft;
                return;
            }
            break;
        case 5:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                shot = CreateStageObject();
                if (shot != 0) {
                    shot->flags = 1;
                    shot->type = 0x26;
                    shot->variant = 2;
                    shot->spawnFlags |= 2;
                    shot->spawn.settings.spawnSetting = 4;
                    KLAYMOOR_PROJECTILE_DATA(shot)->parent = self;
                    PlaySoundAt(0x1eb, &shot->position.coordinates);
                }
                self->phase++;
                data->timer = 10;
                PlaySoundAt(0x1f4, &self->position.coordinates);
                return;
            }
            break;
        case 6:
            if (--data->timer == 0) {
                self->animation = 10;
                self->phase++;
                return;
            }
            break;
        case 7:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                ENTITY_START_STATE(self, 1);
            }
    }
}

/* 0x800ED554 */
void Klaymoor_TestLinkedEntityPaths(Actor *self)
{
    KlaymoorData *data = KLAYMOOR_DATA(self);
    EntityPosition testPoint;
    ShortVector start;
    ShortVector target;
    Model *linked;
    int i;
    int distance;
    int value;
    for (i = 0; i < 2; i++) {
        value = data->linkedModelIds[i];
        if (value < 0) {
            return;
        }
        linked = GetEntityByHandle(value);
        distance = 0;
        do {
            testPoint = linked->position.coordinates;
            value = linked->rotation.pitch;
            distance += 4096;
            MovePositionAtHeading(&testPoint, linked->rotation.heading, 0,
                                  (((int16_t(*)[2])rcossin_tbl)[value & ANGLE_MASK][0] /
                                   ((int16_t(*)[2])rcossin_tbl)[value & ANGLE_MASK][1]) >>
                                      8,
                                  distance);
        } while (TestLineMapCollision(&testPoint, &linked->position.coordinates, &g_klaymoorPathTestShape,
                                      GetEntityCollisionGroup(linked->index)) >= 0);
        do {
            testPoint = linked->position.coordinates;
            distance -= 256;
            MovePositionAtHeading(&testPoint, linked->rotation.heading, 0,
                                  (((int16_t(*)[2])rcossin_tbl)[value & ANGLE_MASK][0] /
                                   ((int16_t(*)[2])rcossin_tbl)[value & ANGLE_MASK][1]) >>
                                      8,
                                  distance);
        } while (TestLineMapCollision(&testPoint, &linked->position.coordinates, &g_klaymoorPathTestShape,
                                      GetEntityCollisionGroup(linked->index)) < 0);
        distance >>= 4;
        distance += 16;
        if ((uint32_t)(linked->turnSpeed + 64) <= 128) {
            linked->turnSpeed += linked->turnAcceleration;
        }
        linked->rotation.heading += linked->turnSpeed;
        linked->pitchSpeed += linked->pitchAcceleration;
        linked->rotation.pitch = (((int16_t(*)[2])rcossin_tbl)[linked->pitchSpeed & 0xfff][1] << 5) >> 12;
        EFFECT_MODEL_DATA(linked)->extra.beamLength = distance;
        target.x = g_player.position.components.y.parts.units - 120;
        target.z = GetDistanceXZ(&g_player.position.coordinates, &linked->position.coordinates);
        start.x = linked->position.components.y.parts.units;
        start.z = 0;
        linked->rotation.pitch += GetHeadingToShort(&start.x, &target.x);
        linked->position.components.x.value = self->position.components.x.value;
        linked->position.components.z.value = self->position.components.z.value;
        MovePositionAtHeading(&linked->position.coordinates, linked->rotation.heading, 0, 0, -768);
    }
}

extern ActorDataSceneFunc g_klaymoorTrainScenesActions[];

/* 0x800E8ECC */
void Klaymoor_TrainScenes_RunAction(Actor *self, void *track, EventScene *scene)
{
    ActorDataSceneFunc action;
    if (scene->actorTimeData.actor.actorPart != 0xff) {
        action = g_klaymoorTrainScenesActions[scene->actorTimeData.actor.actorCue];
        if (action)
            action(self, track, scene);
    }
}

extern CollisionShape g_klaymoorTrainScenesCollisionShape;

/* 0x800E8E28 */
void Klaymoor_TrainScenes_Init(Actor *self, void *data, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->animation = 0;
    self->airborne = 0;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_klaymoorTrainScenesCollisionShape;
    self->previousAnimation = ANIMATION_NONE;
    ENTITY_START_STATE(self, 1);
    Klaymoor_TrainScenes_RunAction(self, data, scene);
}

extern Handler g_klaymoorNinoRuinsVariant1States[];

/* 0x800EDC64 */
void UpdateKlaymoor_NinoRuins_Variant1(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_klaymoorNinoRuinsVariant1States[self->state](self, &self->data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 352, 0);
    }
}

extern Handler g_klaymoorNinoRuinsVariant2States[];

/* 0x800EDE2C */
void UpdateKlaymoor_NinoRuins_Variant2(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_klaymoorNinoRuinsVariant2States[self->state](self, &self->data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 352, 0);
    }
}

extern Handler g_klaymoorNinoRuinsVariant3States[];

/* 0x800EE014 */
void UpdateKlaymoor_NinoRuins_Variant3(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_klaymoorNinoRuinsVariant3States[self->state](self, &self->data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 352, 0);
    }
}

/* 0x800EC264 */
void Klaymoor_NinoRuins_Init(Actor *self)
{
    KlaymoorData *data = (KlaymoorData *)&self->data;
    EntityStats *stats;
    int areaSignal;
    int life;
    int result;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life << 4;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_klaymoorNinoRuinsCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    *(uint32_t *)data = 0;
    areaSignal = FindAreaSignalForEntity(self, (uint32_t)self->variant);
    data->areaSignal = areaSignal;
    result = FindAreaSignal(0x40, 0x26, 4);
    data->wakeSignal = (char)result;
    ENTITY_START_STATE(self, 1);
    ShowPurpleTopLifeGauge((unsigned char *)self, 3, 5);
}

/* 0x800EE790 */
void Klaymoor_Pokte_Init(Actor *self)
{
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
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = g_klaymoorPokteCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    life <<= 4;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, 2560);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EC6E4 */
void Klaymoor_NinoRuins_FireBulletVolleys(Actor *self)
{
    char shotsLeft;
    KlaymoorData *data = (KlaymoorData *)&self->data;
    SceneObject *shot;
    int value;
    uint32_t result;
    struct {
        PaddedShortVector localMuzzle;
        PaddedShortVector muzzle;
    } points;
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->animation = 2;
            result = rand();
            data->volleysLeft = (uint16_t)(uint8_t)g_klaymoorVolleyCounts[result & 7];
            value = rand();
            data->aimLead = 32 - ((uint16_t)value & 0x3f);
            data->timer = 0;
            PlaySoundAt(SOUND_KLAYMOOR_GUN_ATTACK_START, &self->position.coordinates);
        case 1:
            if (data->timer != 0) {
                data->timer--;
                return;
            }
            result = Klaymoor_NinoRuins_AimAheadOfPlayer(self);
            if (result == 0) {
                self->phase++;
                data->shotsLeft = 3;
                data->timer = 0;
                return;
            }
            break;
        case 2:
            /* Fire on the frame after the timer reaches zero. */
            if ((*(signed char *)&self->animationStatus < 0) && (--data->timer == -1)) {
                data->timer = 2;
                shotsLeft = data->shotsLeft - 1;
                data->shotsLeft = shotsLeft;
                if (shotsLeft == 0) {
                    self->animation = 3;
                    self->previousAnimation = ANIMATION_NONE;
                    self->phase++;
                }
                shot = CreateStageObject();
                if (shot != 0) {
                    points.localMuzzle.x = 0;
                    points.localMuzzle.y = 133;
                    points.localMuzzle.z = 0;
                    TransformPointByModelPart(self, 7, &points.localMuzzle, &points.muzzle);
                    shot->flags = 1;
                    shot->type = 9;
                    shot->variant = 0x8d;
                    shot->spawnFlags |= 2;
                    shot->position.components.x.parts.units = (uint16_t)points.muzzle.x;
                    shot->position.components.y.parts.units = (uint16_t)points.muzzle.y;
                    shot->position.components.z.parts.units = (uint16_t)points.muzzle.z;
                    shot->rotation.pitch = data->aimPitch;
                    shot->rotation.heading = self->rotation.heading + (data->aimHeading);
                    shot->rotation.roll = 0;
                    shot->spawn.values.spawnValue = 0x32;
                    shot->spawn.values.spawnValue2 =
                        (uint16_t)g_entityStats[self->type][self->variant].typeValues.klaymoor.bulletDamage;
                    return;
                }
            }
            break;
        case 3:
            if (*(signed char *)&self->animationStatus < 0) {
                data->volleysLeft--;
                if (data->volleysLeft == 0) {
                    self->animation = 4;
                    self->phase++;
                } else {
                    self->phase = 1;
                    data->timer = 2;
                    value = rand();
                    data->aimLead = 32 - ((uint16_t)value & 0x3f);
                }
                return;
            }
            break;
        case 4:
            value = ShortestAngleDelta12(data->aimHeading, 0);
            result = Klaymoor_StepAngle(self, value, 128);
            value = ShortestAngleDelta12(data->aimPitch, 0);
            result |= AddClampedDelta(self, value, 128);
            if ((*(signed char *)&self->animationStatus < 0) && (result == 0)) {
                ENTITY_START_STATE(self, 1);
            }
    }
}

/* 0x800EEAA8 */
void Klaymoor_Pokte_TurnOnCue3(Actor *self)
{
    EventScene *scene = &g_eventScene;
    if (scene->cue == 3) {
        switch (scene->cueTime) {
            case 0:
                self->rotation.heading += ANGLE_90;
                self->animation = 7;
                break;
            case 260:
                self->animation = 8;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
                break;
        }
    }
}

uint8_t g_klaymoorVolleyCounts[8] = {
    4, 3, 3, 3, 3, 3, 3, 4,
};

CollisionShape g_klaymoorNinoRuinsCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F45F4 */
CollisionShape g_klaymoorPokteCollisionShape[2] = {
    /* 0 */ { -32, 32, -32, 0, -32, 32 },
    /* 1 */ { -128, 128, -32, 0, -128, 128 },
};

/* 0x800EEB20 */
void Klaymoor_DrawSpriteAbovePart(Actor *self, KlaymoorVariant4Data *unusedStateData)
{
    PaddedShortVector sparklePoint;
    PackedPoint screen;
    PackedPoint corner;
    short depth;
    PartPosition *head;
    short radius;
    int i;
    short angle;
    short rayAngle;
    uint32_t *firstPacket;
    uint32_t *bucket;
    uint32_t *packet;

    head = &((ModelPartGroup *)GetModelPartGroup(self, 0))->positions[2];
    sparklePoint.x = head->x;
    sparklePoint.y = head->y - 88;
    sparklePoint.z = head->z;
    angle = ANGLE_45;
    TransformPlayerRenderVector(&sparklePoint.x, &screen);
    radius = ProjectRenderVector(&head->x, 32, &depth);
    corner.coordinates.x = screen.coordinates.x += 4;
    HookScreenPointMoved(&screen); /* frame interpolation */
    i = 0;
    corner.coordinates.y = screen.coordinates.y - ((radius * 3) >> 3);
    firstPacket = g_nextPacket;
    packet = firstPacket;
    do {
        ((DR_MODE *)packet)->code[0] = 0xe1000200;
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), 2);
        packet += GPU_PACKET_WORDS(DR_MODE);
        ((ShadedQuad *)packet)->c3 = 0x38ffffff;
        ((ShadedQuad *)packet)->c2 = 0x38ffffff;
        ((ShadedQuad *)packet)->c1 = 0x38ffffff;
        ((ShadedQuad *)packet)->c0 = 0x38ffffff;
        ((ShadedQuad *)packet)->xy0 = corner.packed.xy;
        ((ShadedQuad *)packet)->xy2 = screen.packed.xy;
        rayAngle = (NEXT_RANDOM2() & 0x1f) + angle + 112;
        angle += 256;
        ((ShadedQuad *)packet)->xy1 =
            (screen.coordinates.x + ((radius * SIN(rayAngle)) >> 12)) |
            ((uint32_t)(screen.coordinates.y - ((radius * *(rcossin_tbl + (rayAngle & ANGLE_MASK) * 2 + 1)) >> 12))
             << 16);
        if (i == 3) {
            corner.coordinates.x = screen.coordinates.x;
            corner.coordinates.y = screen.coordinates.y + ((radius * 3) >> 3);
        } else {
            corner.packed.xy =
                (screen.coordinates.x + ((radius * 3 * SIN(angle)) >> 14)) |
                ((uint32_t)(screen.coordinates.y - ((radius * 3 * *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1)) >> 14))
                 << 16);
        }
        ((ShadedQuad *)packet)->xy3 = corner.packed.xy;
        HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
        ((ShadedQuad *)packet)->tag = PACKET_TAG((ShadedQuad *)packet + 1, 8);
        packet += GPU_PACKET_WORDS(ShadedQuad);
        i++;
    } while (i < 4);
    if (depth < 1) {
        depth = 1;
    }
    bucket = g_orderingTable + depth;
    ((ShadedQuad *)packet - 1)->tag = *bucket | 0x8000000;
    *bucket = PACKET_ADDRESS(firstPacket);
    g_nextPacket = packet;
}

/* 0x800E8F1C */
void Klaymoor_TrainScenes_WalkForward(Actor *self, void *data, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->animation = 1;
        self->velocity.z = 57;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
}

/* 0x800ED960 */
uint32_t Klaymoor_TakeDamage(Actor *self)
{
    int result;
    uint32_t damage;
    uint16_t *hurtSounds;
    KlaymoorData *data = KLAYMOOR_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        if (*(uint16_t *)&data->hitCooldown == 0) {
            result = rand();
            data->hitCooldown = ((uint16_t)result & 0x7f) + 300;
            hurtSounds = (uint16_t *)&g_klaymoorHurtSounds;
            PlaySoundAt((uint32_t)hurtSounds[rand() & 3], &self->position.coordinates);
        }
        self->tint = ENTITY_TINT_FLASH;
        result = AddEntityLife(self, -damage);
        if (result != 0) {
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800EE170 */
void Klaymoor_NinoRuins_Variant3_FallAndLand(Actor *self)
{
    int i;
    Unit *debris;
    uint32_t seed;
    switch (self->step) {
        case 0:
            self->velocity.y = 128;
            self->step++;
            break;
        case 1:
            self->velocity.y += 48;
            if (self->velocity.y > 768) {
                self->velocity.y = 768;
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
    i = TestEntityMapCollision(self);
    if (i < 0) {
        MoveEntityWithMapCollision((struct EntityBody *)self);
        StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 64);
        StartVibration(0x601, 0x618e0);
        i = 0;
        do {
            debris = CreateCommonUnit();
            if (debris != 0) {
                debris->flags = 1;
                *(uint32_t *)&debris->type = 0x1a0003;
                debris->spawnFlags |= SPAWN_LATE_UPDATE;
                debris->position.x = self->position.components.x.parts.units;
                debris->position.y = self->position.components.y.parts.units;
                debris->position.z = self->position.components.z.parts.units;
                seed = NEXT_RANDOM2();
                debris->spawn.values.spawnValue = (i << 8) + (seed & 0xff);
                debris->spawn.values.spawnValue2 = 0;
            }
            i++;
        } while (i < 16);
        self->animation = 30;
        self->previousAnimation = ANIMATION_NONE;
        self->animationPose = 0;
        ENTITY_SET_STATE(self, 2);
    }
}

/* 0x800E8F64 */
void Klaymoor_TrainScenes_WalkInAndTalk(Actor *self, void *data, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 57;
            self->turnSpeed = 0;
            self->step = 0;
            break;
        case 24:
            scene->actorTimeData.actor.speaker = 3;
            self->velocity.z = 40;
            self->step = 1;
            break;
        case 48:
            self->animation = 2;
            self->velocity.z = 29;
            break;
        case 61:
            self->velocity.z = 0;
            self->turnSpeed = 9;
            break;
        case 102:
            self->animation = 3;
            break;
        case 122:
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 405:
        case 640:
        case 743:
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 98:
        case 385:
        case 620:
        case 715:
        case 858:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 585:
            self->animation = 4;
            self->turnSpeed = -14;
            self->step = 2;
            break;
        case 613:
            self->animation = 5;
            break;
    }
    switch (self->step) {
        case 1:
            if ((self->turnSpeed == 0) ||
                (self->rotation.heading = self->rotation.heading + self->turnSpeed, self->rotation.heading < 3456)) {
                break;
            }
            self->rotation.heading = 3456;
            self->turnSpeed = 0;
            self->step = 0;
            break;
        case 2:
            if (((self->turnSpeed == 0)) || (self->rotation.heading = self->rotation.heading + self->turnSpeed,
                                             ANGLE_270 < self->rotation.heading)) {
                break;
            }
            self->rotation.heading = ANGLE_270;
            self->turnSpeed = 0;
            self->step = 0;
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
}

/* 0x800ED210 */
void Klaymoor_NinoRuins_SignalProjectiles(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    char currentPhase;
    int random;
    KlaymoorData *data = KLAYMOOR_DATA(self);
    currentPhase = self->phase;
    switch ((uint8_t)currentPhase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->animation = 14;
            random = rand();
            data->timer = ((uint16_t)random & 0x1f) + 5;
            PlaySoundAt(SOUND_KLAYMOOR_SIGNAL_PROJECTILES_START, &self->position.coordinates);
            break;
        case 1:
            if (*(signed char *)&self->animationStatus < 0 && --data->timer == 0) {
                self->animation = 15;
                self->phase++;
                RaiseAreaSignal((uint32_t)data->areaSignal, 1);
                return;
            }
            break;
        case 2:
            if (((*(signed char *)&self->animationStatus < 0))) {
                ENTITY_START_STATE(self, 1);
                return;
            }
            break;
    }
}

uint16_t g_klaymoorHurtSounds[4] = {
    0x1ED,
    0x1EE,
    0x1EF,
    0x1F0,
};

/* 0x800ED310 */
void Klaymoor_NinoRuins_SweepTwinBeams(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    KlaymoorData *data = (KlaymoorData *)&self->data;
    PartPosition *partPosition;
    Model *model;
    int i;
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->animation = 16;
            break;
        case 1:
            if ((signed char)self->animationPose == 0x14)
                PlaySoundAt(0x1f9, &self->position.coordinates);
            if ((signed char)self->animationStatus < 0) {
                self->phase++;
                data->timer = 48;
                partPosition = GetModelPartPosition(self, 0);
                for (i = 0; i < 2; i++) {
                    data->linkedModelIds[i] = -1;
                    model = CreateStageModel();
                    if (model == 0)
                        break;
                    data->linkedModelIds[i] = model->index;
                    model->flags = 1;
                    model->type = 0x56;
                    model->subPhase = 30;
                    model->variant = 1;
                    model->position.components.x.parts.units = partPosition->x;
                    model->position.components.y.parts.units = partPosition->y;
                    model->position.components.z.parts.units = partPosition->z;
                    model->rotation.pitch = 0;
                    model->rotation.heading = (i << 11) + (int16_t)(self->rotation.heading + ANGLE_90);
                    model->rotation.roll = 0;
                    model->pitchSpeed = i << 10;
                    model->pitchAcceleration = 128;
                    model->turnSpeed = 0;
                    model->turnAcceleration = 8;
                    if (i != 0) {
                        *(int16_t *)&model->pitchAcceleration = -128;
                        *(int16_t *)&model->turnAcceleration = -8;
                    }
                    PlaySoundAt(SOUND_KLAYMOOR_BEAM, &model->position.coordinates);
                }
            }
            break;
        case 2:
            Klaymoor_TestLinkedEntityPaths(self);
            if (--data->timer == 0) {
                ENTITY_START_PHASE(self, 3);
                self->animation = 17;
                for (i = 0; i < 2; i++) {
                    if (data->linkedModelIds[i] < 0)
                        break;
                    ((EntityHeader *)GetEntityByHandle(data->linkedModelIds[i]))->state = 2;
                }
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0)
                ENTITY_START_STATE(self, 1);
            break;
    }
}

#include "angles.h"
#include "barrell_opening_work.h"
#include "barrell_scene.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_shadows.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "libgte.h"
#include "main_tables.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "opening_character_calls.h"
#include "part_swap_sequence.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_event_helpers.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800E9050 */
void Barrell_Ending_ApplyCuedStep(Actor *self, uint8_t *cues)
{
    uint8_t *cueIndex = self->data.bytes;
    uint16_t *cue;
    uint16_t cueTime;
    cue = (uint16_t *)(cues + (uint32_t)*cueIndex * 4);
    cueTime = *cue;
    if ((cueTime != 65535) && (cueTime == g_eventSceneFrame)) {
        self->subPhase = (char)cue[1];
        (*cueIndex)++;
    }
}

/* 0x800E8614 */
void UpdateBarrell_OpeningPart1(Actor *self)
{
    BarrellOpeningWork *motion;
    int floorHeight;
    int attached;
    motion = (BarrellOpeningWork *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    motion->animationPose = self->animationPose;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        ZeroWordRange(motion, &self->data.words[7]);
        self->collisionShape = &g_barrellOpeningPart1CollisionShape;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 0;
        motion->animationFlags = 0;
        motion->animationPose = 0;
        motion->animationFrame = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        self->turnSpeed = 0;
        self->pitchSpeed = 0;
        self->turnAcceleration = 0;
        self->pitchAcceleration = 0;
        floorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = floorHeight;
        motion->parts.table = g_barrellOpeningPart1PartSwaps;
        motion->parts.set = 0;
        motion->parts.step = 0;
        motion->parts.timer = 0;
        motion->parts.done = 0;
        ENTITY_START_STATE(self, 1);
    }
    g_barrellOpeningPart1Scenes[(signed char)self->spawn.settings.spawnSetting](self, motion, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        /* Each stage file has its own copy of this part-swap routine. */
        Barrell_OpeningPart1_StepPartSwap(self, &motion->parts);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (uint32_t)motion->animationFrame);
        } else {
            if ((motion->animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (int)motion->animationPose);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E7E60 */
void Barrell_SceneWalkAnimation9To10(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_barrellMotion->cues.pair = 0;
            self->animation = 9;
            self->phase = 0;
            break;
        case 359:
            self->animation = 10;
            break;
        case 426:
            self->velocity.z = 40;
            break;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
    Barrell_AdvanceMotionScript(g_barrellSceneWalkAnimation9To10EyeCues, g_barrellSceneWalkAnimation9To10MouthCues);
}

/* 0x800E8DBC */
void Barrell_Ending_Init(Actor *self)
{
    int attached;
    CollisionShape **collisionShape = &self->collisionShape;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= (ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN);
    self->animation = 0;
    *collisionShape = &g_barrellEndingCollisionShape;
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
    SCENE_ACTOR_DATA(self)->faceData.unusedStartupByte = 0;
    self->state = 1;
    self->step = 0;
}

/* 0x800E8E3C */
void Barrell_OpeningPart1_StepPartSwap(Actor *self, PartSwapSequence *sequence)
{
    FaceStep *cue;
    if (*(signed char *)&sequence->done == 0 && sequence->table != 0) {
        cue = sequence->table[*(signed char *)&sequence->set] + *(signed char *)&sequence->step;
        switch (cue->frame) {
            case 0:
                self->parts[11].display |= PART_HIDDEN;
                self->parts[1].display &= ~PART_HIDDEN;
                break;
            case 1:
                self->parts[1].display |= PART_HIDDEN;
                self->parts[11].display &= ~PART_HIDDEN;
                break;
        }
        if (++*(signed char *)&sequence->timer >= cue->frames) {
            switch (cue->command) {
                case 1:
                    sequence->done = 1;
                    break;
                case 2:
                    sequence->step = 0;
                    break;
                case 4:
                    sequence->step += cue->argument;
                    break;
                default:
                    sequence->step++;
                    break;
            }
            sequence->timer = 0;
        }
    }
}

/* 0x800E7FFC */
void Barrell_SceneAnimation0To2(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_barrellMotion->cues.pair = 0;
            self->animation = 0;
            break;
        case 200:
            self->animation = 1;
            break;
        case 345:
            self->animation = 2;
            break;
    }
    Barrell_AdvanceMotionScript(g_barrellSceneAnimation0To2EyeCues, g_barrellSceneAnimation0To2MouthCues);
}

/* 0x800E83AC */
void Barrell_OpeningPart2_SwapParts(Actor *self)
{
    switch (self->phase) {
        case 0:
            break;
        case 1:
            if (((self->subPhase >> 2) & 1) != 0) {
                *(signed char *)&self->parts[1].display |= PART_HIDDEN;
                *(signed char *)&self->parts[10].display |= PART_HIDDEN;
                self->parts[11].display &= ~PART_HIDDEN;
            } else {
                self->parts[1].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[10].display |= PART_HIDDEN;
                *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            }
            self->subPhase++;
            break;
        case 2:
            self->parts[1].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[10].display |= PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            self->phase = 0;
            self->subPhase = 0;
            break;
        case 3:
            *(signed char *)&self->parts[1].display |= PART_HIDDEN;
            self->parts[10].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            self->phase = 0;
            self->subPhase = 0;
            break;
    }
}

/* 0x800E8194 */
void Barrell_OpeningPart2_TurnOnCue8(Actor *self, EventScene *scene)
{
    int attached;
    SceneActorData *motion = (SceneActorData *)&self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_barrellOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            self->phase = 3;
            break;
        case 1:
            if (((scene->cue == 8)) && (scene->cueTime == 1)) {
                ENTITY_SET_STATE(self, 2);
                self->rotation.heading = -640;
                return;
            }
            break;
        case 2:
            break;
    }
}

/* 0x800E7FA0 */
void Barrell_OpeningPart2_MoveAndTalkOnCues(Actor *self, EventScene *scene)
{
    SceneActorData *motion;
    char cue;
    motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_barrellOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 1:
            cue = scene->cue;
            if (cue == 2) {
                if (scene->cueTime == 301) {
                    self->position.components.x.parts.units = 244;
                    self->position.components.z.parts.units = 1684;
                }
            } else if (cue == 3) {
                switch (scene->cueTime) {
                    case 1:
                        self->position.components.x.parts.units = 180;
                        self->position.components.z.parts.units = 1732;
                        self->animation = 1;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 31:
                        self->phase = 1;
                        break;
                    case 71:
                        self->phase = 2;
                        break;
                    case 131:
                        self->animation = 2;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        self->phase = 3;
                        break;
                    case 211:
                        self->animation = 3;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        self->position.components.x.parts.units = 256;
                        self->position.components.z.parts.units = 1528;
                        self->rotation.heading = 136;
                        break;
                    case 232:
                        self->velocity.z = -8;
                        break;
                    case 272:
                        self->velocity.z = 0;
                        break;
                }
            } else if (cue == 4) {
                ENTITY_SET_STATE(self, 2);
            }
            break;
        case 2:
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    }
}

/* 0x800E8468 */
void Barrell_SwapPartVisibility(Actor *self)
{
    switch (self->phase) {
        case 0:
            break;
        case 1:
            if (((self->subPhase >> 2) & 1) != 0) {
                *(signed char *)&self->parts[1].display |= PART_HIDDEN;
                *(signed char *)&self->parts[10].display |= PART_HIDDEN;
                self->parts[11].display &= ~PART_HIDDEN;
            } else {
                self->parts[1].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[10].display |= PART_HIDDEN;
                *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            }
            self->subPhase++;
            break;
        case 2:
            self->parts[1].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[10].display |= PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            self->phase = 0;
            self->subPhase = 0;
            break;
    }
}

/* 0x800E7AE8 */
void UpdateBarrell_AfterForbiddenIsland(Actor *self)
{
    g_barrellMotion = (BarrellMotion *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_barrellAfterForbiddenIslandStates[self->state](self);
}

/* 0x800E7B8C */
void Barrell_AfterForbiddenIsland_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    self->acceleration.z = 0;
    self->acceleration.y = 0;
    self->acceleration.x = 0;
    self->turnSpeed = 0;
    self->pitchSpeed = 0;
    self->turnAcceleration = 0;
    self->pitchAcceleration = 0;
    self->scale.z = 512;
    self->scale.y = 512;
    self->scale.x = 512;
    InitializeDualMotionTrack(&g_barrellMotion->face, g_barrellAfterForbiddenIslandEyeAnimations,
                              g_barrellAfterForbiddenIslandMouthAnimations);
    SetEyeAnimation(&g_barrellMotion->face, 0, 0);
    SetMouthAnimation(&g_barrellMotion->face, 0, 0);
    Barrell_AfterForbiddenIsland_RunSceneStepAndAnimate(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E7C74 */
void Barrell_AfterForbiddenIsland_RunSceneStepAndAnimate(Actor *self)
{
    g_barrellAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    Barrell_AfterForbiddenIsland_StepPartSwap(self);
}

/* 0x800E7DFC */
void Barrell_SceneAnimation7To8(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_barrellMotion->cues.pair = 0;
            self->animation = 7;
            break;
        case 10:
            self->animation = 8;
            break;
    }
    Barrell_AdvanceMotionScript(g_barrellSceneAnimation7To8EyeCues, g_barrellSceneAnimation7To8MouthCues);
}

/* 0x800E8080 */
void Barrell_SceneAnimation3To5(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_barrellMotion->cues.pair = 0;
            self->animation = 5;
            break;
        case 20:
            self->animation = 3;
            break;
        case 300:
            self->animation = 4;
            break;
    }
    Barrell_AdvanceMotionScript(g_barrellSceneAnimation3To5EyeCues, g_barrellSceneAnimation3To5MouthCues);
}

/* 0x800E7DF8 */
void UpdateBarrell_OpeningPart2(Actor *self)
{
    int animation;
    int frame;
    int floorHeight;
    short shadowCenter[3];
    SceneActorData *motion = (SceneActorData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_barrellOpeningPart2Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            floorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = floorHeight;
        }
        Barrell_OpeningPart2_SwapParts(self);
        if ((self->animation != self->previousAnimation) ||
            ((motion->motionCueIndicesData.animation.animationFlags &
              (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0)) {
            animation = self->animation;
            if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                frame = motion->heldFrame;
            } else {
                frame = motion->motionCueIndicesData.animation.animationFrame;
            }
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)animation, (uint32_t)frame);
        } else {
            StepPrimaryAnimation(self);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
            shadowCenter[0] =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.key.primaryKey;
            shadowCenter[1] =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.key.secondaryKey;
            shadowCenter[2] =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.key.cuePlayed;
            AddShadowAt((EntityBody *)self, shadowCenter, motion->shadowWidth, motion->shadowDepth,
                        (short)(signed char)motion->shadowXData.shadow.shadowSize);
        }
    }
}

/* 0x800E8268 */
void Barrell_OpeningPart2_TalkOnCue16(Actor *self, EventScene *scene)
{
    SceneActorData *motion;
    int state = self->state;
    motion = SCENE_ACTOR_DATA(self);
    switch (state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_barrellOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 4;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            break;
        case 1:
            if (scene->cue == 16) {
                switch (scene->cueTime) {
                    case 21:
                        motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                    case 86:
                    case 151:
                        self->phase = state;
                        return;
                    case 71:
                    case 121:
                    case 201:
                        self->phase = 2;
                        return;
                }
            }
            break;
    }
}

/* 0x800E7FE8 */
void UpdateBarrell_SulphurBottomScene(Actor *self)
{
    ShortVector shadowCenter;
    SceneActorData *motion = (SceneActorData *)&self->data;

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_barrellSulphurBottomSceneVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        Barrell_SwapPartVisibility(self);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)motion->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags &
                 (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
            shadowCenter.x =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.key.primaryKey;
            shadowCenter.y =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.key.secondaryKey;
            shadowCenter.z =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.key.cuePlayed;
            AddShadowAt((EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        (short)(signed char)motion->shadowXData.shadow.shadowSize);
        }
    }
}

/* 0x800E8328 */
void Barrell_SulphurBottomScene_Stand(Actor *self, EventScene *scene)
{
    int attached;
    SceneActorData *motion = (SceneActorData *)&self->data;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_barrellSulphurBottomSceneCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 3;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        motion->motionCueIndicesData.animation.animationFrame = 0;
    }
}

/* 0x800E83C8 */
void Barrell_SulphurBottomScene_Stand2(Actor *self, EventScene *scene)
{
    int attached;
    SceneActorData *motion = (SceneActorData *)&self->data;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_barrellSulphurBottomSceneCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 3;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        motion->motionCueIndicesData.animation.animationFrame = 0;
    }
}

/* 0x800E7D14 */
void UpdateBarrell_AfterGeetzBattle(Actor *self)
{
    uint16_t floorHeight;
    ShortVector shadowCenter;
    SceneActorData *motion = (SceneActorData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_barrellAfterGeetzBattleVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if ((self->velocity.x != 0) || (self->velocity.z != 0)) {
            MoveEntityLocal((EntityBody *)self, (int)self->velocity.x, 0, (int)self->velocity.z);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            floorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = floorHeight;
        }
        Barrell_SwapPartVisibility(self);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)motion->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags &
                 (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
            shadowCenter.x =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.key.primaryKey;
            shadowCenter.y =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.key.secondaryKey;
            shadowCenter.z =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.key.cuePlayed;
            AddShadowAt((EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        (short)(signed char)motion->shadowXData.shadow.shadowSize);
        }
    }
}

/* 0x800E8E5C */
void Barrell_SulphurBottom_Init(Actor *self, EventScene *scene)
{
    int variant;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    variant = self->variant;
    self->flags |= ENTITY_VISIBLE;
    if (variant == 0) {
        self->animation = 1;
    } else if (variant == 1) {
        self->animation = 5;
    } else if (variant == 2) {
        self->animation = 6;
    }
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = -256;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    (*(uint32_t *)&SCENE_ACTOR_DATA(self)->faceData.swaps.partSwaps) = 0;
    SCENE_ACTOR_DATA(self)->faceData.swaps.cueReacted = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800E8F74 */
void Barrell_SulphurBottomDeck_Variant0_ReactToCues(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    int step = self->step;
    switch (step) {
        case 0:
            switch (scene->cueTime) {
                case 148:
                    data->faceData.swaps.cueReacted = 1;
                    return;
                case 178:
                    self->phase = 1;
                    return;
                case 304:
                    self->phase = 2;
                    self->step = 1;
                    return;
            }
            break;
        case 1:
            if ((scene->cue == 1) && (scene->cueTime == 1)) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = 256;
                self->position.components.z.parts.units = -96;
                self->rotation.heading = ANGLE_180;
                self->step = 2;
                return;
            }
            break;
        case 2:
            switch (scene->cueTime) {
                case 20:
                    self->animation = 2;
                    self->phase = 1;
                    return;
                case 418:
                    self->animation = 3;
                    self->phase = 1;
                    return;
                case 948:
                    self->animation = 4;
                    self->phase = 1;
                    return;
                case 173:
                case 548:
                case 1028:
                    self->phase = step;
                    return;
            }
            break;
    }
}

/* 0x800E90D4 */
void Barrell_SulphurBottomDeck_Variant1_ReactToCues(Actor *self, EventScene *scene)
{
    SceneActorData *motion = (SceneActorData *)&self->data;
    switch (scene->cueTime) {
        case 20:
            motion->faceData.swaps.cueReacted = 1;
            self->phase = 1;
            break;
        case 62:
            self->phase = 2;
            return;
            break;
    }
}

/* 0x800E9110 */
void Barrell_SulphurBottomDeck_Variant2_ReactToCues(Actor *self, EventScene *scene)
{
    SceneActorData *motion = (SceneActorData *)&self->data;
    switch (scene->cueTime) {
        case 20:
            motion->faceData.swaps.cueReacted = 1;
            break;
        case 70:
            self->phase = 1;
            return;
        case 104:
            self->phase = 2;
            return;
    }
}

/* 0x800E8E90 */
/* The ending table passes a scene even to steps that only update parts. */
void Barrell_Ending_CloseMouth(Actor *self, EventScene *scene)
{
    self->parts[1].display &= ~PART_HIDDEN;
    *(signed char *)&self->parts[10].display |= PART_HIDDEN;
    *(signed char *)&self->parts[11].display |= PART_HIDDEN;
}

/* 0x800E8EBC */
void Barrell_Ending_TalkOnCues(Actor *self, EventScene *scene)
{
    switch (self->phase) {
        case 0:
            self->animation = 1;
            self->phase++;
            self->parts[1].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[10].display |= PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            break;
        case 1:
            if (*(signed char *)&self->animationStatus < 0) {
                self->phase = 2;
            }
            break;
        case 2:
            break;
    }
    Barrell_Ending_ApplyCuedStep(self, (unsigned char *)g_barrellEndingTalkCues);
    Barrell_Ending_SwapParts(self);
}

/* 0x800E8F84 */
void Barrell_Ending_SwapParts(Actor *self)
{
    switch (self->subPhase) {
        case 0:
            break;
        case 1:
            if (((self->spawn.settings.spawnSetting4 >> 2) & 1) != 0) {
                *(signed char *)&self->parts[1].display |= PART_HIDDEN;
                *(signed char *)&self->parts[10].display |= PART_HIDDEN;
                self->parts[11].display &= ~PART_HIDDEN;
            } else {
                self->parts[1].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[10].display |= PART_HIDDEN;
                *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            }
            self->spawn.settings.spawnSetting4++;
            break;
        case 2:
            self->parts[1].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[10].display |= PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            self->subPhase = 0;
            self->spawn.settings.spawnSetting4 = 0;
            break;
    }
}

/* 0x800E8C10 */
void Barrell_ApplySecondSceneCues(Actor *self, BarrellOpeningWork *motion, EventScene *scene)
{
    motion->animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 2:
            if (scene->actorTimeData.actor.actorTime == 0) {
                self->animation = 10;
            }
            motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
        case 3:
            switch (scene->actorTimeData.actor.actorTime) {
                case 5:
                    self->animation = 10;
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 60:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 215:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 255:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 280:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 330:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
            }
            if ((uint32_t)scene->actorTimeData.actor.actorTime < 5) {
                motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            }
            break;
        case 4:
            switch (scene->actorTimeData.actor.actorTime) {
                case 30:
                    self->animation = 11;
                    break;
                case 44:
                    self->velocity.x = -27;
                    self->velocity.z = 16;
                    break;
                case 96:
                    self->velocity.x = 0;
                    self->velocity.z = 0;
                    break;
            }
            break;
        case 12:
            if (scene->actorTimeData.actor.actorTime == 0) {
                self->animation = 12;
            }
            break;
        default:
            motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
    if (self->velocity.x != 0 || self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, -self->velocity.x, 0, -self->velocity.z);
    }
}

/* 0x800F53A4 */
CollisionShape g_barrellSulphurBottomSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F5848 */
CollisionShape g_barrellOpeningPart2CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F380C */
FaceCue g_barrellSceneAnimation0To2EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3814 */
FaceCue g_barrellSceneAnimation0To2MouthCues[6] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 200, 1, 0 },
    /* 2 */ { 259, 0, 0 },
    /* 3 */ { 354, 1, 0 },
    /* 4 */ { 458, 0, 0 },
    /* 5 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F382C */
FaceCue g_barrellSceneAnimation3To5EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3834 */
FaceCue g_barrellSceneAnimation3To5MouthCues[6] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 15, 1, 0 },
    /* 2 */ { 90, 0, 0 },
    /* 3 */ { 295, 1, 0 },
    /* 4 */ { 335, 0, 0 },
    /* 5 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F37D4 */
FaceCue g_barrellSceneAnimation7To8EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F37DC */
FaceCue g_barrellSceneAnimation7To8MouthCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F5854 */
ActorSceneFunc g_barrellOpeningPart2Variants[3] = {
    Barrell_OpeningPart2_MoveAndTalkOnCues,
    Barrell_OpeningPart2_TurnOnCue8,
    Barrell_OpeningPart2_TalkOnCue16,
};

/* 0x800E87F8 */
void Barrell_ApplySceneCues(Actor *self, BarrellOpeningWork *motion, EventScene *scene)
{
    motion->animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 0:
        case 1:
            break;
        case 2:
            switch (scene->actorTimeData.actor.actorTime) {
                case 148:
                    break;
                case 165:
                    self->animation = 1;
                    break;
            }
            break;
        case 5:
            switch (scene->actorTimeData.actor.actorTime) {
                case 15:
                    self->animation = 2;
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 38:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 52:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 72:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 102:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 148:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 160:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 197:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
            }
            break;
        case 7:
            switch (scene->actorTimeData.actor.actorTime) {
                case 15:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 29:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 59:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 96:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 119:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 168:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 485:
                    self->animation = 3;
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 488:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 506:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 520:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
            }
            break;
        case 8:
            switch (scene->actorTimeData.actor.actorTime) {
                case 41:
                    self->animation = 4;
                    break;
                case 337:
                    self->animation = 5;
                    break;
                case 377:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 388:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 430:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 455:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 460:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 505:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 515:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 548:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 600:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 626:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
                case 640:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    break;
                case 696:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    break;
            }
            break;
        case 10:
            if (scene->actorTimeData.actor.actorTime == 5) {
                self->animation = 6;
            }
            break;
        case 11:
            if (scene->actorTimeData.actor.actorTime == 5) {
                self->animation = 7;
            }
            break;
        case 12:
            switch (scene->actorTimeData.actor.actorTime) {
                case 5:
                    self->animation = 8;
                    break;
                case 20:
                    self->velocity.z = -21;
                    break;
                case 53:
                    self->velocity.z = -36;
                    break;
                case 60:
                    self->animation = 9;
                    self->velocity.z = 36;
                    self->rotation.heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
                    break;
            }
            break;
        default:
            motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, 0, 0, -self->velocity.z);
    }
}

/* 0x800E7F00 */
void Barrell_InitSceneActor(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_barrellAfterGeetzBattleCollisionShape;
        ZeroWordRange(data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        data->motionCueIndicesData.animation.animationFrame = 0;
    }
    switch (scene->cueTime) {
        case 1:
            return;
        case 111:
            self->animation = 1;
            data->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 1051:
            self->animation = 2;
            data->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 1061:
            self->phase = 1;
            break;
        case 1089:
            self->phase = 2;
            break;
        case 1119:
            self->phase = 1;
            break;
        case 1181:
            self->phase = 2;
            break;
        case 1201:
            self->phase = 1;
            break;
        case 1301:
            self->phase = 2;
            break;
        case 1331:
            self->phase = 1;
            break;
        case 1403:
            self->phase = 2;
            break;
        case 1431:
            self->phase = 1;
            break;
        case 1471:
            self->phase = 2;
            break;
        case 1491:
            self->phase = 1;
            break;
        case 1531:
            self->phase = 2;
            break;
        case 1551:
            self->phase = 1;
            break;
        case 1641:
            self->phase = 2;
            break;
        case 1861:
            self->animation = 3;
            data->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 1881:
            self->phase = 1;
            break;
        case 2031:
            self->phase = 2;
            break;
        case 2061:
            self->phase = 1;
            break;
        case 2071:
            self->phase = 2;
            break;
        case 2091:
            self->phase = 1;
            break;
        case 2131:
            self->phase = 2;
            break;
        case 2151:
            self->phase = 1;
            break;
        case 2211:
            self->phase = 2;
            break;
        case 2231:
            self->phase = 1;
            break;
        case 2251:
            self->phase = 2;
            break;
    }
}

/* 0x800E8D30 */
void UpdateBarrell_SulphurBottom(Actor *self)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_barrellSulphurBottomStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->faceData.swaps.cueReacted != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    Barrell_SwapPartVisibility(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E8C1C */
void UpdateBarrell_Ending(Actor *self)
{
    Unit *sparkle;
    struct {
        SVECTOR localPoint;
        SVECTOR worldPoint;
    } points;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_barrellEndingStates[self->state](self, &g_eventScene);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
    if ((g_frameCounter & 7) == 0) {
        sparkle = CreateCommonUnit();
        if (sparkle != 0) {
            sparkle->flags = 1;
            sparkle->type = 3;
            sparkle->subtype = 0;
            sparkle->variant = 0x20;
            sparkle->statsRow = 0;
            points.localPoint.x = -16;
            points.localPoint.y = 52;
            points.localPoint.z = -20;
            TransformPointByModelPart(self, 5, &points.localPoint, &points.worldPoint);
            sparkle->position.x = points.worldPoint.x;
            sparkle->position.y = points.worldPoint.y;
            sparkle->position.z = points.worldPoint.z;
            sparkle->spawn.values.spawnValue = 0;
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E8168 */
void Barrell_SulphurBottomScene_TalkOnCue2(Actor *self, EventScene *scene)
{
    SceneActorData *motion = (SceneActorData *)&self->data;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_barrellSulphurBottomSceneCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 1:
            if (scene->cue != 1) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 2) {
                switch (scene->cueTime) {
                    case 11:
                        self->animation = 1;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 21:
                        self->phase = 1;
                        break;
                    case 45:
                        self->phase = 2;
                        break;
                    case 61:
                        self->phase = 1;
                        break;
                    case 76:
                        self->phase = 2;
                        break;
                    case 241:
                        self->animation = 2;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        self->phase = 1;
                        break;
                    case 251:
                        self->phase = 2;
                        break;
                    case 261:
                        self->animation = 2;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        self->phase = 1;
                        break;
                    case 281:
                        self->phase = 2;
                        break;
                    case 311:
                        self->phase = 1;
                        break;
                    case 371:
                        self->phase = 2;
                        break;
                }
            }
            break;
    }
}

/* 0x800E8108 */
void Barrell_AfterForbiddenIsland_StepPartSwap(Actor *self)
{
    FaceStep *swapStep;
    signed char command;
    if ((g_barrellMotion->face.mouth.held == 0) && (g_barrellMotion->face.mouth.motions != 0)) {
        swapStep =
            g_barrellMotion->face.mouth.motions[g_barrellMotion->face.mouth.motion] + g_barrellMotion->face.mouth.step;
        if (swapStep->frame != 0) {
            self->parts[1].display |= PART_HIDDEN;
            self->parts[11].display &= ~PART_HIDDEN;
        } else {
            self->parts[11].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
        }
        g_barrellMotion->face.mouth.timer++;
        if (g_barrellMotion->face.mouth.timer >= swapStep->frames) {
            command = swapStep->command;
            switch (command) {
                case 1:
                    g_barrellMotion->face.mouth.held = 1;
                    break;
                case 2:
                    g_barrellMotion->face.mouth.step = 0;
                    break;
                case 4:
                    g_barrellMotion->face.mouth.step += swapStep->argument;
                    break;
                default:
                    g_barrellMotion->face.mouth.step++;
            }
            g_barrellMotion->face.mouth.timer = 0;
            return;
        }
    }
}

/* 0x800E7D24 */
void Barrell_SceneAnimation12To14(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_barrellMotion->cues.pair = 0;
            self->animation = 12;
            break;
        case 470:
            self->animation = 13;
            break;
        case 700:
            self->animation = 14;
            break;
    }
    Barrell_AdvanceMotionScript(g_barrellSceneAnimation12To14EyeCues, g_barrellSceneAnimation12To14MouthCues);
}

/* 0x800F3770 */
FaceCue g_barrellSceneAnimation12To14EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3778 */
FaceCue g_barrellSceneAnimation12To14MouthCues[19] = {
    /* 0 */ { 32, 2, 0 },
    /* 1 */ { 68, 1, 0 },
    /* 2 */ { 106, 0, 0 },
    /* 3 */ { 146, 3, 0 },
    /* 4 */ { 175, 1, 0 },
    /* 5 */ { 210, 0, 0 },
    /* 6 */ { 238, 1, 0 },
    /* 7 */ { 275, 0, 0 },
    /* 8 */ { 470, 4, 0 },
    /* 9 */ { 480, 0, 0 },
    /* 10 */ { 500, 1, 0 },
    /* 11 */ { 540, 0, 0 },
    /* 12 */ { 580, 1, 0 },
    /* 13 */ { 610, 0, 0 },
    /* 14 */ { 630, 1, 0 },
    /* 15 */ { 680, 0, 0 },
    /* 16 */ { 700, 1, 0 },
    /* 17 */ { 750, 0, 0 },
    /* 18 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800E8260 */
void Barrell_AdvanceMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *primaryCue;
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    primaryCue = primaryCues + g_barrellMotion->cues.indices[0];
    cues[0] = primaryCue;
    cues[1] = secondaryCues + g_barrellMotion->cues.indices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(&g_barrellMotion->face, cue->animation, cue->step);
            } else {
                SetEyeAnimation(&g_barrellMotion->face, cues[0]->animation, cues[0]->step);
            }
            g_barrellMotion->cues.indices[i]++;
        }
        i++;
    } while (i < 2);
}

/* 0x800E7DAC */
void Barrell_SceneAnimation6(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_barrellMotion->cues.pair = 0;
        self->animation = 6;
    }
    Barrell_AdvanceMotionScript(g_barrellSceneAnimation6EyeCues, g_barrellSceneAnimation6MouthCues);
}

/* 0x800E7F04 */
void Barrell_SceneAnimation11To16(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_barrellMotion->cues.pair = 0;
            self->velocity.z = -40;
            self->animation = 11;
            break;
        case 90:
            self->velocity.z = 0;
            self->animation = 15;
            break;
        case 226:
            self->animation = 16;
            break;
        case 243:
            self->rotation.heading += ANGLE_90;
            self->velocity.z = -40;
            self->animation = 11;
            MoveEntityLocal((EntityBody *)self, 0, 0, -183);
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
    Barrell_AdvanceMotionScript(g_barrellSceneAnimation11To16EyeCues, g_barrellSceneAnimation11To16MouthCues);
}

/* 0x800E8F34 */
void Barrell_RunVariant(Actor *self, EventScene *scene)
{
    g_barrellVariants[self->variant](self, &g_eventScene);
}

/* 0x800F37F4 */
FaceCue g_barrellSceneAnimation11To16EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F37FC */
FaceCue g_barrellSceneAnimation11To16MouthCues[4] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 150, 1, 0 },
    /* 2 */ { 233, 0, 0 },
    /* 3 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F37C4 */
FaceCue g_barrellSceneAnimation6EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F37CC */
FaceCue g_barrellSceneAnimation6MouthCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

extern ActorSceneFunc g_barrellEndingSteps[];

/* 0x800E8E50 */
void Barrell_Ending_RunStep(Actor *self)
{
    g_barrellEndingSteps[self->step](self, &g_eventScene);
}

/* 0x800E8E2C */
void SetSceneMotionTrackIndices(PartSwapSequence *trackData, unsigned firstIndex, unsigned secondIndex)
{
    /* The opening scene uses these bytes for its part-swap sequence. */
    *(uint32_t *)&trackData->set = 0;
    trackData->set = (uint8_t)firstIndex;
    trackData->step = (uint8_t)secondIndex;
}

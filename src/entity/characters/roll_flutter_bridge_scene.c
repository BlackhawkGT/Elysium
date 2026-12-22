#include "barrell_scene.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "roll_bridge_scenes.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "wrapped_weapon_updates.h"

/* 0x800E7B34 */
void Roll_FlutterBridgeScene_Variant0(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_rollFlutterBridgeSceneCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_rollFlutterQuestionsEyeAnimations,
                                      g_rollFlutterQuestionsMouthAnimations);
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            break;
        case 1:
            switch (scene->cueTime) {
                case 20:
                    SetEyeAnimation(motion, 0, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 58:
                    self->animation = 2;
                    motion->motionCueIndicesData.animation.animationFrame = 0;
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = -72;
                    self->position.components.y.parts.units = 0;
                    self->position.components.z.parts.units = -184;
                    MoveEntityLocal((EntityBody *)self, 0, 0, 5632);
                    self->velocity.z = -128;
                    motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_DRAW_SHADOW;
                    SetEyeAnimation(motion, 1, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 102:
                    self->animation = 3;
                    motion->motionCueIndicesData.animation.animationFrame = 0;
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = -72;
                    self->position.components.y.parts.units = 0;
                    self->position.components.z.parts.units = -184;
                    self->velocity.z = 0;
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 121:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 401:
                    self->animation = 4;
                    motion->motionCueIndicesData.animation.animationFrame = 0;
                    SetEyeAnimation(motion, 2, 0);
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 421:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 511:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 231:
                case 491:
                case 531:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 551:
                    self->animation = 5;
                    motion->motionCueIndicesData.animation.animationFrame = 0;
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = 0;
                    self->position.components.y.parts.units = 0;
                    self->position.components.z.parts.units = -184;
                    SetEyeAnimation(motion, 16, 0);
                    SetMouthAnimation(motion, 2, 0);
                    break;
            }
            break;
    }
    if (self->acceleration.x != 0) {
        self->velocity.x += self->acceleration.x;
    }
    if (self->acceleration.z != 0) {
        self->velocity.z += self->acceleration.z;
    }
    if (self->velocity.x != 0 || self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, self->velocity.x, 0, self->velocity.z);
    }
}

/* 0x800E897C */
void Roll_FlutterQuestions_PlayScriptedScene(Actor *self, EventScene *scene)
{
    SceneActorData *motion;
    motion = SCENE_ACTOR_DATA(self);
    switch (self->step) {
        case 0:
            if (scene->cueSubPhase == 1 && (motion->shadowXData.frameCount & 0x7f) == 0) {
                SetEyeAnimation(motion, 11, 0);
            }
            motion->shadowXData.frameCount++;
            if (scene->cueSubPhase == 5) {
                if (IsGameFlagSet(FLAG_STAGE39_ISLAND_QUESTION_CHOSEN)) {
                    motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 0;
                } else if (IsGameFlagSet(FLAG_STAGE39_MOTHER_QUESTION_CHOSEN)) {
                    motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 1;
                } else if (IsGameFlagSet(FLAG_STAGE39_WEAPONS_QUESTION_CHOSEN)) {
                    motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 2;
                } else if (IsGameFlagSet(FLAG_STAGE39_NO_QUESTION_CHOSEN)) {
                    motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 3;
                }
                self->step = motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep + 1;
                self->phase = 0;
                self->subPhase = 0;
                motion->shadowXData.frameCount = 0;
            }
            break;
        case 1:
            switch (motion->shadowXData.frameCount) {
                case 0:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 100:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 110:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 162:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 170:
                    SetEyeAnimation(motion, 11, 0);
                    break;
                case 190:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 250:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 260:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 312:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 330:
                    SetEyeAnimation(motion, 11, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 338:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 350:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 410:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 450:
                    ClearGameFlag(FLAG_STAGE39_ISLAND_QUESTION_CHOSEN);
                    self->step = 0;
                    motion->shadowXData.frameCount = 0;
                    return;
            }
            if (motion->shadowXData.frameCount < 0x7fffffff) {
                motion->shadowXData.frameCount++;
            }
            break;
        case 2:
            switch (motion->shadowXData.frameCount) {
                case 0:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 60:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 80:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 110:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 120:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 160:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 180:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 210:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 230:
                    SetEyeAnimation(motion, 11, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 270:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 310:
                    ClearGameFlag(FLAG_STAGE39_MOTHER_QUESTION_CHOSEN);
                    self->step = 0;
                    motion->shadowXData.frameCount = 0;
                    return;
            }
            if (motion->shadowXData.frameCount < 0x7fffffff) {
                motion->shadowXData.frameCount++;
            }
            break;
        case 3:
            switch (motion->shadowXData.frameCount) {
                case 0:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 55:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 70:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 110:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 140:
                    SetEyeAnimation(motion, 11, 0);
                    break;
                case 150:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 162:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 180:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 210:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 220:
                    SetEyeAnimation(motion, 11, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 240:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 270:
                    ClearGameFlag(FLAG_STAGE39_WEAPONS_QUESTION_CHOSEN);
                    self->step = 0;
                    motion->shadowXData.frameCount = 0;
                    return;
            }
            if (motion->shadowXData.frameCount < 0x7fffffff) {
                motion->shadowXData.frameCount++;
            }
            break;
        case 4:
            switch (motion->shadowXData.frameCount) {
                case 0:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 15:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 20:
                    SetEyeAnimation(motion, 11, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 90:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 120:
                    ClearGameFlag(FLAG_STAGE39_NO_QUESTION_CHOSEN);
                    self->step = 5;
                    return;
            }
            if (motion->shadowXData.frameCount < 0x7fffffff) {
                motion->shadowXData.frameCount++;
            }
            break;
        case 5:
            break;
    }
}

/* 0x800EA378 */
void UpdateRoll_SulphurBottomScene(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_rollSulphurBottomSceneVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
            return;
        }
        if ((motion->motionCueIndicesData.animation.animationFlags &
             (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_DRAW_SHADOW)) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800EA488 */
void Roll_SulphurBottomScene_Variant0(Actor *self, EventScene *scene)
{
    SceneActorData *motion;
    motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_rollSulphurBottomSceneCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_rollSulphurBottomSceneEyeAnimations,
                                      g_rollSulphurBottomSceneMouthAnimations);
            HoldEyes(self, motion, 0);
            HoldMouth(self, motion, 0);
            break;
        case 1:
            switch (scene->cueTime) {
                case 241:
                    SetMouthAnimation(motion, 0, 0);
                    return;
                case 251:
                    SetEyeAnimation(motion, 0, 0);
                    return;
                case 261:
                    HoldMouth(self, motion, 0);
                    return;
                case 321:
                    SetEyeAnimation(motion, 1, 0);
                    return;
                case 331:
                    self->animation = 1;
                    motion->motionCueIndicesData.animation.animationFrame = 0;
                    SetMouthAnimation(motion, 1, 0);
                    return;
                case 391:
                    SetEyeAnimation(motion, 2, 0);
                    return;
                case 401:
                    HoldMouth(self, motion, 3);
                    return;
                case 431:
                    self->animation = 2;
                    motion->motionCueIndicesData.animation.animationFrame = 0;
                    SetEyeAnimation(motion, 3, 0);
                    SetMouthAnimation(motion, 2, 0);
                    return;
                case 551:
                    HoldMouth(self, motion, 6);
                    return;
            }
            break;
    }
}

/* 0x800E79E0 */
void UpdateRoll_FlutterBridgeScene(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SceneActorData *motion;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    motion = SCENE_ACTOR_DATA(self);
    g_rollFlutterBridgeSceneVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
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
            AddShadow((EntityBody *)self, 48, 352, 0);
        }
    }
}

/* 0x800ED934 */
ActorSceneFunc g_rollFlutterBridgeSceneVariants[2] = {
    Roll_FlutterBridgeScene_Variant0,
    Roll_FlutterQuestions_RunSceneActor,
};

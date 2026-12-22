#include "callbacks_entity.h"
#include "collision_shape.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_shadows.h"
#include "event_scene.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "klaymoor_after_island_cues.h"
#include "klaymoor_after_island_variant_cues.h"
#include "klaymoor_opening_states.h"
#include "opening_character_calls.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera_scene.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F1330 */
CollisionShape g_klaymoorOpeningPart1CollisionShape = { -32, 32, -160, 0, -32, 32 };

FaceCue g_klaymoorAfterForbiddenIslandVariant1EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

FaceCue g_klaymoorAfterForbiddenIslandVariant1MouthCues[1] = {
    /* 0 */ { FACE_CUES_END, 0, 0 },
};

extern ActorFunc g_klaymoorAfterForbiddenIslandStates[];

extern FaceAnimation g_klaymoorAfterForbiddenIslandEyeAnimations[];
extern FaceAnimation g_klaymoorAfterForbiddenIslandMouthAnimations[];

extern ActorFunc *g_klaymoorAfterForbiddenIslandSceneSteps[];

FaceCue g_klaymoorAfterForbiddenIslandVariant1Cue4EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

FaceCue g_klaymoorAfterForbiddenIslandVariant1Cue4MouthCues[1] = {
    /* 0 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800EAD70 */
void Klaymoor_StepMotionScript(FaceCue *primaryKeys, FaceCue *secondaryKeys)
{
    FaceCue *key;
    int i;
    FaceCue *nextKeys[2];
    nextKeys[0] = primaryKeys + (uint32_t)g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndices[0];
    nextKeys[1] = secondaryKeys + (uint32_t)g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        key = nextKeys[i];
        if ((FACE_CUES_END != key->frame) && (key->frame == g_eventSceneFrame)) {
            if (i == 0) {
                SetEyeAnimation(g_klaymoorMotionTrack, (uint32_t)nextKeys[0]->animation, (uint32_t)nextKeys[0]->step);
            }
            g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

/* 0x800EAB20 */
void Klaymoor_OpeningPart1_HoldPoseExceptOnCue9(Actor *self, SceneActorData *motion, EventScene *scene)
{
    char step;
    motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    step = scene->actorTimeData.actor.actorCue;
    if (step == 9) {
        if (scene->actorTimeData.actor.actorTime == 240) {
            SetEyeAnimation(motion, 1, 0);
        }
    } else {
        motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
    }
}

/* 0x800EA934 */
void UpdateKlaymoor_OpeningPart1(Actor *self)
{
    SceneActorData *motion;
    int entityFloorHeight;
    int attached;
    motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    motion->motionCueIndicesData.animation.animationFrame = self->animationPose;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        ZeroWordRange(motion, &self->data.words[7]);
        self->collisionShape = &g_klaymoorOpeningPart1CollisionShape;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 0;
        motion->motionCueIndicesData.animation.animationFlags = 0;
        motion->motionCueIndicesData.animation.animationFrame = 0;
        motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 0;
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
        entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
        self->position.components.y.parts.units = entityFloorHeight;
        InitializeDualMotionTrack(motion, g_klaymoorOpeningEyeAnimations, 0);
        SetEyeAnimation(motion, 0, 0);
        ENTITY_START_STATE(self, 1);
    }
    g_klaymoorOpeningPart1Scenes[(signed char)self->spawn.settings.spawnSetting](self, motion, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(
                self, (uint32_t)self->animation,
                (uint32_t)motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                SetPrimaryAnimationFrameAndUpdate(
                    self, (uint32_t)self->animation,
                    (int)(signed char)motion->motionCueIndicesData.animation.animationFrame);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800EC774 */
void UpdateKlaymoor_OpeningPart2(Actor *self)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_klaymoorOpeningPart2Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              (uint32_t)data->motionCueIndicesData.animation.animationFrame);
            return;
        }
        if ((data->motionCueIndicesData.animation.animationFlags &
             (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_DRAW_SHADOW)) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800EC878 */
void Klaymoor_OpeningPart2_InitThenAnimate(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_klaymoorOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = 0;
            self->velocity.x = 0;
            break;
        case 1:
            /* Dead code - this has no effect. */
            motion = 0;
            return;
    }
}

/* 0x800EAC20 */
void Klaymoor_AfterForbiddenIsland_Variant1_TalkThenHideOnCue0(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 0;
            break;
        case 158:
            self->animation = 1;
            break;
        case 172:
            self->flags &= ~ENTITY_VISIBLE;
            break;
    }
    Klaymoor_StepMotionScript(g_klaymoorAfterForbiddenIslandVariant1EyeCues,
                              g_klaymoorAfterForbiddenIslandVariant1MouthCues);
}

/* 0x800EA99C */
void UpdateKlaymoor_AfterForbiddenIsland(Actor *self)
{
    g_klaymoorMotionTrack = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_klaymoorAfterForbiddenIslandStates[self->state](self);
}

/* 0x800EAA40 */
void Klaymoor_AfterForbiddenIsland_Init(Actor *self)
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
    ZeroWordRange(&self->data, &SCENE_ACTOR_DATA(self)->heldFrame);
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
    InitializeDualMotionTrack(g_klaymoorMotionTrack, g_klaymoorAfterForbiddenIslandEyeAnimations,
                              g_klaymoorAfterForbiddenIslandMouthAnimations);
    SetEyeAnimation(g_klaymoorMotionTrack, 0, 0);
    ENTITY_START_STATE(self, 1);
    Klaymoor_AfterForbiddenIsland_RunSceneStepAndAnimate(self);
}

/* 0x800EACB8 */
void Klaymoor_AfterForbiddenIsland_Variant1_TalkOnCue1(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 2;
    }
    Klaymoor_StepMotionScript(g_klaymoorAfterForbiddenIslandVariant1Cue1EyeCues,
                              g_klaymoorAfterForbiddenIslandVariant1Cue1MouthCues);
}

/* 0x800EAB18 */
void Klaymoor_AfterForbiddenIsland_RunSceneStepAndAnimate(Actor *self)
{
    g_klaymoorAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    AdvanceFaceAnimation(self, &g_klaymoorMotionTrack->faceData.face);
}

/* 0x800EABD0 */
void Klaymoor_AfterForbiddenIsland_Variant0_TalkOnCue0(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 2;
    }
    Klaymoor_StepMotionScript(g_klaymoorAfterForbiddenIslandVariant0EyeCues,
                              g_klaymoorAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EAD08 */
void Klaymoor_AfterForbiddenIsland_Variant1_WalkForwardOnCue4(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 3;
        self->velocity.z = -49;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
    Klaymoor_StepMotionScript(g_klaymoorAfterForbiddenIslandVariant1Cue4EyeCues,
                              g_klaymoorAfterForbiddenIslandVariant1Cue4MouthCues);
}

#include "barrell_scene.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "event_scene.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "tron_opening_scenes.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_shadows.h"


/* 0x800F3F50 */
FaceCue g_tronSceneAnimationFrom4EyeCues[3] = {
    { 0, 6, 0 },
    { 70, 7, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F11B0 */
CollisionShape g_tronOpeningPart1CollisionShape = { -32, 32, -160, 0, -32, 32 };

extern FaceAnimation g_tronAfterForbiddenIslandMouthAnimations[];
extern FaceAnimation g_tronAfterForbiddenIslandEyeAnimations[];

/* 0x800F3F68 */
FaceCue g_tronSceneAnimation5To7EyeCues[5] = {
    /* 0 */ { 0, 8, 0 },
    /* 1 */ { 110, 8, 0 },
    /* 2 */ { 214, 9, 0 },
    /* 3 */ { 390, 10, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3F7C */
FaceCue g_tronSceneAnimation5To7MouthCues[9] = {
    /* 0 */ { 0, 5, 0 },
    /* 1 */ { 110, 7, 0 },
    /* 2 */ { 120, 11, 0 },
    /* 3 */ { 130, 7, 0 },
    /* 4 */ { 180, 11, 0 },
    /* 5 */ { 214, 9, 0 },
    /* 6 */ { 280, 12, 0 },
    /* 7 */ { 390, 10, 0 },
    /* 8 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3FA0 */
FaceCue g_tronSceneAnimation9To10EyeCues[3] = {
    /* 0 */ { 0, 3, 0 },
    /* 1 */ { 110, 4, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3FAC */
FaceCue g_tronSceneAnimation9To10MouthCues[3] = {
    { 0, 5, 0 },
    { 110, 6, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F3F18 */
FaceCue g_tronSceneRandomIdleEyeCues[3] = {
    /* 0 */ { 0, 3, 0 },
    /* 1 */ { 536, 6, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3F24 */
FaceCue g_tronSceneRandomIdleMouthCues[11] = {
    /* 0 */ { 0, 5, 0 },
    /* 1 */ { 96, 7, 0 },
    /* 2 */ { 145, 5, 0 },
    /* 3 */ { 160, 7, 0 },
    /* 4 */ { 242, 5, 0 },
    /* 5 */ { 500, 4, 0 },
    /* 6 */ { 530, 7, 0 },
    /* 7 */ { 536, 5, 0 },
    /* 8 */ { 546, 7, 0 },
    /* 9 */ { 570, 5, 0 },
    /* 10 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800EAE64 */
void Tron_RunSceneFromAnimation1(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_tronSceneCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_tronRunSceneFromAnimation1EyeAnimations,
                                      g_tronRunSceneFromAnimation1MouthAnimations);
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            break;
        case 1:
            if (scene->cue == 11) {
                switch (scene->cueTime) {
                    case 16:
                        SetMouthAnimation(motion, 1, 0);
                        return;
                    case 81:
                        SetMouthAnimation(motion, 0, 0);
                        return;
                    case 86:
                        SetEyeAnimation(motion, 1, 0);
                        return;
                }
            }
            break;
    }
}

/* 0x800E9580 */
void Tron_RunTalkingSceneFromAnimation0(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_tronTalkingCollisionShape;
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
            InitializeDualMotionTrack(motion, g_tronRunTalkingSceneFromAnimation0EyeAnimations,
                                      g_tronRunTalkingSceneFromAnimation0MouthAnimations);
            HoldEyes(self, motion, 0);
            HoldMouth(self, motion, 0);
            break;
        case 1:
            if ((scene->cue == 1) && (scene->cueTime == 391)) {
                self->animation = 1;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                SetEyeAnimation(motion, 0, 0);
                return;
            }
            break;
    }
}

/* 0x800E9D04 */
void Tron_SceneAnimation12To13(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_tronMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->flags &= ~ENTITY_VISIBLE;
            break;
        case 18:
            self->flags |= ENTITY_VISIBLE;
            self->animation = 12;
            break;
        case 260:
            self->animation = 13;
            break;
    }
    Tron_AdvanceMotionScript(g_tronSceneAnimation12To13EyeCues, g_tronSceneAnimation12To13MouthCues);
}

/* 0x800E96A4 */
void Tron_RunTalkingSceneFromAnimation2(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_tronTalkingCollisionShape;
            ZeroWordRange(track, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 2;
            self->previousAnimation = ANIMATION_NONE;
            track->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            InitializeDualMotionTrack(track, g_tronRunTalkingSceneFromAnimation0EyeAnimations,
                                      g_tronRunTalkingSceneFromAnimation0MouthAnimations);
            HoldEyes(self, track, 0);
            HoldMouth(self, track, 0);
        case 1:
            if (scene->cue == 9) {
                switch (scene->cueTime) {
                    case 29:
                    case 191:
                        SetMouthAnimation(track, 0, 0);
                        return;
                    case 106:
                        SetEyeAnimation(track, 1, 0);
                        SetMouthAnimation(track, 0, 0);
                        return;
                    case 83:
                    case 169:
                        HoldMouth(self, track, 0);
                        return;
                    case 211:
                        SetEyeAnimation(track, 1, 0);
                        HoldMouth(self, track, 0);
                        return;
                    case 241:
                        self->animation = 3;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(track, 2, 0);
                        HoldMouth(self, track, 3);
                        return;
                }
            } else if (scene->cue == 10) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            if (scene->cue == 10) {
                switch (scene->cueTime) {
                    case 1:
                        HoldEyes(self, track, 0);
                        HoldMouth(self, track, 4);
                        return;
                }
            } else if (scene->cue == 11) {
                ENTITY_START_STATE(self, 4);
                return;
            }
            break;
        case 4:
            if (scene->cue == 11) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 4;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 61:
                        SetEyeAnimation(track, 1, 0);
                        return;
                    case 111:
                        self->animation = 5;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(track, 3, 0);
                        return;
                }
            }
    }
}

/* 0x800E9F7C */
void Tron_SceneAnimationFrom4(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_tronMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 4;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[12].display |= PART_HIDDEN;
            *(signed char *)&self->parts[13].display |= PART_HIDDEN;
            self->parts[11].display &= ~PART_HIDDEN;
            g_tronMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.holdCurrentFrame = 1;
            break;
        case 70:
            g_tronMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.holdCurrentFrame = 0;
            break;
    }
    Tron_AdvanceMotionScript(g_tronSceneAnimationFrom4EyeCues, g_tronSceneAnimationFrom4MouthCues);
}

/* 0x800EA70C */
void Tron_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene)
{
    motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 7:
            if (scene->actorTimeData.actor.actorTime == 8) {
                self->animation = 1;
            }
            break;
        case 8:
            if (scene->actorTimeData.actor.actorTime == 0) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.z.parts.units = -120;
            }
            break;
        case 9:
            switch (scene->actorTimeData.actor.actorTime) {
                case 0:
                    self->position.components.x.parts.units = 62;
                    self->position.components.z.parts.units = -120;
                    self->rotation.heading = 1900;
                    SetEyeAnimation(motion, 1, 0);
                    break;
                case 10:
                    self->animation = 2;
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 30:
                    SetEyeAnimation(motion, 2, 0);
                    break;
                case 90:
                    SetEyeAnimation(motion, 2, 0);
                    break;
                case 122:
                    SetEyeAnimation(motion, 1, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        case 10:
            switch (scene->actorTimeData.actor.actorTime) {
                case 0:
                    self->position.components.x.parts.units = 57;
                    self->position.components.z.parts.units = -100;
                    break;
                case 8:
                    self->animation = 3;
                    SetEyeAnimation(motion, 3, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 225:
                    self->animation = 4;
                    SetEyeAnimation(motion, 3, 0);
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 234:
                    SetEyeAnimation(motion, 5, 0);
                    break;
                case 242:
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        default:
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
    }
}

/* 0x800EA034 */
void Tron_SceneAnimation5To7(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_tronMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 5;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            *(signed char *)&self->parts[13].display |= PART_HIDDEN;
            self->parts[12].display &= ~PART_HIDDEN;
            break;
        case 110:
            self->animation = 6;
            break;
        case 295:
            self->animation = 7;
            break;
        case 374:
            self->animation = 8;
            break;
    }
    Tron_AdvanceMotionScript(g_tronSceneAnimation5To7EyeCues, g_tronSceneAnimation5To7MouthCues);
}

/* 0x800EA10C */
void Tron_SceneAnimation9To10(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_tronMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 9;
            *(signed char *)&self->parts[12].display |= PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            *(signed char *)&self->parts[13].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            break;
        case 180:
            self->animation = 10;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            *(signed char *)&self->parts[13].display |= PART_HIDDEN;
            self->parts[12].display &= ~PART_HIDDEN;
            break;
    }
    Tron_AdvanceMotionScript(g_tronSceneAnimation9To10EyeCues, g_tronSceneAnimation9To10MouthCues);
}

/* 0x800EA1E4 */
void Tron_AdvanceMotionScript(FaceCue *eyeCues, FaceCue *mouthCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = eyeCues + g_tronMotionTrack->motionCueIndicesData.motionCueIndices[0];
    cues[1] = mouthCues + g_tronMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_tronMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_tronMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_tronMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

/* 0x800E9DA8 */
void Tron_SceneRandomIdle(Actor *self)
{
    int randomValue;
    switch (g_eventSceneFrame) {
        case 0:
            g_tronMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->phase = 0;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[12].display |= PART_HIDDEN;
            *(signed char *)&self->parts[13].display |= PART_HIDDEN;
            self->parts[11].display &= ~PART_HIDDEN;
            randomValue = NEXT_RANDOM2();
            self->subPhase = ((randomValue & 3) + 1) * 5;
            self->animation = 1;
            break;
        case 492:
            self->phase = 2;
            self->animation = 2;
            break;
    }
    switch (self->phase) {
        case 0:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0 && --self->subPhase == 0) {
                self->animation = 0;
                randomValue = NEXT_RANDOM2();
                self->subPhase = (randomValue & 0x1f) + 30;
                self->phase = 1;
            }
            break;
        case 1:
            if (--self->subPhase == 0) {
                self->animation = 1;
                randomValue = NEXT_RANDOM2();
                self->subPhase = ((randomValue & 3) + 1) * 5;
                self->phase = 0;
            }
            break;
    }
    Tron_AdvanceMotionScript(g_tronSceneRandomIdleEyeCues, g_tronSceneRandomIdleMouthCues);
}

/* 0x800E9C78 */
void Tron_SceneAnimation11(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_tronMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 11;
        self->rotation.pitch = 69;
        *(signed char *)&self->parts[12].display |= PART_HIDDEN;
        *(signed char *)&self->parts[13].display |= PART_HIDDEN;
        *(signed char *)&self->parts[11].display |= PART_HIDDEN;
        self->parts[7].display &= ~PART_HIDDEN;
    }
    Tron_AdvanceMotionScript(g_tronSceneAnimation11EyeCues, g_tronSceneAnimation11MouthCues);
}

/* 0x800EA508 */
void UpdateTron_OpeningPart1(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int entityFloorHeight;
    int attached;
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
        self->collisionShape = &g_tronOpeningPart1CollisionShape;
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
        InitializeDualMotionTrack(motion, g_tronOpeningPart1EyeAnimations, g_tronOpeningPart1MouthAnimations);
        SetEyeAnimation(motion, 0, 0);
        SetMouthAnimation(motion, 0, 0);
        ENTITY_START_STATE(self, 1);
    }
    g_tronOpeningPart1Scenes[(signed char)self->spawn.settings.spawnSetting](self, motion, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        entityFloorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = entityFloorHeight;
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
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800EAD54 */
void UpdateTron_OpeningPart2_Stage03(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_tronOpeningPart2Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)motion->motionCueIndicesData.animation.animationFrame);
            return;
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & 3) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800E93DC */
void UpdateTron_SulphurBottomScene(Actor *self)
{
    uint16_t entityFloorHeight;
    ShortVector shadowCenter;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_tronSulphurBottomSceneVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & 4) != 0) {
            entityFloorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = entityFloorHeight;
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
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
            shadowCenter.x = self->position.components.x.parts.units + motion->shadowXData.shadow.shadowX;
            shadowCenter.y = self->position.components.y.parts.units + motion->shadowXData.shadow.shadowY;
            shadowCenter.z = self->position.components.z.parts.units + motion->shadowXData.shadow.shadowZ;
            AddShadowAt((EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        motion->shadowXData.shadow.shadowSize);
        }
    }
}

/* 0x800E99E4 */
void UpdateTron_AfterForbiddenIsland(Actor *self)
{
    g_tronMotionTrack = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_tronAfterForbiddenIslandStates[self->state](self);
}

/* 0x800E9A88 */
void Tron_AfterForbiddenIsland_Init(Actor *self)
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
    InitializeDualMotionTrack(g_tronMotionTrack, g_tronAfterForbiddenIslandEyeAnimations,
                              g_tronAfterForbiddenIslandMouthAnimations);
    SetEyeAnimation(g_tronMotionTrack, 0, 0);
    SetMouthAnimation(g_tronMotionTrack, 0, 0);
    ENTITY_START_STATE(self, 1);
    Tron_AfterForbiddenIsland_RunVariantSceneStep(self);
}

/* 0x800E9B70 */
void Tron_AfterForbiddenIsland_RunVariantSceneStep(Actor *self)
{
    g_tronAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        if (g_tronMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.holdCurrentFrame != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
        } else {
            StepPrimaryAnimation(self);
        }
    } else {
        SetPrimaryAnimationFrameAndUpdate(
            self, (uint32_t)self->animation,
            (uint32_t)g_tronMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep);
        g_tronMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 0;
    }
    AdvanceFaceAnimation(self, &g_tronMotionTrack->faceData.face);
}

/* 0x800F3EDC */
FaceCue g_tronSceneAnimation11EyeCues[2] = {
    /* 0 */ { 0, 2, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3EE4 */
FaceCue g_tronSceneAnimation11MouthCues[2] = {
    /* 0 */ { 0, 2, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

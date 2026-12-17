#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "entity.h"
#include "face_animation.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "object_functions.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "teisel_opening_scenes.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_views.h"
#include "stage_spawn_record_views.h"
#include "tanks.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "wrapped_weapon_updates.h"
#include "entity_shadows.h"
#include "effects_small.h"
#include "player.h"
#include "scene_entity_functions.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "opening_character_calls.h"
#include "tron_opening_scenes.h"
#include "entity_animation_functions.h"

/* 0x800EA6C0 */
void Teisel_OpeningPart2_TalkOnCue11(Actor *self, EventScene *scene)
{
    void *motion;
    int value;
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    motion = &self->data;
    switch (self->state) {
        case 0:
            value = AttachEntityModelDefault(self);
            if (value == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_teiselOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            data->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_teiselOpeningPart2EyeAnimations, g_teiselOpeningPart2MouthAnimations);
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            self->velocity.z = 0;
            self->velocity.x = 0;
            break;
        case 1:
            if (scene->cue == 11) {
                value = scene->cueTime;
                switch (value) {
                    case 91:
                        SetMouthAnimation(motion, 1, 0);
                        return;
                    case 181:
                        SetMouthAnimation(motion, 0, 0);
                        return;
                    case 189:
                        self->animation = 2;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 1, 0);
                        SetMouthAnimation(motion, 3, 0);
                        return;
                }
            }
            break;
    }
}

/* 0x800E9138 */
void Teisel_SceneAnimation13To14(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_teiselMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 13;
            break;
        case 350:
            self->animation = 14;
            break;
    }
    Teisel_AdvanceMotionScript(g_teiselSceneAnimation13To14EyeCues, g_teiselSceneAnimation13To14MouthCues);
}

/* 0x800E90A0 */
void Teisel_SceneAnimation9To11(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_teiselMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 9;
            break;
        case 150:
            self->animation = 10;
            break;
        case 295:
            self->animation = 11;
            break;
        case 374:
            self->animation = 12;
            break;
    }
    Teisel_AdvanceMotionScript(g_teiselSceneAnimation9To11EyeCues, g_teiselSceneAnimation9To11MouthCues);
}

/* 0x800E9938 */
void Teisel_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene)
{
    motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 7:
            if (scene->actorTimeData.actor.actorTime == 11) {
                self->animation = 1;
            }
            break;
        case 8:
            switch (scene->actorTimeData.actor.actorTime) {
                case 30:
                    self->animation = 8;
                    break;
                case 205:
                    self->animation = 2;
                    SetEyeAnimation(motion, 1, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 221:
                    SetMouthAnimation(motion, 5, 0);
                    break;
                case 239:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 316:
                    SetMouthAnimation(motion, 5, 0);
                    break;
                case 420:
                    self->animation = 3;
                    break;
                case 461:
                    self->animation = 9;
                    break;
            }
            break;
        case 9:
            if (scene->actorTimeData.actor.actorTime == 122) {
                self->animation = 4;
            }
            break;
        case 10:
            switch (scene->actorTimeData.actor.actorTime) {
                case 5:
                    self->animation = 5;
                    SetEyeAnimation(motion, 2, 0);
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 13:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 19:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 40:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 58:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 105:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 130:
                    self->animation = 6;
                    SetEyeAnimation(motion, 4, 0);
                    SetMouthAnimation(motion, 4, 0);
                    break;
                case 255:
                    self->animation = 7;
                    SetEyeAnimation(motion, 3, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        default:
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
}

/* 0x800E8948 */
void Teisel_RunTalkingSceneFromAnimation0(Actor *self, EventScene *scene)
{
    void *motion;
    int attached;
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    motion = &self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_teiselTalkingCollisionShape;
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
            data->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_teiselRunTalkingSceneFromAnimation0EyeAnimations,
                                      g_teiselRunTalkingSceneFromAnimation0MouthAnimations);
            HoldEyes(self, motion, 0);
            HoldMouth(self, motion, 0);
            break;
        case 1:
            if (scene->cue == 1) {
                switch (scene->cueTime) {
                    case 321:
                    case 391:
                        SetMouthAnimation(motion, 0, 0);
                        return;
                    case 373:
                    case 461:
                        HoldMouth(self, motion, 0);
                        return;
                }
            }
            break;
    }
}

/* 0x800E903C */
void Teisel_SceneAnimation7To8(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_teiselMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 7;
            break;
        case 250:
            self->animation = 8;
            break;
    }
    Teisel_AdvanceMotionScript(g_teiselSceneAnimation7To8EyeCues, g_teiselSceneAnimation7To8MouthCues);
}

/* 0x800E919C */
void Teisel_SceneAnimation15To16(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_teiselMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 15;
            break;
        case 180:
            self->animation = 16;
            break;
    }
    Teisel_AdvanceMotionScript(g_teiselSceneAnimation15To16EyeCues, g_teiselSceneAnimation15To16MouthCues);
}

/* 0x800F3D24 */
FaceCue g_teiselSceneAnimation15To16EyeCues[3] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 180, 6, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3D30 */
FaceCue g_teiselSceneAnimation15To16MouthCues[3] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 180, 12, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3C88 */
FaceCue g_teiselSceneAnimation7To8EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3C90 */
FaceCue g_teiselSceneAnimation7To8MouthCues[4] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 250, 1, 0 },
    /* 2 */ { 372, 0, 0 },
    /* 3 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3CA0 */
FaceCue g_teiselSceneAnimation9To11EyeCues[5] = {
    /* 0 */ { 0, 1, 0 },
    /* 1 */ { 110, 7, 0 },
    /* 2 */ { 295, 4, 0 },
    /* 3 */ { 374, 5, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3CB4 */
FaceCue g_teiselSceneAnimation9To11MouthCues[8] = {
    /* 0 */ { 0, 15, 0 },
    /* 1 */ { 40, 0, 0 },
    /* 2 */ { 50, 14, 0 },
    /* 3 */ { 67, 0, 0 },
    /* 4 */ { 110, 16, 0 },
    /* 5 */ { 321, 9, 0 },
    /* 6 */ { 374, 10, 0 },
    /* 7 */ { FACE_CUES_END, 0, 0 },
};

extern ActorFunc g_teiselAfterForbiddenIslandStates[];

/* 0x800E8BCC */
void UpdateTeisel_AfterForbiddenIsland(Actor *self)
{
    g_teiselMotionTrack = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_teiselAfterForbiddenIslandStates[self->state](self);
}

extern ActorSceneFunc g_teiselGrampsShipSceneVariants[];

/* 0x800E87A4 */
void UpdateTeisel_GrampsShipScene(Actor *self)
{
    uint16_t entityFloorHeight;
    ShortVector shadowCenter;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_teiselGrampsShipSceneVariants[(uint32_t)self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & 4) != 0) {
            entityFloorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = entityFloorHeight;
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
            shadowCenter.x =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowX;
            shadowCenter.y =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowY;
            shadowCenter.z =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowZ;
            AddShadowAt((struct EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        (short)(signed char)motion->shadowXData.shadow.shadowSize);
        }
    }
}

extern FaceAnimation g_teiselOpeningPart1EyeAnimations[];
extern FaceAnimation g_teiselOpeningPart1MouthAnimations[];
extern CollisionShape g_teiselOpeningPart1CollisionShape;

/* 0x800E9734 */
void UpdateTeisel_OpeningPart1(Actor *self)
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
        self->collisionShape = &g_teiselOpeningPart1CollisionShape;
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
        InitializeDualMotionTrack(motion, g_teiselOpeningPart1EyeAnimations, g_teiselOpeningPart1MouthAnimations);
        SetEyeAnimation(motion, 0, 0);
        SetMouthAnimation(motion, 0, 0);
        ENTITY_START_STATE(self, 1);
    }
    g_teiselOpeningPart1Scenes[(signed char)self->spawn.settings.spawnSetting](self, motion, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        entityFloorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = entityFloorHeight;
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                                  (signed char)motion->motionCueIndicesData.animation.animationFrame);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

extern ActorSceneFunc g_teiselOpeningPart2Variants[];

/* 0x800EA5B0 */
void UpdateTeisel_OpeningPart2(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_teiselOpeningPart2Variants[(uint32_t)self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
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

extern FaceAnimation g_teiselAfterForbiddenIslandEyeAnimations[];
extern FaceAnimation g_teiselAfterForbiddenIslandMouthAnimations[];

/* 0x800E8C70 */
void Teisel_AfterForbiddenIsland_Init(Actor *self)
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
    InitializeDualMotionTrack(g_teiselMotionTrack, g_teiselAfterForbiddenIslandEyeAnimations,
                              g_teiselAfterForbiddenIslandMouthAnimations);
    SetEyeAnimation(g_teiselMotionTrack, 0, 0);
    SetMouthAnimation(g_teiselMotionTrack, 0, 0);
    Teisel_AfterForbiddenIsland_RunVariantSceneStep(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E9200 */
void Teisel_AdvanceMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = primaryCues + g_teiselMotionTrack->motionCueIndicesData.motionCueIndices[0];
    cues[1] = secondaryCues + g_teiselMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_teiselMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_teiselMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_teiselMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

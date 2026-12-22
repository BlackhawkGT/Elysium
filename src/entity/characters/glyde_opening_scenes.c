#include "barrell_scene.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_shadows.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_opening_scenes.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "opening_character_calls.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "scene_event_helpers.h"
#include "sera.h"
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

/* 0x800F39F8 */
FaceCue g_glydeSceneAnimation2To3EyeCues[4] = {
    { 0, 2, 0 },
    { 40, 1, 0 },
    { 480, 3, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F3A08 */
FaceCue g_glydeSceneAnimation2To3MouthCues[8] = {
    { 0, 2, 0 },   { 40, 1, 0 },  { 93, 2, 0 },  { 392, 3, 0 },
    { 460, 2, 0 }, { 476, 3, 0 }, { 577, 2, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800F1100 */
CollisionShape g_glydeOpeningPart1CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F5ADC */
CollisionShape g_glydeOpeningPart2CollisionShape = { -32, 32, -160, 0, -32, 32 };

extern ActorFunc g_glydeAfterForbiddenIslandStates[];

/* 0x800F39E8 */
FaceCue g_glydeSceneAnimation0To1EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F39F0 */
FaceCue g_glydeSceneAnimation0To1MouthCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3A28 */
FaceCue g_glydeSceneWalkAnimation4EyeCues[2] = {
    /* 0 */ { 0, 5, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3A30 */
FaceCue g_glydeSceneWalkAnimation4MouthCues[3] = {
    /* 0 */ { 0, 5, 0 },
    /* 1 */ { 35, 6, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800E94A0 */
void Glyde_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene)
{
    motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 7:
            if (scene->actorTimeData.actor.actorTime == 5) {
                self->animation = 1;
            }
            break;
        case 8:
            switch (scene->actorTimeData.actor.actorTime) {
                case 0:
                    self->position.components.z.parts.units = -102;
                    break;
                case 24:
                    self->animation = 6;
                    break;
                case 44:
                    self->animation = 2;
                    SetEyeAnimation(motion, 5, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 107:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 117:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 184:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 335:
                    self->animation = 3;
                    SetEyeAnimation(motion, 2, 0);
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 358:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 368:
                    self->animation = 4;
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 408:
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        case 10:
            switch (scene->actorTimeData.actor.actorTime) {
                case 0:
                    self->position.components.z.parts.units = -100;
                    break;
                case 10:
                    SetEyeAnimation(motion, 3, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 120:
                    self->animation = 5;
                    SetEyeAnimation(motion, 4, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 158:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 174:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 203:
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        case 9:
            if (scene->actorTimeData.actor.actorTime == 0) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.z.parts.units = -90;
            }
        default:
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
    }
}

/* 0x800E89E8 */
void Glyde_SceneAnimation2To3(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_glydeMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 2;
            break;
        case 392:
            self->animation = 3;
            break;
    }
    Glyde_StepMotionScript(g_glydeSceneAnimation2To3EyeCues, g_glydeSceneAnimation2To3MouthCues);
}

/* 0x800E8980 */
void Glyde_SceneAnimation0To1(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_glydeMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 0;
            break;
        case 170:
            self->animation = 1;
            break;
    }
    Glyde_StepMotionScript(g_glydeSceneAnimation0To1EyeCues, g_glydeSceneAnimation0To1MouthCues);
}

/* 0x800E8A4C */
void Glyde_SceneWalkAnimation4(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_glydeMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 4;
        self->velocity.z = -49;
        *(signed char *)&self->parts[4].display |= PART_HIDDEN;
        *(signed char *)&self->parts[11].display |= PART_HIDDEN;
        self->parts[10].display &= ~PART_HIDDEN;
    }
    MoveEntityLocal((EntityBody *)self, self->velocity.x, 0, self->velocity.z);
    Glyde_StepMotionScript(g_glydeSceneWalkAnimation4EyeCues, g_glydeSceneWalkAnimation4MouthCues);
}

/* 0x800E8AE0 */
void Glyde_StepMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = primaryCues + g_glydeMotionTrack->motionCueIndicesData.motionCueIndices[0];
    cues[1] = secondaryCues + g_glydeMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_glydeMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_glydeMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_glydeMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

/* 0x800E8908 */
void Glyde_SceneAnimation5(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_glydeMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 5;
        *(signed char *)&self->parts[4].display |= PART_HIDDEN;
        *(signed char *)&self->parts[10].display |= PART_HIDDEN;
        self->parts[11].display &= ~PART_HIDDEN;
    }
    Glyde_StepMotionScript(g_glydeSceneAnimation5EyeCues, g_glydeSceneAnimation5MouthCues);
}

/* 0x800E929C */
void UpdateGlyde_OpeningPart1(Actor *self)
{
    SceneActorData *motion;
    int floorHeight;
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
        self->collisionShape = &g_glydeOpeningPart1CollisionShape;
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
        InitializeDualMotionTrack(motion, g_glydeOpeningPart1EyeAnimations, g_glydeOpeningPart1MouthAnimations);
        SetEyeAnimation(motion, 0, 0);
        SetMouthAnimation(motion, 0, 0);
        ENTITY_START_STATE(self, 1);
    }
    g_glydeOpeningPart1Scenes[(signed char)self->spawn.settings.spawnSetting](self, motion, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        floorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = floorHeight;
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
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E9AE8 */
void UpdateGlyde_OpeningPart2(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_glydeOpeningPart2Variants[self->variant](self, &g_eventScene);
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

/* 0x800E9BF8 */
void Glyde_OpeningPart2_TalkOnCue11(Actor *self, EventScene *scene)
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
            self->collisionShape = &g_glydeOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_glydeOpeningPart2EyeAnimations, g_glydeOpeningPart2MouthAnimations);
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            break;
        case 1:
            if (scene->cue == 11) {
                switch (scene->cueTime) {
                    case 185:
                        SetMouthAnimation(motion, 1, 0);
                        return;
                    case 201:
                        SetEyeAnimation(motion, 1, 0);
                        return;
                    case 221:
                        SetMouthAnimation(motion, 0, 0);
                        return;
                }
            }
            break;
    }
}

/* 0x800E8768 */
void Glyde_AfterForbiddenIsland_Init(Actor *self)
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
    InitializeDualMotionTrack(g_glydeMotionTrack, g_glydeAfterForbiddenIslandEyeAnimations,
                              g_glydeAfterForbiddenIslandMouthAnimations);
    SetEyeAnimation(g_glydeMotionTrack, 0, 0);
    SetMouthAnimation(g_glydeMotionTrack, 0, 0);
    ENTITY_START_STATE(self, 1);
    Glyde_AfterForbiddenIsland_RunVariantSceneStep(self);
}

/* 0x800E86C4 */
void UpdateGlyde_AfterForbiddenIsland(Actor *self)
{
    g_glydeMotionTrack = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeAfterForbiddenIslandStates[self->state](self);
}

/* 0x800E8850 */
void Glyde_AfterForbiddenIsland_RunVariantSceneStep(Actor *self)
{
    g_glydeAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    AdvanceFaceAnimation(self, &g_glydeMotionTrack->faceData.face);
}

/* 0x800F39D8 */
FaceCue g_glydeSceneAnimation5EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F39E0 */
FaceCue g_glydeSceneAnimation5MouthCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

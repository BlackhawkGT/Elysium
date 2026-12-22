#include "audio_state.h"
#include "barrell_scene.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "drache_ships.h"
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
#include "geetz_scene.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "sera_scene.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F4518 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant0EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F4520 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant0MouthCues[8] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
    /* 2 */ { 0, 0, 0 },
    /* 3 */ { FACE_CUES_END, 0, 0 },
    /* 4 */ { 0, 0, 0 },
    /* 5 */ { 50, 1, 0 },
    /* 6 */ { 212, 0, 0 },
    /* 7 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F4540 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant1Cue1EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F4548 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant1Cue1MouthCues[6] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 50, 1, 0 },
    /* 2 */ { 136, 0, 0 },
    /* 3 */ { 614, 1, 0 },
    /* 4 */ { 640, 0, 0 },
    /* 5 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F4570 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue3EyeCues[5] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 20, 1, 0 },
    /* 2 */ { 190, 4, 0 },
    /* 3 */ { 204, 5, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F4584 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue3MouthCues[13] = {
    /* 0 */ { 0, 2, 0 },
    /* 1 */ { 8, 3, 0 },
    /* 2 */ { 37, 2, 0 },
    /* 3 */ { 85, 3, 0 },
    /* 4 */ { 111, 2, 0 },
    /* 5 */ { 160, 3, 0 },
    /* 6 */ { 190, 2, 0 },
    /* 7 */ { 200, 3, 0 },
    /* 8 */ { 210, 2, 0 },
    /* 9 */ { 280, 3, 0 },
    /* 10 */ { 295, 2, 0 },
    /* 11 */ { 329, 3, 0 },
    /* 12 */ { FACE_CUES_END, 0, 0 },
};

extern ActorFunc g_geetzHumanFormAfterForbiddenIslandStates[];

/* 0x800F45B8 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue5EyeCues[3] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 15, 2, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F45C4 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue5MouthCues[17] = {
    /* 0 */ { 0, 3, 0 },
    /* 1 */ { 15, 4, 0 },
    /* 2 */ { 52, 5, 0 },
    /* 3 */ { 110, 6, 0 },
    /* 4 */ { 140, 5, 0 },
    /* 5 */ { 165, 3, 0 },
    /* 6 */ { 180, 5, 0 },
    /* 7 */ { 282, 6, 0 },
    /* 8 */ { 314, 5, 0 },
    /* 9 */ { 335, 6, 0 },
    /* 10 */ { 360, 5, 0 },
    /* 11 */ { 370, 6, 0 },
    /* 12 */ { 385, 5, 0 },
    /* 13 */ { 400, 6, 0 },
    /* 14 */ { 430, 5, 0 },
    /* 15 */ { 465, 6, 0 },
    /* 16 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800EBE04 */
void GeetzHumanForm_AdvanceMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = primaryCues + g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndices[0];
    cues[1] = secondaryCues + g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_geetzHumanFormMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_geetzHumanFormMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

/* 0x800E9E00 */
void UpdateGeetzHumanForm_AfterGeetzBattle_StandStill(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_geetzHumanFormAfterGeetzBattleCollisionShape;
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
        InitializeDualMotionTrack(motion, g_geetzHumanFormAfterGeetzBattleEyeAnimations,
                                  g_geetzHumanFormAfterGeetzBattleMouthAnimations);
        HoldEyes(self, motion, 8);
        HoldMouth(self, motion, 8);
    }
}

/* 0x800EBC80 */
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue3(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 1;
            break;
        case 41:
            self->animation = 2;
            break;
        case 190:
            self->animation = 3;
            break;
    }
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant2Cue3EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant2Cue3MouthCues);
}

/* 0x800EBB28 */
void GeetzHumanForm_AfterForbiddenIsland_Variant1_TalkOnCue1(Actor *self)
{
    int floorHeight;
    switch (g_eventSceneFrame) {
        case 0:
            g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            floorHeight = GetEntityFloorHeight((struct EntityBody *)self);
            self->animation = 10;
            self->position.components.y.value = floorHeight << 16;
            g_geetzHumanFormMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 32;
            break;
        case 10:
            self->animation = 11;
            break;
        case 220:
            self->animation = 12;
            break;
    }
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant1Cue1EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant1Cue1MouthCues);
}

/* 0x800EBA08 */
void GeetzHumanForm_AfterForbiddenIsland_Variant0_DropToFloorOnCue2(Actor *self)
{
    int floorHeight;
    if (g_eventSceneFrame == 0) {
        g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->phase = 0;
        self->velocity.y = 192;
    }
    switch (self->phase) {
        case 0:
            self->position.components.y.value += self->velocity.y * 4096;
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            if (floorHeight <= self->position.components.y.parts.units) {
                self->position.components.y.value = floorHeight << 16;
                self->animation = 9;
                self->phase++;
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 10;
                self->phase++;
            }
            break;
    }
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant0EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EB9DC */
void GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue1(Actor *self)
{
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant0EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EB7D0 */
void GeetzHumanForm_AfterForbiddenIsland_Init(Actor *self)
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
    InitializeDualMotionTrack(g_geetzHumanFormMotionTrack, g_geetzHumanFormAfterForbiddenIslandEyeAnimations,
                              g_geetzHumanFormAfterForbiddenIslandMouthAnimations);
    SetEyeAnimation(g_geetzHumanFormMotionTrack, 0, 0);
    SetMouthAnimation(g_geetzHumanFormMotionTrack, 0, 0);
    ENTITY_START_STATE(self, 1);
    GeetzHumanForm_AfterForbiddenIsland_RunSceneStepAndAnimate(self);
}

/* 0x800EB72C */
void UpdateGeetzHumanForm_AfterForbiddenIsland(Actor *self)
{
    g_geetzHumanFormMotionTrack = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_geetzHumanFormAfterForbiddenIslandStates[self->state](self);
}

/* 0x800EB8B8 */
void GeetzHumanForm_AfterForbiddenIsland_RunSceneStepAndAnimate(Actor *self)
{
    g_geetzHumanFormAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(
            self, self->animation,
            g_geetzHumanFormMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep);
        g_geetzHumanFormMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 0;
    }
    AdvanceFaceAnimation(self, &g_geetzHumanFormMotionTrack->faceData.face);
}

/* 0x800EBD54 */
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue5(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 3;
            g_geetzHumanFormMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 24;
            break;
        case 15:
            self->animation = 4;
            break;
        case 52:
            self->animation = 5;
            break;
        case 276:
            self->animation = 6;
            break;
        case 314:
            self->animation = 7;
            break;
    }
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant2Cue5EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant2Cue5MouthCues);
}

/* 0x800EBAEC */
void GeetzHumanForm_AfterForbiddenIsland_Variant1_StartAnimation10OnCue0(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 10;
        g_geetzHumanFormMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 32;
    }
}

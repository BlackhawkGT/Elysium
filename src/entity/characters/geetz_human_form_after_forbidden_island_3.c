#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_scene.h"
#include "player.h"
#include "scene_entity_functions.h"
#include "struct_copies.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "entity_animation_functions.h"

/* 0x800F4560 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F4568 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2MouthCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800EB98C */
void GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue0(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 8;
    }
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant0EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant0MouthCues);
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

/* 0x800EBBE8 */
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue1(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 0;
    }
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant2EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant2MouthCues);
}

/* 0x800EBC34 */
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue2(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 0;
    }
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant2EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant2MouthCues);
}

/* 0x800EBD08 */
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue4(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 0;
    }
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant2EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant2MouthCues);
}

/* 0x800E9CE0 */
void UpdateGeetzHumanForm_AfterGeetzBattle(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SceneActorData *data = SCENE_ACTOR_DATA(self);

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_geetzHumanFormAfterGeetzBattleScripts[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &data->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              data->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((data->motionCueIndicesData.animation.animationFlags & 3) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((EntityBody *)self, 64, 256, 0);
    }
}

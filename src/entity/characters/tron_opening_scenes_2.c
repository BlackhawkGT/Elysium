#include "tron_opening_scenes.h"
#include "barrell_scene.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "entity_animation_functions.h"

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

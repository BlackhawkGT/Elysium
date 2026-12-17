#include "teisel_opening_scenes.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "wrapped_weapon_updates.h"

/* 0x800E8F90 */
void Teisel_SceneAnimationFrom4(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_teiselMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 4;
            g_teiselMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.holdCurrentFrame = 1;
            break;
        case 70:
            g_teiselMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.holdCurrentFrame = 0;
            break;
        case 130:
            self->animation = 5;
            break;
        case 170:
            self->animation = 6;
    }
    Teisel_AdvanceMotionScript(g_teiselSceneAnimationFrom4EyeCues, g_teiselSceneAnimationFrom4MouthCues);
}

/* 0x800F3C58 */
FaceCue g_teiselSceneAnimationFrom4EyeCues[5] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 70, 2, 0 },
    /* 2 */ { 104, 3, 0 },
    /* 3 */ { 144, 1, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3C6C */
FaceCue g_teiselSceneAnimationFrom4MouthCues[7] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 70, 6, 0 },
    /* 2 */ { 90, 0, 0 },
    /* 3 */ { 104, 7, 0 },
    /* 4 */ { 170, 8, 0 },
    /* 5 */ { 245, 0, 0 },
    /* 6 */ { FACE_CUES_END, 0, 0 },
};

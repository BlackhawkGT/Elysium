#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "teisel_opening_scenes.h"
#include "wrapped_weapon_updates.h"

/* 0x800E8E60 */
void Teisel_SceneAnimation17(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_teiselMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 17;
        self->rotation.pitch = 152;
    }
    Teisel_AdvanceMotionScript(g_teiselSceneAnimation17EyeCues, g_teiselSceneAnimation17MouthCues);
}

/* 0x800E8F08 */
void Teisel_SceneAnimation1To3(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_teiselMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 1;
            break;
        case 290:
            self->animation = 2;
            break;
        case 444:
            self->animation = 3;
            break;
    }
    Teisel_AdvanceMotionScript(g_teiselSceneAnimation1To3EyeCues, g_teiselSceneAnimation1To3MouthCues);
}

/* 0x800E8EB8 */
void Teisel_SceneAnimation18(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_teiselMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 18;
    }
    Teisel_AdvanceMotionScript(g_teiselSceneAnimation18EyeCues, g_teiselSceneAnimation18MouthCues);
}

/* 0x800F3C14 */
FaceCue g_teiselSceneAnimation1To3EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3C1C */
FaceCue g_teiselSceneAnimation1To3MouthCues[15] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 10, 10, 0 },
    /* 2 */ { 20, 13, 0 },
    /* 3 */ { 28, 0, 0 },
    /* 4 */ { 35, 10, 0 },
    /* 5 */ { 78, 0, 0 },
    /* 6 */ { 290, 11, 0 },
    /* 7 */ { 330, 0, 0 },
    /* 8 */ { 340, 11, 0 },
    /* 9 */ { 390, 0, 0 },
    /* 10 */ { 408, 11, 0 },
    /* 11 */ { 420, 0, 0 },
    /* 12 */ { 444, 11, 0 },
    /* 13 */ { 500, 0, 0 },
    /* 14 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3BF4 */
FaceCue g_teiselSceneAnimation18EyeCues[2] = {
    /* 0 */ { 0, 1, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3BFC */
FaceCue g_teiselSceneAnimation18MouthCues[6] = {
    /* 0 */ { 0, 1, 0 },
    /* 1 */ { 18, 2, 0 },
    /* 2 */ { 110, 0, 0 },
    /* 3 */ { 130, 2, 0 },
    /* 4 */ { 210, 0, 0 },
    /* 5 */ { FACE_CUES_END, 0, 0 },
};

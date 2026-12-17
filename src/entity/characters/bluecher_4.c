#include "character_functions.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "object_functions.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"

/* 0x800E7734 */
void Bluecher_SceneAnimation12To14(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_bluecherMotion->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 12;
            break;
        case 170:
            self->animation = 13;
            break;
        case 370:
            self->animation = 14;
            self->rotation.heading -= 933;
            break;
    }
    Bluecher_AdvanceMotionScript(g_bluecherSceneAnimation12To14EyeCues, g_bluecherSceneAnimation12To14MouthCues);
}

/* 0x800F3614 */
FaceCue g_bluecherSceneAnimation12To14EyeCues[3] = {
    /* 0 */ { 0, 4, 0 },
    /* 1 */ { 20, 5, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3620 */
FaceCue g_bluecherSceneAnimation12To14MouthCues[11] = {
    /* 0 */ { 0, 6, 0 },
    /* 1 */ { 30, 0, 0 },
    /* 2 */ { 50, 6, 0 },
    /* 3 */ { 70, 0, 0 },
    /* 4 */ { 80, 6, 0 },
    /* 5 */ { 122, 0, 0 },
    /* 6 */ { 170, 6, 0 },
    /* 7 */ { 230, 0, 0 },
    /* 8 */ { 255, 6, 0 },
    /* 9 */ { 350, 0, 0 },
    /* 10 */ { FACE_CUES_END, 0, 0 },
};

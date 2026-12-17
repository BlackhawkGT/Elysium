#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "state_tables.h"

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

#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "state_tables.h"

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

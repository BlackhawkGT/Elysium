#include "callbacks_entity.h"
#include "bluecher_scenes.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "wrapped_weapon_updates.h"

/* 0x800E8A90 */
void Bluecher_Ending_AnimateFaceOnCues(struct Actor *self, EventScene *scene)
{
    AdvanceMotionScript(self, g_bluecherEndingFaceEyeCues, g_bluecherEndingFaceMouthCues);
}

/* 0x800F1FAC */
FaceCue g_bluecherEndingFaceEyeCues[3] = {
    /* 0 */ { 224, 1, 0 },
    /* 1 */ { 303, 0, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1FB8 */
FaceCue g_bluecherEndingFaceMouthCues[3] = {
    /* 0 */ { 224, 1, 0 },
    /* 1 */ { 303, 0, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

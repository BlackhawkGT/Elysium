#include "tron_opening_scenes.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"

/* 0x800EA10C */
void Tron_SceneAnimation9To10(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_tronMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 9;
            *(signed char *)&self->parts[12].display |= PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            *(signed char *)&self->parts[13].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            break;
        case 180:
            self->animation = 10;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[11].display |= PART_HIDDEN;
            *(signed char *)&self->parts[13].display |= PART_HIDDEN;
            self->parts[12].display &= ~PART_HIDDEN;
            break;
    }
    Tron_AdvanceMotionScript(g_tronSceneAnimation9To10EyeCues, g_tronSceneAnimation9To10MouthCues);
}

/* 0x800F3FA0 */
FaceCue g_tronSceneAnimation9To10EyeCues[3] = {
    /* 0 */ { 0, 3, 0 },
    /* 1 */ { 110, 4, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3FAC */
FaceCue g_tronSceneAnimation9To10MouthCues[3] = {
    { 0, 5, 0 },
    { 110, 6, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800EA1E4 */
void Tron_AdvanceMotionScript(FaceCue *eyeCues, FaceCue *mouthCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = eyeCues + g_tronMotionTrack->motionCueIndicesData.motionCueIndices[0];
    cues[1] = mouthCues + g_tronMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_tronMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_tronMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_tronMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

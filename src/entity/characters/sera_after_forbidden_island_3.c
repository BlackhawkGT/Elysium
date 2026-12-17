#include "entity.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "sera_after_forbidden_island.h"

/* 0x800EC6C8 */
void Sera_AfterForbiddenIsland_AdvanceMotionScript(FaceCue *eyeCues, FaceCue *mouthCues)
{
    FaceCue *cue;
    int i;
    FaceCue *nextCues[2];
    nextCues[0] = eyeCues + g_seraAfterForbiddenIslandMotionTrack->faceCues[0];
    nextCues[1] = mouthCues + g_seraAfterForbiddenIslandMotionTrack->faceCues[1];
    for (i = 0; i < 2; i++) {
        cue = nextCues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_seraAfterForbiddenIslandMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_seraAfterForbiddenIslandMotionTrack, nextCues[0]->animation, nextCues[0]->step);
            }
            g_seraAfterForbiddenIslandMotionTrack->faceCues[i]++;
        }
    }
}

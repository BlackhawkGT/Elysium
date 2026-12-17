#include "game_globals.h"
#include "game_macros.h"
#include "sulphur_bottom_sailor_motion.h"

/* 0x800E8628 */
void StepSulphurBottomSailorMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *nextCues[2];
    int i;
    nextCues[0] = primaryCues + g_sulphurBottomSailorMotionTrack->motionCueIndicesData.motionCueIndices[0];
    nextCues[1] = secondaryCues + g_sulphurBottomSailorMotionTrack->motionCueIndicesData.motionCueIndices[1];
    for (i = 0; i < 2; i++) {
        if (nextCues[i]->frame != FACE_CUES_END && nextCues[i]->frame == g_eventSceneFrame) {
            g_sulphurBottomSailorMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
    }
}

#include "entity.h"
#include "face_animation.h"
#include "game_globals.h"
#include "geetz_scene.h"
#include "scene_entity_functions.h"
#include "game_functions.h"


/* 0x800EBD54 */
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue5(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 3;
            g_geetzHumanFormMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 24;
            break;
        case 15:
            self->animation = 4;
            break;
        case 52:
            self->animation = 5;
            break;
        case 276:
            self->animation = 6;
            break;
        case 314:
            self->animation = 7;
            break;
    }
    GeetzHumanForm_AdvanceMotionScript(g_geetzHumanFormAfterForbiddenIslandVariant2Cue5EyeCues,
                                       g_geetzHumanFormAfterForbiddenIslandVariant2Cue5MouthCues);
}

/* 0x800F45B8 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue5EyeCues[3] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 15, 2, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F45C4 */
FaceCue g_geetzHumanFormAfterForbiddenIslandVariant2Cue5MouthCues[17] = {
    /* 0 */ { 0, 3, 0 },
    /* 1 */ { 15, 4, 0 },
    /* 2 */ { 52, 5, 0 },
    /* 3 */ { 110, 6, 0 },
    /* 4 */ { 140, 5, 0 },
    /* 5 */ { 165, 3, 0 },
    /* 6 */ { 180, 5, 0 },
    /* 7 */ { 282, 6, 0 },
    /* 8 */ { 314, 5, 0 },
    /* 9 */ { 335, 6, 0 },
    /* 10 */ { 360, 5, 0 },
    /* 11 */ { 370, 6, 0 },
    /* 12 */ { 385, 5, 0 },
    /* 13 */ { 400, 6, 0 },
    /* 14 */ { 430, 5, 0 },
    /* 15 */ { 465, 6, 0 },
    /* 16 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800EBE04 */
void GeetzHumanForm_AdvanceMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = primaryCues + g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndices[0];
    cues[1] = secondaryCues + g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_geetzHumanFormMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_geetzHumanFormMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_geetzHumanFormMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

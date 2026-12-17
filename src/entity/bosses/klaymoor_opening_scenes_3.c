#include "klaymoor_after_island_variant_cues.h"
#include "entity.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"

FaceCue g_klaymoorAfterForbiddenIslandVariant1Cue4EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

FaceCue g_klaymoorAfterForbiddenIslandVariant1Cue4MouthCues[1] = {
    /* 0 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800EABD0 */
void Klaymoor_AfterForbiddenIsland_Variant0_TalkOnCue0(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 2;
    }
    Klaymoor_StepMotionScript(g_klaymoorAfterForbiddenIslandVariant0EyeCues,
                              g_klaymoorAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EAD08 */
void Klaymoor_AfterForbiddenIsland_Variant1_WalkForwardOnCue4(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 3;
        self->velocity.z = -49;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
    Klaymoor_StepMotionScript(g_klaymoorAfterForbiddenIslandVariant1Cue4EyeCues,
                              g_klaymoorAfterForbiddenIslandVariant1Cue4MouthCues);
}

/* 0x800EAD70 */
void Klaymoor_StepMotionScript(FaceCue *primaryKeys, FaceCue *secondaryKeys)
{
    FaceCue *key;
    int i;
    FaceCue *nextKeys[2];
    nextKeys[0] = primaryKeys + (uint32_t)g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndices[0];
    nextKeys[1] = secondaryKeys + (uint32_t)g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        key = nextKeys[i];
        if ((FACE_CUES_END != key->frame) && (key->frame == g_eventSceneFrame)) {
            if (i == 0) {
                SetEyeAnimation(g_klaymoorMotionTrack, (uint32_t)nextKeys[0]->animation, (uint32_t)nextKeys[0]->step);
            }
            g_klaymoorMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

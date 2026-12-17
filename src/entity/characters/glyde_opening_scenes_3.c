#include "glyde_opening_scenes.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "wrapped_weapon_updates.h"

/* 0x800E8980 */
void Glyde_SceneAnimation0To1(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_glydeMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 0;
            break;
        case 170:
            self->animation = 1;
            break;
    }
    Glyde_StepMotionScript(g_glydeSceneAnimation0To1EyeCues, g_glydeSceneAnimation0To1MouthCues);
}

/* 0x800E8A4C */
void Glyde_SceneWalkAnimation4(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_glydeMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 4;
        self->velocity.z = -49;
        *(signed char *)&self->parts[4].display |= PART_HIDDEN;
        *(signed char *)&self->parts[11].display |= PART_HIDDEN;
        self->parts[10].display &= ~PART_HIDDEN;
    }
    MoveEntityLocal((EntityBody *)self, self->velocity.x, 0, self->velocity.z);
    Glyde_StepMotionScript(g_glydeSceneWalkAnimation4EyeCues, g_glydeSceneWalkAnimation4MouthCues);
}

/* 0x800F39E8 */
FaceCue g_glydeSceneAnimation0To1EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F39F0 */
FaceCue g_glydeSceneAnimation0To1MouthCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3A28 */
FaceCue g_glydeSceneWalkAnimation4EyeCues[2] = {
    /* 0 */ { 0, 5, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3A30 */
FaceCue g_glydeSceneWalkAnimation4MouthCues[3] = {
    /* 0 */ { 0, 5, 0 },
    /* 1 */ { 35, 6, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800E8AE0 */
void Glyde_StepMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = primaryCues + g_glydeMotionTrack->motionCueIndicesData.motionCueIndices[0];
    cues[1] = secondaryCues + g_glydeMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_glydeMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_glydeMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_glydeMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

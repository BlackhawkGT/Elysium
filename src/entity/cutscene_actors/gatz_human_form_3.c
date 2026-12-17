#include "entity.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "struct_copies.h"
#include "gatz_human_form.h"

/* 0x800EB544 */
void GatzHumanForm_Variant0_LeapAwayOnCue2(Actor *self)
{
    uint8_t oldFlags;
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_gatzHumanFormMotionTrack->motionCueIndicesData.animationStart = 0;
            self->animation = 4;
            self->velocity.z = -256;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase = 0;
            break;
        case 5:
            self->velocity.y = -1024;
            self->acceleration.y = 192;
            self->airborne = 1;
            self->phase++;
            break;
        case 30:
            oldFlags = self->flags;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->airborne = 0;
            self->flags = oldFlags & ~ENTITY_VISIBLE;
            break;
    }
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    GatzHumanForm_StepMotionScript(g_gatzHumanFormVariant0EyeCues, g_gatzHumanFormVariant0MouthCues);
}

/* 0x800EB640 */
void GatzHumanForm_StepMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *primaryCue;
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    primaryCue = primaryCues + g_gatzHumanFormMotionTrack->motionCueIndicesData.animation.animationFlags;
    cues[0] = primaryCue;
    cues[1] = secondaryCues + g_gatzHumanFormMotionTrack->motionCueIndicesData.animation.animationFrame;
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_gatzHumanFormMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_gatzHumanFormMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_gatzHumanFormMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

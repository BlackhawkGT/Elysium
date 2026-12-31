#include "entity.h"
#include "entity_views.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"

/* 0x800ECAC8 */
void ResetActorVelocityAndScale(Actor *self)
{
    ACTOR_DATA(self)->velocity.xy = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
    ResetScale(self);
}

/* 0x800F6304 */
int TurnEntityPitchBySignedStep(EntityBody *self, int target, int step)
{
    int delta;
    uint32_t stepSize;

    delta = ShortestAngleDelta12(self->rotation.pitch, target);
    stepSize = step;
    if (step < 0) {
        stepSize = 0u - stepSize;
    }
    if ((uint32_t)delta + stepSize < stepSize * 2) {
        if (step > 0) {
            self->rotation.pitch += delta;
        } else {
            self->rotation.pitch -= delta;
        }
    } else {
        if ((int32_t)stepSize < delta) {
            self->rotation.pitch += step;
        }
        if (delta < (int32_t)(0u - stepSize)) {
            self->rotation.pitch -= step;
        }
    }
    return delta;
}

/* 0x800E9D80 */
void AdvanceMotionScript(Actor *self, FaceCue *primaryCues, FaceCue *secondaryCues)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = primaryCues + motion->motionCueIndicesData.motionCueIndices[0];
    cues[1] = secondaryCues + motion->motionCueIndicesData.motionCueIndices[1];
    for (i = 0; i < 2; i++) {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(motion, cue->animation, cue->step);
            } else {
                SetEyeAnimation(motion, cues[0]->animation, cues[0]->step);
            }
            motion->motionCueIndicesData.motionCueIndices[i]++;
        }
    }
}

#include "entity.h"
#include "entity_animation_functions.h"
#include "face_animation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gatz_human_form.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "sera_scene.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800EB1F8 */
void UpdateGatzHumanForm(Actor *self)
{
    g_gatzHumanFormMotionTrack = (SceneActorData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_gatzHumanFormStates[self->state](self);
}

/* 0x800EB29C */
void GatzHumanForm_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    self->acceleration.z = 0;
    self->acceleration.y = 0;
    self->acceleration.x = 0;
    self->turnSpeed = 0;
    self->pitchSpeed = 0;
    self->turnAcceleration = 0;
    self->pitchAcceleration = 0;
    self->scale.z = 512;
    self->scale.y = 512;
    self->scale.x = 512;
    InitializeDualMotionTrack(g_gatzHumanFormMotionTrack, g_gatzHumanFormEyeAnimations, g_gatzHumanFormMouthAnimations);
    SetEyeAnimation(g_gatzHumanFormMotionTrack, 0, 0);
    SetMouthAnimation(g_gatzHumanFormMotionTrack, 0, 0);
    GatzHumanForm_RunSceneStepAndAnimate(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EB384 */
void GatzHumanForm_RunSceneStepAndAnimate(Actor *self)
{
    g_gatzHumanFormSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    AdvanceFaceAnimation(self, &g_gatzHumanFormMotionTrack->faceData.face);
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

/* 0x800EB4A0 */
void GatzHumanForm_Variant0_TalkOnCue1(Actor *self)
{
    int entityFloorHeight;
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_gatzHumanFormMotionTrack->motionCueIndicesData.animationStart = 0;
            break;
        case 1060:
            self->animation = 1;
            break;
        case 1470:
            self->animation = 2;
            break;
        case 1826:
            self->animation = 3;
            break;
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.value = (int32_t)((uint32_t)entityFloorHeight << 16);
    GatzHumanForm_StepMotionScript(g_gatzHumanFormVariant0Cue1EyeCues, g_gatzHumanFormVariant0Cue1MouthCues);
}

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

/* 0x800EB43C */
void GatzHumanForm_Variant0_TalkOnCue0(Actor *self)
{
    int entityFloorHeight;
    if (g_eventSceneFrame == 0) {
        *(uint16_t *)&g_gatzHumanFormMotionTrack->motionCueIndicesData.animationStart = 0;
        self->animation = 0;
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.value = (int32_t)((uint32_t)entityFloorHeight << 16);
    GatzHumanForm_StepMotionScript(g_gatzHumanFormVariant0EyeCues, g_gatzHumanFormVariant0MouthCues);
}

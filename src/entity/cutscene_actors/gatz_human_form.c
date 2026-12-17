#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gatz_human_form.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sera_scene.h"
#include "entity_animation_functions.h"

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

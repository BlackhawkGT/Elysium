#include "yuna_stage1c_scene.h"
#include "game_functions.h"
#include "game_macros.h"
#include "flag_names.h"
#include "player.h"
#include "entity_animation_functions.h"

/* 0x800EC8DC */
void YunaBody_Stage1C_Init(Actor *self)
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
    InitializeDualMotionTrack(g_yunaBodyMotionTrack, g_yunaBodyStage1CEyeAnimations, g_yunaBodyStage1CMouthAnimations);
    SetEyeAnimation(g_yunaBodyMotionTrack, 0, 0);
    SetMouthAnimation(g_yunaBodyMotionTrack, 0, 0);
    SetModelPartTransparency(self, 5, 1, 0);
    SetModelPartTransparency(self, 8, 1, 0);
    YunaBody_Stage1C_RunSceneStepAndAnimate(self);
    ENTITY_START_STATE(self, 1);
}

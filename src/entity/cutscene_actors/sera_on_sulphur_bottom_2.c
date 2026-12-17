#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "sera_on_sulphur_bottom_scene.h"
#include "scene_entity_functions.h"
#include "sera_scene.h"
#include "entity_animation_functions.h"

/* 0x800ECEA4 */
void SeraOnSulphurBottom_RunVariantSceneStep(Actor *self)
{
    g_seraOnSulphurBottomSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    AdvanceFaceAnimation(self, &g_seraOnSulphurBottomMotionTrack->faceData.face);
}

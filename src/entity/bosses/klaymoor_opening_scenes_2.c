#include "entity.h"
#include "game_functions.h"
#include "klaymoor_after_island_cues.h"
#include "scene_entity_functions.h"
#include "sera_scene.h"
#include "entity_animation_functions.h"

extern ActorFunc *g_klaymoorAfterForbiddenIslandSceneSteps[];

/* 0x800EAB18 */
void Klaymoor_AfterForbiddenIsland_RunSceneStepAndAnimate(Actor *self)
{
    g_klaymoorAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    AdvanceFaceAnimation(self, &g_klaymoorMotionTrack->faceData.face);
}

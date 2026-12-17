#include "barrell_scene.h"
#include "glyde_opening_scenes.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "wrapped_weapon_updates.h"
#include "entity_animation_functions.h"

/* 0x800E8850 */
void Glyde_AfterForbiddenIsland_RunVariantSceneStep(Actor *self)
{
    g_glydeAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    AdvanceFaceAnimation(self, &g_glydeMotionTrack->faceData.face);
}

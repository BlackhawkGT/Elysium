#include "yuna_stage1c_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "entity_shadows.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "game_macros.h"
#include "jakko.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_animation_functions.h"

/* 0x800ECA94 */
void YunaBody_Stage1C_Variant0_TalkOnCue0(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        *(uint16_t *)&g_yunaBodyMotionTrack->motionCueIndicesData.motionCueIndices[0] = 0;
        self->animation = 0;
    }
    StepYunaBodyMotionScript(g_yunaBodyStage1CVariant0EyeCues, g_yunaBodyStage1CVariant0MouthCues);
}

extern ActorSceneFunc g_yunaBodySulphurBottomDeckStates[];

/* 0x800EDEA0 */
void UpdateYunaBody_SulphurBottomDeck(Actor *self)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_yunaBodySulphurBottomDeckStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (motion->shadowXData.scene.sceneFlag != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
    AdvanceFaceAnimation(self, &motion->face);
}

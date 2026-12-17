#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_shadows.h"
#include "glyde_nino_roof.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "scalar_types.h"
#include "sera.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "wrapped_weapon_updates.h"
#include "entity_animation_functions.h"

/* 0x800EE500 */
void UpdateGlyde_NinoRoof(Actor *self)
{
    ShortVector shadowCenter;
    struct FaceMotion *motion = (struct FaceMotion *)&self->data;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeNinoRoofStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, motion);
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if (self->variant == 2) {
            shadowCenter.x = self->position.components.x.parts.units;
            shadowCenter.y = self->position.components.y.parts.units;
            shadowCenter.z = self->position.components.z.parts.units;
            AddShadowAt((EntityBody *)self, &shadowCenter.x, 64, 128, 0);
        }
    }
}

/* 0x80107740 */
ActorFunc g_glydeNinoRoofStates[2] = {
    Glyde_NinoRoof_Init,
    Glyde_NinoRoof_RunVariant,
};

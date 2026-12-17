#include "struct_copies.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

/* 0x800ED3B0 */
void UpdateYunaArm(Actor *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_yunaArmCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->rotation.pitch = 0;
            self->rotation.roll = 80;
            break;
        case 1:
            if (g_eventSceneCueTime == 120) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            switch (self->step) {
                case 0:
                    PlaySoundAt(0xe3, &self->position.coordinates);
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = 0x5ad6;
                    GetModelPartPosition(self, 2)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 3)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 4)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 5)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 6)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 7)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 8)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 9)->blend = ENTITY_TINT_NORMAL;
                    self->step++;
                    break;
                case 1:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = 0x4a52;
                    GetModelPartPosition(self, 2)->blend = 0x5ad6;
                    GetModelPartPosition(self, 3)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 4)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 5)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 6)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 7)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 8)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 9)->blend = ENTITY_TINT_NORMAL;
                    self->step++;
                    break;
                case 2:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 2)->blend = 0x4a52;
                    GetModelPartPosition(self, 3)->blend = 0x5ad6;
                    GetModelPartPosition(self, 4)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 5)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 6)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 7)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 8)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 9)->blend = ENTITY_TINT_NORMAL;
                    self->step++;
                    break;
                case 3:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 2)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 3)->blend = 0x4a52;
                    GetModelPartPosition(self, 4)->blend = 0x5ad6;
                    GetModelPartPosition(self, 5)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 6)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 7)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 8)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 9)->blend = ENTITY_TINT_NORMAL;
                    self->step++;
                    break;
                case 4:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 2)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 3)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 4)->blend = 0x4a52;
                    GetModelPartPosition(self, 5)->blend = 0x5ad6;
                    GetModelPartPosition(self, 6)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 7)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 8)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 9)->blend = ENTITY_TINT_NORMAL;
                    self->step++;
                    break;
                case 5:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 2)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 3)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 4)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 5)->blend = 0x4a52;
                    GetModelPartPosition(self, 6)->blend = 0x5ad6;
                    GetModelPartPosition(self, 7)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 8)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 9)->blend = ENTITY_TINT_NORMAL;
                    self->step++;
                    break;
                case 6:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 2)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 3)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 4)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 5)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 6)->blend = 0x4a52;
                    GetModelPartPosition(self, 7)->blend = 0x5ad6;
                    GetModelPartPosition(self, 8)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 9)->blend = ENTITY_TINT_NORMAL;
                    self->step++;
                    break;
                case 7:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 2)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 3)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 4)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 5)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 6)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 7)->blend = 0x4a52;
                    GetModelPartPosition(self, 8)->blend = 0x5ad6;
                    GetModelPartPosition(self, 9)->blend = ENTITY_TINT_NORMAL;
                    self->step++;
                    break;
                case 8:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 2)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 3)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 4)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 5)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 6)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 7)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 8)->blend = 0x4a52;
                    GetModelPartPosition(self, 9)->blend = 0x5ad6;
                    self->step++;
                    break;
                case 9:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 2)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 3)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 4)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 5)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 6)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 7)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 8)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 9)->blend = 0x4a52;
                    self->step++;
                    break;
                case 10:
                    self->tint = 0;
                    GetModelPartPosition(self, 1)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 2)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 3)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 4)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 5)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 6)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 7)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 8)->blend = ENTITY_TINT_NORMAL;
                    GetModelPartPosition(self, 9)->blend = ENTITY_TINT_NORMAL;
                    ENTITY_START_STATE(self, 3);
                    break;
            }
            break;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
        } else {
            StepPrimaryAnimation(self);
        }
    }
}

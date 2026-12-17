#include "angles.h"
#include "callbacks_entity.h"
#include "carryable_actor_data.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "world_functions.h"
#include "servbot_common_callbacks.h"
#include "servbot_common_collision.h"

/* 0x800EB878 */
void Servbot_Common_RunStep(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    int damageResult;
    if ((data->animationStartFrameData.animation.animationStartFrame & 2) == 0) {
        damageResult = Pig_Variant1_ApplyDamage(self);
        if ((data->animationStartFrameData.animation.animationStartFrame & 4) == 0) {
            switch (damageResult) {
                case 1:
                    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, data->headingData.heading) + ANGLE_90) <
                        ANGLE_180) {
                        self->step = 4;
                    } else {
                        self->step = 6;
                    }
                    ENTITY_RESET_PHASE(self);
                    break;
                case 2:
                    self->step = 8;
                    ENTITY_RESET_PHASE(self);
                    break;
                case 4:
                    self->step = 9;
                    ENTITY_RESET_PHASE(self);
                    break;
            }
        }
    }
    g_servbotCommonSteps[self->step](self);
    if (Servbot_Common_MoveWithCollision(self) != 0) {
        switch (data->moodData.behavior.mood) {
            case 1:
                self->step = 11;
                ENTITY_RESET_PHASE(self);
                break;
            case 2:
                self->step = 12;
                ENTITY_RESET_PHASE(self);
                break;
        }
    }
    if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0) {
        if (--data->moodData.behavior.offScreenTimer < 0) {
            if ((self->variant & 0x7f) == 3) {
                *self->spawn.removedFlag = 1;
            }
            RemoveActor(self);
        }
    } else {
        data->moodData.behavior.offScreenTimer = 90;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (TryPlayerLiftEntity(self, 0) != 0) {
            ENTITY_START_STATE(self, 2);
            PIG_DATA(self)->animationStartFrameData.animation.animationStartFrame |= SERVBOT_COMMON_NO_HIT_SPHERE;
            self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
        }
    }
}

/* 0x800EBA54 */
void Servbot_Common_DropIn(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    if (self->phase == 0) {
        self->animation = 16;
        SetEyesFrame(self, 6);
        data->moodData.behavior.mood = 0;
        data->animationStartFrameData.animation.animationStartFrame |= 8;
        self->acceleration.y = 64;
        self->airborne = 1;
        ENTITY_START_PHASE(self, 1);
    }
    Pig_Variant2_BounceAndLand(self);
}

/* 0x800F93AC */
ActorFunc g_servbotCommonSteps[14] = {
    Servbot_Common_DropIn,
    Servbot_Common_ChooseWalkOrStartle,
    Pig_Variant1_WalkAround,
    Pig_Variant1_Startle,
    Servbot_Common_FallBackward,
    Servbot_Common_GetUpFromBack,
    Servbot_Common_FallForward,
    Servbot_Common_GetUpFromFront,
    Pig_Variant1_KnockedBack,
    Servbot_Common_KnockedBackAfterDefeat,
    Servbot_Common_SpawnRisingSmokeRandomly,
    Servbot_Common_HopBackward,
    Servbot_Common_FallAfterBump,
    Servbot_Common_WatchThenHop,
};

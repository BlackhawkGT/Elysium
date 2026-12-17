#include "mutti_turning.h"
#include "callbacks_entity.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "main_resource_bits.h"
int ApproachMuttiTarget();
void PlayMuttiLoopSound();
int SlowMuttiToStop();


/* 0x800F6404 */
void Mutti_FlyToSecondPosition(Model *self)
{
    MuttiData *data = MUTTI_DATA(self);
    int result;
    uint32_t heading;
    EntityPosition target;
    self->spawn.settings.spawnSetting = 1;
    switch (self->phase) {
        case 0:
            target.x.value = -0x4500000;
            target.z.value = 0xf8800000;
            heading = GetHeadingTo(&target, &self->position.coordinates);
            result = Mutti_TurnTowardFast(self, (uint32_t)heading);
            if (result != 0) {
                ENTITY_START_PHASE(self, 1);
                break;
            }
            break;
        case 1:
            target.x.value = -0x4500000;
            target.z.value = 0xf8800000;
            heading = GetHeadingTo(&target, &self->position.coordinates);
            Mutti_TurnTowardSlow(self, (uint32_t)heading);
            target.z.value = self->position.components.z.value;
            result = ApproachMuttiTarget(self, &target, 0, 128);
            if (0 < result) {
                ENTITY_START_PHASE(self, 2);
                break;
            }
            break;
        case 2:
            target.x.value = -0x4500000;
            target.z.value = 0xf8800000;
            result = MoveMuttiTowardTarget(self, &target, 64, 256);
            if (result < 0) {
                ENTITY_START_PHASE(self, 3);
                break;
            }
            break;
        case 3:
            result = IsStageFlagSet(STAGE_FLAG_NINO_SHIP_DOCK_SKOVOROD_WRECK_GONE);
            if (result != 0) {
                data->battlePhase = 1;
                SetGameFlag(FLAG_MUTTI_SECOND_PHASE_STARTED);
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                break;
            }
            result = SlowMuttiToStop(self);
            if (result != 0) {
                data->battlePhase = 1;
                SetGameFlag(FLAG_MUTTI_SECOND_PHASE_STARTED);
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    PlayMuttiLoopSound(self);
}

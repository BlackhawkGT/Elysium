#include "angles.h"
#include "entity.h"
#include "flying_ship_dock_elevator_spawning.h"
#include "game_functions.h"
#include "game_globals.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "flag_names.h"
#include "main_resource_bits.h"

/* 0x800F7C80 */
void FlyingShipDockElevator_UnloadProps(Model *self)
{
    ElevatorData *data = ELEVATOR_DATA(self);
    Model *spawned;
    uint32_t flag;
    switch (self->phase) {
        case 0:
            data->childCount = 2;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (g_storyProgress == 6 && (spawned = CreateStageModel()) != 0) {
                spawned->flags = 1;
                spawned->type = 1;
                spawned->subtype = 0;
                spawned->variant = 2;
                spawned->position.components.x.value = -0x6800000;
                spawned->position.components.y.value = -0x6000000;
                spawned->position.components.z.value = 0x7000000;
                spawned->rotation.heading = ANGLE_270;
                spawned->spawn.settings.spawnSetting =
                    g_flyingShipDockElevatorChildSettings[2u - (uint32_t)data->childCount];
                spawned->spawn.settings.spawnSetting2 = self->index;
                flag = STAGE_FLAG_NINO_SHIP_DOCK_ELEVATOR_PROP_SLOT_FREE(data->childCount);
                ClearStageFlag(flag);
                TrackCountingSpawn(spawned, (short)flag);
            }
            data->timer = 30;
            ENTITY_START_PHASE(self, 2);
            break;
        case 2:
            if (--data->timer != 0) {
                return;
            }
            if (--data->childCount == 0) {
                data->targetHeight = -2048;
                self->acceleration.y = -8;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            ENTITY_START_PHASE(self, 1);
            break;
    }
}

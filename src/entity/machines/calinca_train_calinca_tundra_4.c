#include "models_misc.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "game_macros.h"
#include "drache_ships.h"
#include "glyde_drache_drops.h"
#include "random.h"
#include "angles.h"
#include "struct_copies.h"
#include "scene_actors.h"
#include "flag_names.h"
#include "machines_small.h"
#include "servbot_mole.h"

/* 0x800F8050 */
void CalincaTrain_CalincaTundra_FallBack(Model *self)
{
    CalincaTrainData *data = CALINCA_TRAIN_DATA(self);
    uint8_t choice;
    uint8_t *stageEntity;

    stageEntity = g_stageEntities.bytes;
    ClearGameFlag(0x582);
    if (((EntityBody *)stageEntity)->position.components.x.parts.units - self->position.components.x.parts.units <=
        self->spawn.values.spawnValue2) {
        if (self->velocity.z < -512) {
            self->velocity.z += self->acceleration.z;
        } else {
            self->velocity.z = -512;
        }
    } else if (self->velocity.z > -640) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = -640;
        RaiseAreaSignal(data->signal, 1);
        self->step = 5;
        choice = NEXT_RANDOM2();
        if (choice < 51) {
            choice = 0;
        } else if (choice < 102) {
            choice = 1;
        } else if (choice < 153) {
            choice = 2;
        } else {
            choice = choice < 204 ? 3 : 4;
        }
        /* The byte timer keeps only the low byte of each stop time. */
        data->timer = g_calincaTrainStopTimes[choice];
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

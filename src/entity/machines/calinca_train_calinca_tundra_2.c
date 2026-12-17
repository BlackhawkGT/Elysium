#include "frame_counter.h"
#include "models_misc.h"
#include "calinca_train_side_switch.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "random.h"
#include "entity_allocators.h"

/* 0x800F848C */
void CalincaTrain_CalincaTundra_FallBackAndSwitchGap(Model *self)
{
    CalincaTrainData *data = CALINCA_TRAIN_DATA(self);
    if (g_stageEntities.body->position.components.x.parts.units - self->position.components.x.parts.units <=
        self->spawn.values.spawnValue2) {
        if (self->velocity.z < -512) {
            self->velocity.z += self->acceleration.z;
        } else {
            self->velocity.z = -512;
        }
    } else {
        if (self->velocity.z > -640) {
            self->velocity.z -= self->acceleration.z;
        } else {
            self->velocity.z = -640;
            if (data->timer) {
                data->timer--;
            } else {
                uint8_t *delays;
                if (self->spawn.values.spawnValue2 == 1024) {
                    self->spawn.values.spawnValue2 = -1024;
                    ClearGameFlag(0x586);
                    self->step = 8;
                } else {
                    self->spawn.values.spawnValue2 = 1024;
                    SetGameFlag(0x586);
                }
                delays = (uint8_t *)g_calincaTrainSideSwitchTimes;
                NEXT_RANDOM2();
                /* Only the low byte of each delay is used. */
                data->timer = delays[(g_randomSeed & 3) * 2];
            }
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

int16_t g_calincaTrainSideSwitchTimes[4] = {
    60,
    30,
    45,
    75,
};

#include "game_macros.h"
#include "machine_functions.h"

/* 0x800F85D4 */
void CalincaTrain_CalincaTundra_SmokeAndRollToStop(Model *self)
{
    int trainZ;
    Model *model;
    Unit *unit;
    uint32_t zSpread;
    uint32_t random;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if ((g_frameCounter & 1) != 0) {
        unit = CreateCommonUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->type = 0;
            unit->subtype = 0;
            unit->variant = 0;
            unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            unit->position.x = (((NEXT_RANDOM2() & 0x1ff) - 256) * 384 >> 8) + self->position.components.x.parts.units;
            unit->position.y = (-(NEXT_RANDOM2() & 0x1ff) * 384 >> 8) + self->position.components.y.parts.units;
            unit->position.z = (((NEXT_RANDOM2() & 0x1ff) - 256) * 384 >> 8) + self->position.components.z.parts.units;
            unit->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 0x7f) + 64;
        }
    }
    if ((g_frameCounter & 0x3f) == 0) {
        model = CreateStageModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 3;
            model->subtype = 0;
            model->variant = 0x1a;
            model->statsRow = 0;
            random = NEXT_RANDOM2();
            model->position.components.x.value =
                (uint32_t)self->position.components.x.value + (((random & 0x7f) - 64) << 16);
            random = NEXT_RANDOM2();
            model->position.components.y.value =
                (uint32_t)self->position.components.y.value - (((random & 0x1f) + 256) << 16);
            random = NEXT_RANDOM2();
            trainZ = self->position.components.z.value;
            zSpread = (random & 0x7f) - 64;
            model->spawn.settings.spawnSetting = 0;
            model->spawn.settings.spawnSetting2 = 0;
            model->spawn.values.spawnValue2 = 30;
            model->position.components.z.value = (uint32_t)trainZ + (zSpread << 16);
        }
    }
    if (self->velocity.z < 0) {
        self->velocity.z += 4;
    } else {
        self->velocity.z = 0;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800F7CC0 */
void CalincaTrain_CalincaTundra_CruiseUntilSignalClears(Model *self)
{
    uint8_t choice;
    signed char count;
    CalincaTrainData *data = CALINCA_TRAIN_DATA(self);
    if (ReadAreaSignal(data->signal, 0) == 0) {
        if ((signed char)self->spawn.settings.spawnSetting2 == 3) {
            self->step = 2;
            self->spawn.settings.spawnSetting2++;
            *(uint16_t *)&self->spawn.values.spawnValue2 = 2048;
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
            data->timer = g_calincaTrainLapEndPauseTimes[choice];
        } else {
            self->step = 2;
            count = ++self->spawn.settings.spawnSetting2;
            self->spawn.values.spawnValue2 = 6400 - (count << 10);
            if ((signed char)self->spawn.settings.spawnSetting2 == 1) {
                PlayVoiceClip(0x803a);
            }
        }
    }
    if (self->velocity.z > -640) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = -640;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

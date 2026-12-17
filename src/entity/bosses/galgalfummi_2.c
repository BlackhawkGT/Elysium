#include "flag_names.h"
#include "galgalfummi.h"
#include "random.h"
#include "galgalfummi_step_calls.h"
#include "entity.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "game_globals.h"
#include "struct_copies.h"
#include "entity_allocators.h"

/* 0x800F4ED8 */
void SpawnDustPuffAtRotatedOffset(Actor *self, uint8_t variant, int heading, short *relativePoint)
{
    Unit *unit;
    LongVector rotated;
    EntityRotation rotation;
    unit = CreateCommonUnit();
    if (unit != 0) {
        rotation.pitch = 0;
        rotation.heading = (short)heading;
        rotation.roll = 0;
        rotated = RotateVectorYXZ(&rotation, (int)relativePoint[0] << 4, (int)relativePoint[1] << 4,
                                  (int)relativePoint[2] << 4);
        unit->flags = 3;
        unit->type = 3;
        unit->variant = variant;
        unit->spawnFlags |= 2;
        unit->spawn.values.spawnValue = (uint16_t)heading;
        unit->position.x = (short)(rotated.x >> 16) + self->position.components.x.parts.units;
        unit->position.y = (uint16_t)GetEntityFloorHeight((EntityBody *)self);
        unit->position.z = (short)(rotated.z >> 16) + self->position.components.z.parts.units;
    }
}

/* 0x800F44D4 */
void Galgalfummi_ExplodeAndDie(Actor *self)
{
    GalgalfummiData *data = (GalgalfummiData *)&self->data;
    uint32_t random;
    switch (self->phase) {
        case 0:
            data->timer = 130;
            data->stepCount = 45;
            self->animation = 12;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            break;
        case 1:
            data->stepCount--;
            if (data->stepCount == 0) {
                *(signed char *)&self->spawn.settings.spawnSetting += 1;
                if (*(signed char *)&self->spawn.settings.spawnSetting > 31) {
                    self->spawn.settings.spawnSetting = 31;
                }
                if (data->timer > 30) {
                    random = NEXT_RANDOM2();
                    data->stepCount = ((uint16_t)random & 7) + 6;
                } else {
                    data->stepCount = 4;
                }
                Galgalfummi_SpawnExplosionRandomly(self);
            }
            data->timer--;
            if (data->timer == 0) {
                Galgalfummi_SpawnExplosion(self);
                data->spawner->spawn.settings.spawnSetting |= GALGALFUMMI_ARENA_BOSS_DEFEATED;
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
    }
}

#include "kalmare.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "entity_allocators.h"

/* 0x800EDCC8 */
void Kalmare_Explode(Actor *self, KalmareData *data)
{
    Model *explosion;
    int spawnFlag;
    switch (self->phase) {
        case 0:
            DropPickups(&self->position.coordinates, g_entityStats[self->type][self->variant].dropTable);
            spawnFlag = 2;
            break;
        case 1:
            spawnFlag = 2;
            break;
        case 2:
            spawnFlag = 1;
            break;
        default:
            RemoveActor(self);
            return;
    }
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->spawnFlags |= spawnFlag;
        explosion->variant = 0;
        explosion->position = self->position;
        explosion->spawn.values.spawnValue = 256;
        explosion->spawn.values.spawnValue2 = 8;
    }
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->spawnFlags |= spawnFlag;
        explosion->type = 7;
        explosion->variant = 1;
        explosion->position = self->position;
        explosion->spawn.values.spawnValue = 512;
        explosion->spawn.values.spawnValue2 = 16;
    }
    RemoveActor(self);
}

/* 0x800EE650 */
void Kalmare_HoverAboveFloor(Actor *self, KalmareData *state)
{
    int height;
    int wave;
    int gap;
    state->hoverAngle = (state->hoverAngle + 1U) & 0x3f;
    height = GetEntityFloorHeight((EntityBody *)self);
    wave = (int32_t)((uint32_t)(int32_t)g_cosTable64[state->hoverAngle] << 7) >> 12;
    height = (uint32_t)height + (uint32_t)wave - 224U;
    gap = (uint32_t)height - (uint32_t)self->position.components.y.parts.units;
    if (gap < 0 ? (int)(0U - (uint32_t)gap) > 16 : gap > 16) {
        if (gap > 0) {
            self->position.components.y.value += 0x100000;
        } else {
            self->position.components.y.value -= 0x100000;
        }
    } else {
        self->position.components.y.value = (uint32_t)height << 16;
    }
    MoveEntityWithMapCollision((EntityBody *)self);
}

#include "entity.h"
#include "game_functions.h"

/* 0x800F4FB4 */
void SpawnSmallEntity18Variant2C(void)
{
    SmallEntity *self = CreateSmallEntity();
    if (self != 0) {
        self->flags = 1;
        self->type = 0x18;
        self->variant = 0x2c;
        self->spawn.values.spawnValue = 0x80;
        self->spawnFlags |= 4;
    }
}

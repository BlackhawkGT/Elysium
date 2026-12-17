#include "entity.h"
#include "game_globals.h"

/* 0x80104190 */
void Otomarn_Emerge(Model *self)
{
    if (--self->spawn.values.spawnValue == 0) {
        self->state = 2;
        self->velocity.z = g_otomarnSpeeds[self->variant];
        self->spawn.values.spawnValue = (uint16_t)self->variant * 16 + 60;
        return;
    }
    self->scale.y = (60 - self->spawn.values.spawnValue) * 512 / 60;
    self->position.components.y.parts.units =
        64 - (self->variant + 1) * ((60 - self->spawn.values.spawnValue) << 5) / 60;
}

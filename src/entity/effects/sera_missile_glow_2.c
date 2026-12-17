#include "entity.h"
#include "game_functions.h"
#include "sera_missile_glow_callbacks.h"
#include "sera_missile_glow_work.h"

/* 0x800ED4A4 */
void SeraMissileGlow_UpdateGlow(Model *self, SeraMissileGlowWork *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    if ((signed char)data->owner->flags != 0) {
        if (self->variant < 2) {
            SeraMissileGlow_DrawParticles(self, data);
        } else {
            SeraMissileGlow_DrawRays(self, data);
        }
    } else {
        RemoveModel(self);
    }
}

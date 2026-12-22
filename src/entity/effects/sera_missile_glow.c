#include "entity.h"
#include "game_functions.h"
#include "random.h"
#include "sera_missile_glow_callbacks.h"
#include "sera_missile_glow_work.h"

/* 0x800ED290 */
void SeraMissileGlow_InitGlowParticles(Model *self, SeraMissileGlowWork *data)
{
    uint32_t i;
    data->owner = self->spawn.owner;
    data->timeLeft = 31;
    data->particleSetting = 1;
    if (self->variant < 2) {
        for (i = 0; i < 24; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
            data->lifetimes[i] = (NEXT_RANDOM2() & 0xf) + 16;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 32;
            data->sizes[i] = (NEXT_RANDOM2() & 0x3f) + 32;
        }
        SeraMissileGlow_DrawParticles(self, data);
        self->state++;
        return;
    }
    for (i = 0; i < 24; i++) {
        data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
        data->lifetimes[i] = (NEXT_RANDOM2() & 0xf) + 16;
        data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 32;
        data->sizes[i] = (NEXT_RANDOM2() & 0x7f) - 64;
    }
    SeraMissileGlow_DrawRays(self, data);
    self->state++;
}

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

extern SeraMissileGlowFunc g_seraMissileGlowStates[];

/* 0x800ED254 */
void UpdateSeraMissileGlow(Model *self)
{
    g_seraMissileGlowStates[self->state](self, (SeraMissileGlowWork *)&self->rotation);
}

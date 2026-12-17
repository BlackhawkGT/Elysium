#include "electric_ball_states.h"
#include "game_functions.h"
#include "random.h"
#include "scene_entity_functions.h"
#include "sera_particle_work.h"
#include "struct_copies.h"

/* 0x800EC380 */
void ElectricBall_InitGlow(Model *self, SeraParticleWork *data)
{
    uint32_t i;
    data->owner = self->spawn.owner;
    data->timeLeft = 31;
    data->particleSetting = 1;
    if (self->variant == 0) {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 64;
            data->lengths[i] = (NEXT_RANDOM2() & 0x3f) + 16;
        }
        DrawElectricBallGlow(self, data);
    } else {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & 0xfff;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 32;
            data->lengths[i] = (NEXT_RANDOM2() & 0x7f) - 64;
        }
        DrawElectricBallGlowPolys(self, data);
    }
    self->state++;
}

/* 0x800EC544 */
void ElectricBall_GlowThenArc(Model *self, SeraParticleWork *data)
{
    PaddedShortVector midpoint;
    uint32_t i;
    uint32_t random;
    if (data->owner->subPhase == 0) {
        RemoveModel(self);
        return;
    }
    --data->timeLeft;
    if (data->timeLeft != 0) {
        if (self->variant == 0)
            DrawElectricBallGlow(self, data);
        else
            DrawElectricBallGlowPolys(self, data);
        return;
    }
    if (self->variant == 0) {
        midpoint = GetElectricBallPartsMidpoint(self, data);
        self->position.components.x.value = midpoint.x << 16;
        self->position.components.y.value = midpoint.y << 16;
        self->position.components.z.value = midpoint.z << 16;
        for (i = 0; i < 32; i++) {
            random = NEXT_RANDOM2();
            data->angles[i] = ((i << 7) + (random & 0x7f)) & 0xfff;
            random = NEXT_RANDOM2();
            data->radii[i] = (random & 0x7f) + 32;
            random = NEXT_RANDOM2();
            data->lengths[i] = (random & 0x7f) - 64;
        }
        data->timeLeft = 4;
        DrawElectricBallLines(self, data);
        ++self->state;
        return;
    }
    RemoveModel(self);
}

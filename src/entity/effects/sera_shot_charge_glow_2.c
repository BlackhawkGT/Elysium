#include "game_functions.h"
#include "entity.h"
#include "effect_functions.h"
#include "scalar_types.h"

extern SeraParticleFunc g_seraShotChargeGlowStates[];

/* 0x800ED770 */
void UpdateSeraShotChargeGlow(Model *self)
{
    g_seraShotChargeGlowStates[self->state](self, (SeraParticleWork *)&self->rotation);
}

#include "sera_beam_charge.h"
#include "sera_light_trail_work.h"
#include "game_functions.h"
#include "entity.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "random.h"
#include "sine_cosine_table.h"
#include "gpu_primitives.h"
#include "libgpu.h"

/* 0x800EDB44 */
void UpdateSeraBeamCharge(Model *self)
{
    g_seraBeamChargeStates[self->state](self, &((SeraBeamChargeModel *)self)->charge.particles);
}

/* 0x8010124C */
SeraParticleFunc g_seraBeamChargeStates[5] = {
    SeraBeamCharge_Init,    SeraBeamCharge_GatherSparks, SeraBeamCharge_GrowGlow, SeraBeamCharge_FlickerUntilFired,
    SeraBeamCharge_FadeOut,
};

extern void (*g_seraLightTrailStates[])(Model *self, SeraLightTrailWork *trail);

/* 0x800EE7F0 */
void UpdateSeraLightTrail(Model *self)
{
    g_seraLightTrailStates[self->state](self, (SeraLightTrailWork *)&self->rotation);
}

#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "units.h"
#include "sound_names.h"

/* 0x800FA930 */
void EnergyBallBurst_Init(Unit *self, EnergyBallBurstData *data)
{
    uint32_t seed;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->red = 127;
    data->green = 127;
    data->blue = 127;
    if (!self->variant) {
        PlaySoundAtShortPosition(SOUND_ENERGY_BURST, &self->position.x);
        seed = NEXT_RANDOM_SEED2(g_randomSeed);
        data->timer = 8;
        g_randomSeed = seed;
        data->angle = seed & 0x3f;
        DrawTundraQuadPair(self, data);
        self->state = 1;
        return;
    }
    data->timer = 6;
    DrawColoredFadeQuads(self, data);
    self->state = 2;
}

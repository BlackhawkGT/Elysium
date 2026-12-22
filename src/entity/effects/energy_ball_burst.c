#include "common_entity_dispatchers.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "state_tables.h"
#include "units.h"

extern EnergyBallBurstFunc g_energyBallBurstStates[];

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

/* 0x800FA8F4 */
void UpdateEnergyBallBurst(Unit *self)
{
    g_energyBallBurstStates[self->state](self, ENERGY_BALL_BURST_DATA(self));
}

/* 0x800FA9F8 */
void EnergyBallBurst_DrawBurst(Unit *self, EnergyBallBurstData *data)
{
    --data->timer;
    if (data->timer != 0) {
        DrawTundraQuadPair(self, data);
        return;
    }
    RemoveUnit(self);
}

/* 0x800FAA44 */
void EnergyBallBurst_DrawFade(Unit *self, EnergyBallBurstData *data)
{
    --data->timer;
    if (data->timer != 0) {
        DrawColoredFadeQuads(self, data);
        return;
    }
    RemoveUnit(self);
}

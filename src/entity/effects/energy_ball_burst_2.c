#include "common_entity_dispatchers.h"
#include "entity.h"
#include "scalar_types.h"
#include "units.h"
#include "game_functions.h"

extern EnergyBallBurstFunc g_energyBallBurstStates[];

/* 0x800FA8F4 */
void UpdateEnergyBallBurst(Unit *self)
{
    g_energyBallBurstStates[self->state](self, ENERGY_BALL_BURST_DATA(self));
}

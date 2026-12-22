#include "state_tables.h"
#include "units.h"

void EnergyBallBurst_Init(Unit *self, EnergyBallBurstData *data);
void EnergyBallBurst_DrawBurst(Unit *self, EnergyBallBurstData *data);
void EnergyBallBurst_DrawFade(Unit *self, EnergyBallBurstData *data);

/* 0x800FDB70 in DAT/ST0E01T.BIN */
EnergyBallBurstFunc g_energyBallBurstStates[] = {
    EnergyBallBurst_Init,
    EnergyBallBurst_DrawBurst,
    EnergyBallBurst_DrawFade,
};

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_energy_ball_burst_2_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST0ET.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST1001T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST10T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST12T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST13T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST22T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST27T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST3302T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST33T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST34T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST37T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST38T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST44T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {"DAT/ST50T.BIN", (void *)&g_energyBallBurstStates, sizeof(g_energyBallBurstStates)},
    {0},
};

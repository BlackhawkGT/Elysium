#include "entity_pool_updates.h"
#include "race_hourglass_states.h"
#include "state_tables.h"

void RaceHourglass_Init(Model *self);
void RaceHourglass_ShrinkOverPlayer(Model *self);

/* 0x800E9B24 in DAT/ST59T.BIN */
ModelFunc g_raceHourglassStates[] = {
    RaceHourglass_Init,
    RaceHourglass_FloatUntilTouched,
    RaceHourglass_ShrinkOverPlayer,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_pickups_race_hourglass_2_data[] = {
    {"DAT/ST59T.BIN", (void *)&g_raceHourglassStates, sizeof(g_raceHourglassStates)},
    {"DAT/ST5AT.BIN", (void *)&g_raceHourglassStates, sizeof(g_raceHourglassStates)},
    {"DAT/ST5BT.BIN", (void *)&g_raceHourglassStates, sizeof(g_raceHourglassStates)},
    {0},
};

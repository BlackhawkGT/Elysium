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

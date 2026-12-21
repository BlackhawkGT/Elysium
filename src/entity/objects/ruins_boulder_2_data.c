#include "handler_tables.h"
#include "state_tables.h"

void RuinsBoulder_InitAndSpawnHorokko(Model *self);
void RuinsBoulder_WaitForFlag(Model *self);
void RuinsBoulder_Remove(Model *self);

/* 0x800FEAB0 in DAT/ST2DT.BIN */
ModelFunc g_ruinsBoulderStates[] = {
    RuinsBoulder_InitAndSpawnHorokko,
    RuinsBoulder_WaitForFlag,
    RuinsBoulder_Remove,
};

#include "area_door.h"
#include "scalar_types.h"
#include "stage_tables.h"

/* 0x800F16C0 in DAT/ST52T.BIN */
AreaDoor g_stage52NoDoors[1] = {
    { LIST_END },
};

/* 0x800F16E8 in DAT/ST52T.BIN */
AreaDoor *g_stage52AreaDoors[1] = { g_stage52NoDoors };

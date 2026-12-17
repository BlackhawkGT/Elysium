#include "scalar_types.h"
#include "state_tables.h"

/* 0x80101404 in DAT/ST41T.BIN */
int16_t g_crumblingFloorRespawnDelays[4] = {
    90,
    150,
    150,
    90,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_defense_area_crumbling_floor_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_crumblingFloorRespawnDelays, sizeof(g_crumblingFloorRespawnDelays)},
    {"DAT/ST42T.BIN", (void *)&g_crumblingFloorRespawnDelays, sizeof(g_crumblingFloorRespawnDelays)},
    {0},
};

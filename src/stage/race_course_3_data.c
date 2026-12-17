#include "scalar_types.h"
#include "state_tables.h"

/* 0x800E9C14 in DAT/ST59T.BIN */
uint8_t g_raceSpecialCellKinds[4][2] = {
    { 11, 18 },
    { 255, 255 },
    { 9, 16 },
    { 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_race_course_3_data[] = {
    {"DAT/ST59T.BIN", (void *)&g_raceSpecialCellKinds, sizeof(g_raceSpecialCellKinds)},
    {"DAT/ST5AT.BIN", (void *)&g_raceSpecialCellKinds, sizeof(g_raceSpecialCellKinds)},
    {"DAT/ST5BT.BIN", (void *)&g_raceSpecialCellKinds, sizeof(g_raceSpecialCellKinds)},
    {0},
};

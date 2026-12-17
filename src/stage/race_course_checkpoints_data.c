#include "scene_data.h"
#include "state_tables.h"

/* 0x800E9BB4 in DAT/ST59T.BIN */
RaceCheckpointBoundary g_raceCheckpoints[12] = {
    { 1, 0 }, { 2, -3072 }, { 3, 0 }, { 0, -3072 }, { 1, 0 }, { 2, -3072 },
    { 3, 0 }, { 0, -3072 }, { 1, 0 }, { 2, -2560 }, { 3, 0 }, { 0, -2560 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_race_course_checkpoints_data[] = {
    {"DAT/ST59T.BIN", (void *)&g_raceCheckpoints, sizeof(g_raceCheckpoints)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCheckpoints, sizeof(g_raceCheckpoints)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCheckpoints, sizeof(g_raceCheckpoints)},
    {0},
};

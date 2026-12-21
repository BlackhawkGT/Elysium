#include "scene_data.h"
#include "state_tables.h"

/* 0x800E9BB4 in DAT/ST59T.BIN */
RaceCheckpointBoundary g_raceCheckpoints[12] = {
    { 1, 0 }, { 2, -3072 }, { 3, 0 }, { 0, -3072 }, { 1, 0 }, { 2, -3072 },
    { 3, 0 }, { 0, -3072 }, { 1, 0 }, { 2, -2560 }, { 3, 0 }, { 0, -2560 },
};

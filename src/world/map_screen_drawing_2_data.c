#include "map_rooms.h"
#include "state_tables.h"

/* 0x800FE7F4 in DAT/ST40T.BIN */
MapScreenRoom g_elysiumMapCells[15] = {
    { 0, 0, 0, 0, 104, 151 }, { 0, 0, 0, 0, 0, 0 },     { 0, 0, 0, 0, 70, 185 },  { 0, 0, 0, 0, 70, 137 },
    { 0, 0, 0, 0, 70, 89 },   { 0, 0, 0, 0, 118, 89 },  { 0, 0, 0, 0, 166, 89 },  { 0, 0, 0, 0, 166, 137 },
    { 0, 0, 0, 0, 166, 185 }, { 0, 0, 0, 0, 118, 185 }, { 0, 0, 0, 0, 118, 233 }, { 0, 0, 0, 0, 22, 137 },
    { 0, 0, 0, 0, 118, 41 },  { 0, 0, 0, 0, 214, 137 }, { 0, 0, 1, 0, 127, 128 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_map_screen_drawing_2_data[] = {
    {"DAT/ST40T.BIN", (void *)&g_elysiumMapCells, sizeof(g_elysiumMapCells)},
    {"DAT/ST56T.BIN", (void *)&g_elysiumMapCells, sizeof(g_elysiumMapCells)},
    {0},
};

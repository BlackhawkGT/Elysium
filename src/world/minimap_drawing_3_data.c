#include "map_rooms.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FEFB8 */
uint16_t g_kitoCavernsRoomCells[14] = {
    628, 635, 639, 644, 649, 655, 659, 664, 671, 678, 684, 689, 694, 696,
};

/* 0x800FEFD4 */
MapScreenRoom g_kitoCavernsMapRooms[14] = {
    { 56, 56, 7, 7, -280, -88 }, { 58, 58, 5, 5, -200, -40 }, { 57, 57, 6, 6, -240, 32 }, { 57, 57, 6, 6, -160, -112 },
    { 57, 55, 6, 8, -128, 16 },  { 58, 57, 5, 6, -72, 112 },  { 58, 55, 5, 8, -24, 16 },  { 56, 56, 7, 7, 56, -40 },
    { 53, 58, 10, 5, 16, -120 }, { 57, 55, 6, 8, 144, -80 },  { 55, 58, 8, 5, 128, 40 },  { 56, 58, 7, 5, 232, 72 },
    { 59, 60, 4, 3, 304, 72 },   { 52, 56, 11, 7, -72, 104 },
};

/* 0x801017D8 in DAT/ST4ET.BIN */
uint16_t g_pokteCavernsRoomVisitStarts[14] = {
    568, 571, 578, 583, 587, 592, 597, 602, 612, 616, 618, 621, 626, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_minimap_drawing_3_data[] = {
    {"DAT/ST4ET.BIN", (void *)&g_pokteCavernsRoomVisitStarts, sizeof(g_pokteCavernsRoomVisitStarts)},
    {"DAT/ST4FT.BIN", (void *)&g_kitoCavernsMapRooms, sizeof(g_kitoCavernsMapRooms)},
    {"DAT/ST4FT.BIN", (void *)&g_kitoCavernsRoomCells, sizeof(g_kitoCavernsRoomCells)},
    {"DAT/ST51T.BIN", (void *)&g_pokteCavernsRoomVisitStarts, sizeof(g_pokteCavernsRoomVisitStarts)},
    {0},
};

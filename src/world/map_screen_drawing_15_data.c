#include "scalar_types.h"
#include "state_tables.h"
#include "map_rooms.h"

/* 0x800FCD78 */
extern MapItemMarker g_ninoRuinsNoMapMarkers[1];

/* 0x800FCD80 */
extern MapItemMarker g_ninoRuinsRoom9MapMarkers[2];

/* 0x800FCD90 */
extern MapItemMarker g_ninoRuinsRoom11MapMarkers[2];

/* 0x800FCDA0 */
extern MapItemMarker g_ninoRuinsRoom12MapMarkers[2];

/* 0x800FCDB0 */
extern MapItemMarker g_ninoRuinsRoom18MapMarkers[2];

/* 0x800FCDC0 */
extern MapItemMarker g_ninoRuinsRoom31MapMarkers[2];

/* 0x800FCDD0 */
extern MapItemMarker g_ninoRuinsRoom33MapMarkers[2];

/* 0x800FCDE0 */
extern MapItemMarker g_ninoRuinsRoom38MapMarkers[2];

/* 0x800FCDF0 */
extern MapItemMarker g_ninoRuinsRoom43MapMarkers[2];

/* 0x800FCE00 */
extern MapItemMarker g_ninoRuinsRoom45MapMarkers[2];

/* 0x800FCE10 */
extern MapItemMarker g_ninoRuinsRoom47MapMarkers[3];

/* 0x800FCE28 */
extern MapItemMarker *g_ninoRuinsMapMarkers[];

/* 0x800FAB14 in DAT/ST3501T.BIN */
uint16_t g_ninoRuinsRoomCells[50] = {
    753, 756, 758, 759, 761, 763, 770, 772, 775, 779, 786, 795, 799, 801, 803, 807, 809,
    815, 818, 820, 821, 823, 824, 833, 835, 838, 844, 849, 851, 854, 859, 861, 863, 870,
    874, 879, 880, 882, 885, 892, 893, 895, 901, 904, 906, 912, 914, 915, 933, 0,
};

/* 0x800FAB78 in DAT/ST3501T.BIN */
MapScreenRoom g_ninoRuinsMapRooms[49] = {
    { 60, 57, 3, 6, -192, -48 },  { 60, 60, 3, 3, -192, -104 }, { 60, 61, 3, 2, -48, 224 },
    { 60, 60, 3, 3, -112, 136 },  { 62, 53, 1, 10, -112, 48 },  { 56, 55, 7, 8, -112, -80 },
    { 60, 60, 3, 3, -192, -104 }, { 60, 57, 3, 6, -192, -48 },  { 58, 58, 5, 5, -176, 24 },
    { 56, 56, 7, 7, -96, 40 },    { 54, 55, 9, 8, -80, 144 },   { 58, 58, 5, 5, -176, 136 },
    { 60, 60, 3, 3, -224, 136 },  { 60, 60, 3, 3, -48, 216 },   { 58, 58, 5, 5, 16, 104 },
    { 60, 60, 3, 3, 48, 152 },    { 54, 58, 9, 5, 16, 24 },     { 60, 56, 3, 7, 64, -56 },
    { 60, 60, 3, 3, 64, -120 },   { 61, 60, 2, 3, 120, -16 },   { 60, 60, 3, 3, 48, 152 },
    { 62, 57, 1, 6, 48, 96 },     { 55, 54, 8, 9, 40, -8 },     { 60, 60, 3, 3, 112, -8 },
    { 60, 57, 3, 6, 48, -112 },   { 55, 57, 8, 6, 24, -192 },   { 56, 58, 7, 5, 128, -200 },
    { 59, 60, 4, 3, 200, -184 },  { 60, 57, 3, 6, 224, -128 },  { 57, 57, 6, 6, 184, -48 },
    { 60, 60, 3, 3, 224, 8 },     { 60, 60, 3, 3, 144, -104 },  { 57, 54, 6, 9, -40, -168 },
    { 58, 57, 5, 6, -48, -64 },   { 58, 56, 5, 7, -48, 24 },    { 60, 61, 3, 2, 144, 48 },
    { 60, 60, 3, 3, 224, 8 },     { 60, 57, 3, 6, 208, -48 },   { 56, 56, 7, 7, 144, -104 },
    { 62, 57, 1, 6, 144, -16 },   { 60, 60, 3, 3, 144, 40 },    { 56, 57, 7, 6, 48, -112 },
    { 60, 56, 3, 7, 64, -24 },    { 60, 58, 3, 5, 80, 56 },     { 52, 59, 11, 4, -80, -144 },
    { 60, 60, 3, 3, -176, -152 }, { 62, 59, 1, 4, -112, -96 },  { 52, 50, 11, 13, -112, 24 },
    { 60, 60, 3, 3, -112, 136 },
};

/* 0x801015A4 */
/* clang-format off */
uint8_t g_abandonedMineAreaFloors[36] = {
    0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2,
    /* The bytes after the 13 areas are leftovers. */
#if MML2_REGION_JP
    0, 254, 158,
#else
    109, 111, 118,
#endif
    3, 0, 32, 2, 96, 1, 0, 0, 0, 0, 0, 50, 175, 18, 255, 255, 80, 0, 144, 2,
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_map_screen_drawing_15_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_abandonedMineAreaFloors, sizeof(g_abandonedMineAreaFloors)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsMapRooms, sizeof(g_ninoRuinsMapRooms)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoomCells, sizeof(g_ninoRuinsRoomCells)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsMapRooms, sizeof(g_ninoRuinsMapRooms)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoomCells, sizeof(g_ninoRuinsRoomCells)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsMapRooms, sizeof(g_ninoRuinsMapRooms)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoomCells, sizeof(g_ninoRuinsRoomCells)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsMapRooms, sizeof(g_ninoRuinsMapRooms)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoomCells, sizeof(g_ninoRuinsRoomCells)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsMapRooms, sizeof(g_ninoRuinsMapRooms)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoomCells, sizeof(g_ninoRuinsRoomCells)},
    {0},
};

#include "game_globals.h"
#include "map_rooms.h"
#include "minimap_tiles.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80108F94 in DAT/ST1F01T.BIN */
uint32_t g_calbaniaIslandMinimapPages[4] = {
    25,
    24,
    24,
    25,
};

/* 0x800E9E48 in DAT/ST59T.BIN */
MinimapLayout g_stage59To5BMinimaps[3] = {
    { 0, 8, 40, 53 },
    { 0, 20, 44, 45 },
    { 0, 24, 46, 45 },
};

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

/* 0x800F4DE0 in DAT/ST08T.BIN */
MapScreenRoom g_calincaMapRooms[18] = {
    { 0, 0, 0, 0, 48, 183 }, { 0, 0, 0, 0, 116, 176 }, { 0, 0, 0, 0, 138, 176 }, { 0, 0, 1, 0, 248, 142 },
    { 0, 0, 0, 0, 19, 151 }, { 0, 0, 1, 0, 37, 134 },  { 0, 0, 0, 0, 16, 121 },  { 0, 0, 1, 0, 32, 108 },
    { 0, 0, 1, 0, 32, 106 }, { 0, 0, 1, 0, 27, 108 },  { 0, 0, 0, 0, 16, 89 },   { 0, 0, 1, 0, 34, 56 },
    { 0, 0, 1, 0, 37, 107 }, { 0, 0, 1, 0, 27, 97 },   { 0, 0, 1, 0, 41, 95 },   { 0, 0, 1, 0, 39, 101 },
    { 0, 0, 1, 0, 38, 99 },  { 0, 0, 1, 0, 41, 99 },
};

/* 0x80103F40 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsRoom0MapMarkers[2] = {
    { 0x290, 0, 0, -4352 },
    { MAP_MARKERS_END },
};

/* 0x80103F38 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsNoMapMarkers[1] = {
    { MAP_MARKERS_END },
};

/* 0x80103F50 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsRoom4MapMarkers[2] = {
    { 0x291, 0, -1536, 0 },
    { MAP_MARKERS_END },
};

/* 0x80103F60 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsRoom6MapMarkers[2] = {
    { 0x292, 0, 2304, -512 },
    { MAP_MARKERS_END },
};

/* 0x80103F70 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsRoom7MapMarkers[2] = {
    { 0x3EF, 0, -768, -672 },
    { MAP_MARKERS_END },
};

/* 0x80103F80 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsRoom16MapMarkers[2] = {
    { 0x293, 0, -1152, 0 },
    { MAP_MARKERS_END },
};

/* 0x80103F90 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsRoom18MapMarkers[2] = {
    { 0x3F0, 0, 1024, 0 },
    { MAP_MARKERS_END },
};

/* 0x80103FA0 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsRoom20MapMarkers[2] = {
    { 0x294, 0, 0, 768 },
    { MAP_MARKERS_END },
};

/* 0x80103FB0 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsRoom23MapMarkers[2] = {
    { 0x295, 0, 0, 1024 },
    { MAP_MARKERS_END },
};

/* 0x80103FC0 in DAT/ST2FT.BIN */
MapItemMarker g_calincaRuinsRoom25MapMarkers[2] = {
    { 0x296, 0, 0, -1024 },
    { MAP_MARKERS_END },
};

/* 0x80103FD0 in DAT/ST2FT.BIN */
/* 0x800FF06C in DAT/ST2DT.BIN */
MapItemMarker *g_calincaRuinsMapMarkers[30] = {
    g_calincaRuinsRoom0MapMarkers,  g_calincaRuinsNoMapMarkers,     g_calincaRuinsNoMapMarkers,
    g_calincaRuinsNoMapMarkers,     g_calincaRuinsRoom4MapMarkers,  g_calincaRuinsNoMapMarkers,
    g_calincaRuinsRoom6MapMarkers,  g_calincaRuinsRoom7MapMarkers,  g_calincaRuinsNoMapMarkers,
    g_calincaRuinsNoMapMarkers,     g_calincaRuinsNoMapMarkers,     g_calincaRuinsNoMapMarkers,
    g_calincaRuinsNoMapMarkers,     g_calincaRuinsNoMapMarkers,     g_calincaRuinsNoMapMarkers,
    g_calincaRuinsNoMapMarkers,     g_calincaRuinsRoom16MapMarkers, g_calincaRuinsNoMapMarkers,
    g_calincaRuinsRoom18MapMarkers, g_calincaRuinsNoMapMarkers,     g_calincaRuinsRoom20MapMarkers,
    g_calincaRuinsNoMapMarkers,     g_calincaRuinsNoMapMarkers,     g_calincaRuinsRoom23MapMarkers,
    g_calincaRuinsNoMapMarkers,     g_calincaRuinsRoom25MapMarkers, g_calincaRuinsNoMapMarkers,
    g_calincaRuinsNoMapMarkers,     g_calincaRuinsNoMapMarkers,     g_calincaRuinsNoMapMarkers,
};

/* 0x800FEE88 in DAT/ST2DT.BIN */
uint16_t g_calincaRuinsRoomVisitStarts[30] = {
    299, 306, 309, 314, 316, 318, 320, 327, 329, 331, 333, 337, 342, 344, 350,
    352, 357, 359, 366, 368, 370, 372, 374, 385, 387, 389, 391, 393, 434, 442,
};

/* 0x800FEEC4 in DAT/ST2DT.BIN */
MapScreenRoom g_calincaRuinsMapRooms[30] = {
    { 58, 53, 5, 10, -216, -152 }, { 56, 60, 7, 3, -136, -112 }, { 57, 57, 6, 6, -64, -56 },
    { 60, 60, 3, 3, -8, -48 },     { 59, 60, 4, 3, -128, -48 },  { 60, 59, 3, 4, -40, -120 },
    { 58, 53, 5, 10, -56, 56 },    { 60, 59, 3, 4, -88, 152 },   { 60, 60, 3, 3, -88, 192 },
    { 60, 60, 3, 3, -88, 192 },    { 58, 58, 5, 5, -120, 144 },  { 59, 53, 4, 10, -128, 40 },
    { 60, 59, 3, 4, -120, -56 },   { 55, 57, 8, 6, -96, -120 },  { 60, 60, 3, 3, -24, -128 },
    { 55, 58, 8, 5, -16, -176 },   { 60, 59, 3, 4, 40, -120 },   { 55, 56, 8, 7, -16, -48 },
    { 60, 60, 3, 3, -8, -64 },     { 60, 60, 3, 3, -168, -144 }, { 60, 60, 3, 3, -104, -128 },
    { 60, 60, 3, 3, -168, -144 },  { 54, 54, 9, 9, -88, -144 },  { 60, 60, 3, 3, -88, -224 },
    { 60, 59, 3, 4, -88, -56 },    { 60, 60, 3, 3, -88, -16 },   { 60, 60, 3, 3, -8, -144 },
    { 44, 46, 19, 17, 120, -48 },  { 56, 54, 7, 9, 200, 144 },   { 60, 60, 3, 3, 200, 224 },
};

/* 0x800F4E70 in DAT/ST08T.BIN */
MapScreenRoom g_outdoorMinimapRooms[22] = {
    { 0, 0, 0, 0, 96, 142 },  { 0, 0, 0, 0, 108, 108 }, { 0, 0, 0, 0, 93, 113 },  { 0, 0, 0, 0, 160, 112 },
    { 0, 0, 0, 0, 91, 119 },  { 0, 0, 0, 0, 73, 183 },  { 0, 0, 0, 0, 160, 182 }, { 0, 0, 0, 0, 110, 130 },
    { 0, 0, 0, 0, 99, 127 },  { 0, 0, 0, 0, 106, 137 }, { 0, 0, 0, 0, 106, 137 }, { 0, 0, 0, 0, 108, 140 },
    { 0, 0, 0, 0, 120, 134 }, { 0, 0, 0, 0, 38, 144 },  { 0, 0, 0, 0, 110, 125 }, { 0, 0, 0, 0, 128, 170 },
    { 0, 0, 0, 0, 100, 61 },  { 0, 0, 0, 0, 42, 110 },  { 0, 0, 0, 0, 163, 150 }, { 0, 0, 0, 0, 100, 138 },
    { 0, 0, 0, 0, 103, 93 },  { 0, 0, 0, 0, 84, 203 },
};

/* 0x800F4F20 in DAT/ST08T.BIN */
uint32_t g_outdoorMinimapCluts[22] = {
    0x1D7DC0, 0xC7DC0,  0x1D7DC0, 0xC7DC0,  0xC7DC0,  0xC7DC0,  0xC7DC0,  0xC7DC0,  0x97FC8,  0x1C7DC0, 0x1D7DC1,
    0x1C7DC0, 0x1D7DC1, 0x1C7DC0, 0x1C7DC0, 0x1C7DC0, 0x1C7DC0, 0x1B7DC0, 0x1B7DC0, 0x1C7DC1, 0x1D7DC2, 0x1D7DC2,
};

/* 0x800FB870 in DAT/ST26T.BIN */
uint16_t g_saulKadaRuinsRoomVisitStarts[30] = {
    104, 108, 122, 124, 127, 129, 145, 146, 178, 180, 182, 188, 190, 192, 196,
    198, 205, 248, 250, 251, 261, 265, 268, 282, 283, 288, 292, 294, 297, 0,
};

/* 0x800FB8AC in DAT/ST26T.BIN */
MapScreenRoom g_saulKadaRuinsMapRooms[29] = {
    { 60, 54, 3, 9, -136, 160 },  { 47, 56, 16, 7, 0, 176 },     { 60, 58, 3, 5, 104, 176 },
    { 60, 57, 3, 6, 120, 248 },   { 60, 60, 3, 3, 120, 304 },    { 45, 56, 18, 7, -16, 176 },
    { 58, 62, 5, 1, -120, 224 },  { 47, 47, 16, 16, -16, 40 },   { 60, 60, 3, 3, -88, 112 },
    { 56, 61, 7, 2, 120, 280 },   { 56, 57, 7, 6, 216, 264 },    { 60, 58, 3, 5, 216, 192 },
    { 59, 59, 4, 4, 288, 280 },   { 58, 57, 5, 6, 312, 344 },    { 60, 60, 3, 3, 312, 400 },
    { 56, 55, 7, 8, 136, 344 },   { 44, 45, 19, 18, -152, -40 }, { 60, 60, 3, 3, -56, -192 },
    { 62, 58, 1, 5, -232, -192 }, { 55, 53, 8, 10, -240, -296 }, { 59, 55, 4, 8, -304, -344 },
    { 57, 59, 6, 4, -240, -392 }, { 52, 53, 11, 10, -8, 232 },   { 58, 62, 5, 1, -120, 272 },
    { 56, 58, 7, 5, -200, 272 },  { 58, 58, 5, 5, -280, 272 },   { 60, 60, 3, 3, -280, 320 },
    { 59, 58, 4, 5, -320, 208 },  { 60, 60, 3, 3, -328, 160 },
};

/* 0x80107454 */
extern MapItemMarker g_mandaRuinsNoMapMarkers[1];

/* 0x8010745C */
extern MapItemMarker g_mandaRuinsRoom5MapMarkers[2];

/* 0x8010746C */
extern MapItemMarker g_mandaRuinsRoom9MapMarkers[3];

/* 0x80107484 */
extern MapItemMarker g_mandaRuinsRoom13MapMarkers[4];

/* 0x801074A4 */
extern MapItemMarker g_mandaRuinsRoom14MapMarkers[3];

/* 0x801074BC */
extern MapItemMarker g_mandaRuinsRoom16MapMarkers[2];

/* 0x801074CC */
extern MapItemMarker g_mandaRuinsRoom19MapMarkers[3];

/* 0x801074E4 */
extern MapItemMarker *g_mandaRuinsMapMarkers[];

/* 0x80108A60 in DAT/ST12T.BIN */
uint16_t g_mandaRuinsRoomVisitStarts[22] = {
    0, 7, 20, 29, 31, 39, 41, 49, 51, 56, 58, 61, 65, 70, 72, 75, 77, 80, 90, 93, 96, 100,
};

/* 0x80108A8C in DAT/ST12T.BIN */
MapScreenRoom g_mandaRuinsMapRooms[22] = {
    { 56, 56, 7, 7, 0, 0 },      { 55, 50, 8, 13, -104, 80 }, { 54, 55, 9, 8, 64, -104 },   { 60, 58, 3, 5, 128, -96 },
    { 56, 54, 7, 9, 96, 0 },     { 60, 59, 3, 4, 128, 88 },   { 57, 53, 6, 10, -120, 104 }, { 59, 59, 4, 4, -72, 88 },
    { 54, 59, 9, 4, 16, 104 },   { 60, 60, 3, 3, 16, 144 },   { 58, 59, 5, 4, 112, 88 },    { 57, 58, 6, 5, 88, 32 },
    { 58, 56, 5, 7, -80, -48 },  { 60, 60, 3, 3, -128, -48 }, { 57, 60, 6, 3, -8, -96 },    { 58, 60, 5, 3, 64, -96 },
    { 57, 60, 6, 3, 136, -112 }, { 52, 56, 11, 7, 96, -80 },  { 57, 60, 6, 3, -24, -96 },   { 57, 59, 6, 4, -104, -88 },
    { 57, 58, 6, 5, -88, -32 },  { 57, 58, 6, 5, -8, 0 },
};

/* 0x80101520 */
uint16_t g_abandonedMineRoomVisitStarts[14] = {
    444, 455, 462, 467, 474, 480, 497, 499, 501, 503, 505, 507, 509, 0,
};

/* 0x8010153C */
MapScreenRoom g_abandonedMineMapRooms[13] = {
    { 52, 55, 11, 8, -120, 88 }, { 52, 58, 11, 5, -8, 0 },  { 55, 58, 8, 5, 32, -64 }, { 50, 59, 13, 4, 56, -120 },
    { 59, 51, 4, 12, 176, -56 }, { 48, 54, 15, 9, -40, 0 }, { 60, 60, 3, 3, -8, 0 },   { 59, 60, 4, 3, -128, 64 },
    { 59, 60, 4, 3, -128, -64 }, { 60, 60, 3, 3, -168, 0 }, { 60, 60, 3, 3, -168, 0 }, { 58, 60, 5, 3, -120, 0 },
    { 55, 58, 8, 5, -32, 0 },
};

extern uint16_t g_commonMapRoomCells0[];
extern uint16_t g_commonMapRoomCells1[];
extern uint16_t g_commonMapRoomCells2[];

/* 0x800F083C in DAT/ST4AT.BIN, ST4DT.BIN, ST50T.BIN and ST55T.BIN */
uint16_t *g_commonMapRoomCells[3] = {
    g_commonMapRoomCells0,
    g_commonMapRoomCells1,
    g_commonMapRoomCells2,
};

/* 0x800F0834 in DAT/ST4AT.BIN */
uint16_t g_commonMapFirstCells[4] = {
    514,
    535,
    706,
    0,
};

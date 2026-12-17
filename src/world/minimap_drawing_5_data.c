#include "game_globals.h"
#include "map_rooms.h"
#include "scalar_types.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_minimap_drawing_5_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsMapMarkers, sizeof(g_calincaRuinsMapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsMapRooms, sizeof(g_calincaRuinsMapRooms)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsNoMapMarkers, sizeof(g_calincaRuinsNoMapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoom0MapMarkers, sizeof(g_calincaRuinsRoom0MapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoom16MapMarkers, sizeof(g_calincaRuinsRoom16MapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoom18MapMarkers, sizeof(g_calincaRuinsRoom18MapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoom20MapMarkers, sizeof(g_calincaRuinsRoom20MapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoom23MapMarkers, sizeof(g_calincaRuinsRoom23MapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoom25MapMarkers, sizeof(g_calincaRuinsRoom25MapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoom4MapMarkers, sizeof(g_calincaRuinsRoom4MapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoom6MapMarkers, sizeof(g_calincaRuinsRoom6MapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoom7MapMarkers, sizeof(g_calincaRuinsRoom7MapMarkers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsRoomVisitStarts, sizeof(g_calincaRuinsRoomVisitStarts)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsMapMarkers, sizeof(g_calincaRuinsMapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsMapRooms, sizeof(g_calincaRuinsMapRooms)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsNoMapMarkers, sizeof(g_calincaRuinsNoMapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoom0MapMarkers, sizeof(g_calincaRuinsRoom0MapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoom16MapMarkers, sizeof(g_calincaRuinsRoom16MapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoom18MapMarkers, sizeof(g_calincaRuinsRoom18MapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoom20MapMarkers, sizeof(g_calincaRuinsRoom20MapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoom23MapMarkers, sizeof(g_calincaRuinsRoom23MapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoom25MapMarkers, sizeof(g_calincaRuinsRoom25MapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoom4MapMarkers, sizeof(g_calincaRuinsRoom4MapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoom6MapMarkers, sizeof(g_calincaRuinsRoom6MapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoom7MapMarkers, sizeof(g_calincaRuinsRoom7MapMarkers)},
    {"DAT/ST2ET.BIN", (void *)&g_calincaRuinsRoomVisitStarts, sizeof(g_calincaRuinsRoomVisitStarts)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsMapMarkers, sizeof(g_calincaRuinsMapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsMapRooms, sizeof(g_calincaRuinsMapRooms)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsNoMapMarkers, sizeof(g_calincaRuinsNoMapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoom0MapMarkers, sizeof(g_calincaRuinsRoom0MapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoom16MapMarkers, sizeof(g_calincaRuinsRoom16MapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoom18MapMarkers, sizeof(g_calincaRuinsRoom18MapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoom20MapMarkers, sizeof(g_calincaRuinsRoom20MapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoom23MapMarkers, sizeof(g_calincaRuinsRoom23MapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoom25MapMarkers, sizeof(g_calincaRuinsRoom25MapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoom4MapMarkers, sizeof(g_calincaRuinsRoom4MapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoom6MapMarkers, sizeof(g_calincaRuinsRoom6MapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoom7MapMarkers, sizeof(g_calincaRuinsRoom7MapMarkers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsRoomVisitStarts, sizeof(g_calincaRuinsRoomVisitStarts)},
    {0},
};

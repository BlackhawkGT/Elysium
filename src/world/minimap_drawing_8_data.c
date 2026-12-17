#include "scalar_types.h"
#include "state_tables.h"
#include "map_rooms.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_minimap_drawing_8_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsMapRooms, sizeof(g_mandaRuinsMapRooms)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsRoomVisitStarts, sizeof(g_mandaRuinsRoomVisitStarts)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsMapRooms, sizeof(g_mandaRuinsMapRooms)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsRoomVisitStarts, sizeof(g_mandaRuinsRoomVisitStarts)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsMapRooms, sizeof(g_mandaRuinsMapRooms)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsRoomVisitStarts, sizeof(g_mandaRuinsRoomVisitStarts)},
    {0},
};

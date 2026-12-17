#include "map_rooms.h"
#include "nino_island_minimap.h"
#include "state_tables.h"

/* 0x8010583C in DAT/ST15T.BIN */
MapSpriteEntry g_ninoIslandMapSpritesA[17] = {
    { -64, -64, 0x80, 32 },   { -64, -32, 0x6060, 32 }, { -64, 0, 0x6060, 32 }, { -64, 32, 0x2080, 32 },
    { -32, -64, 0x6060, 32 }, { -32, -32, 0x6060, 32 }, { -32, 0, 0x6060, 32 }, { -32, 32, 0x6060, 32 },
    { 0, -64, 0x6060, 32 },   { 0, -32, 0x6060, 32 },   { 0, 0, 0x6060, 32 },   { 0, 32, 0x6060, 32 },
    { 32, -64, 0xA0, 32 },    { 32, -32, 0x6060, 32 },  { 32, 0, 0x6060, 32 },  { 32, 32, 0x20A0, 32 },
    { MAP_SPRITES_END },
};

/* 0x801058C4 in DAT/ST15T.BIN */
MapSpriteEntry g_ninoIslandMapSpritesB[9] = {
    { -64, -32, 0x40, 32 },  { -64, 0, 0x2040, 32 }, { -64, 32, 0x4040, 32 },
    { -32, 32, 0x4060, 32 }, { 32, -64, 0x60, 32 },  { 32, -32, 0x2060, 32 },
    { 32, 32, 0x6040, 32 },  { 48, 32, 0xF080, 16 }, { MAP_SPRITES_END },
};

/* 0x80105948 in DAT/ST15T.BIN */
NinoIslandMapRoom g_ninoIslandMapRooms[15] = {
    { 104, 0, 0, 0, 0 },   { -104, 0, 0, 0, 0 }, { 0, 104, 0, 0, 0 },  { 0, 0, 0, 0, 0 },   { 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0 },     { 0, 0, 0, 0, 0 },    { 0, 0, 0, 0, 0 },    { 26, -9, 0, 0, 1 }, { -27, 8, 0, 0, 1 },
    { -27, -10, 0, 0, 1 }, { 0, -27, 0, 0, 1 },  { 12, -27, 0, 0, 1 }, { -8, 27, 0, 0, 1 }, { 8, 27, 0, 0, 1 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_map_screen_drawing_5_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST15T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST15T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST16T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST16T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST16T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST17T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST17T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST17T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST18T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST18T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST18T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST19T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST19T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST19T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1A01T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1A01T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1A01T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1AT.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1AT.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1AT.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1B01T.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1B01T.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1B01T.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {"DAT/ST1BT.BIN", (void *)&g_ninoIslandMapRooms, sizeof(g_ninoIslandMapRooms)},
    {"DAT/ST1BT.BIN", (void *)&g_ninoIslandMapSpritesA, sizeof(g_ninoIslandMapSpritesA)},
    {"DAT/ST1BT.BIN", (void *)&g_ninoIslandMapSpritesB, sizeof(g_ninoIslandMapSpritesB)},
    {0},
};

#include "auto_nav.h"
#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800EACFC in DAT/ST0CT.BIN */
AutoNavMarker g_calincaIslandAutoNavExits[46] = {
    { 0x861F0008, 0, 0 },          { 0x6C200009, 512, -256 },    { 0x6A200009, 512, 256 },
    { 0xA168000D, 0, 0 },          { 0x3622010B, 0, 0 },         { 0x6C1B0009, 0, 992 },
    { 0x6B250009, -388, 0 },       { 0x3822000B, 0, -640 },      { 0x8080002D, 0, 768 },
    { 0x86250008, 584, 0 },        { 0x63290047, 0, -352 },      { 0x80800104, -1504, 16 },
    { 0x80800108, 1952, 1536 },    { 0x80800009, 0, 3328 },      { 0x8080000D, 1536, -2864 },
    { 0x80800008, 0, -8448 },      { 0x8080000A, -1088, -6400 }, { 0x8080010A, -1088, -4864 },
    { 0x8080020A, -3840, -5696 },  { 0x8080030A, -2496, -6912 }, { 0x8080040A, -3136, -6912 },
    { 0x8080000B, 0, 2832 },       { 0x8080000C, 1088, -5888 },  { 0x8080010C, -3136, -768 },
    { 0x8080020C, 2624, 256 },     { 0x80800047, 2560, -3008 },  { 0x8080010D, 6144, -6912 },
    { 0x80800009, -576, -256 },    { 0x80800009, 512, 288 },     { 0x80800009, 0, -7424 },
    { 0x8080010B, 0, 1184 },       { 0x80800009, 448, 0 },       { 0x80800009, -448, 0 },
    { 0x80800008, -11008, -3840 }, { 0x8080000E, 14592, -4864 }, { 0x8080000F, 13056, -2304 },
    { 0x80800009, -1792, 5888 },   { 0x8080010E, 3840, 5888 },   { 0x8080000D, -9472, -1280 },
    { 0x8080010E, 10496, 9984 },   { 0x8080010D, -11008, 2816 }, { 0x8080000E, -30976, -8448 },
    { 0x80800009, 0, -468 },       { 0x80800147, -384, -128 },   { 0x80800247, -384, -128 },
    { 0x63260047, 0, -352 },
};

/* 0x800EAE6C in DAT/ST0CT.BIN */
uint32_t g_calincaIslandAutoNavAreas[24] = {
    0x1000104, 0x101000A, 0x102010A, 0x103000F, 0x104002D, 0x105020A, 0x106000C, 0x207010B,
    0x1090108, 0x10A0247, 0x40B1008, 0xC0F1009, 0x11B130A, 0x11C140A, 0x21D100B, 0x11F110C,
    0x120120C, 0x321100D, 0x224110D, 0x226100E, 0x228110E, 0x32A1047, 0x12D1147, 0x780FFFF,
};

/* clang-format off */
/* 0x800F20CC */
EntitySpawn g_poktePlainsArea0Entities[13] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x02, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, 6760, -960, 5024, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 6288, -1, 5568, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 0, { 0, 4, 0, MESSAGE_POKTE_PLAINS_WE_WILL_GET_YOU }, -2048, -48, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 8, { 1, 4, 1, MESSAGE_POKTE_PLAINS_TRON_IS_BACK }, -3072, -48, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 2, { 2, 4, 2, MESSAGE_POKTE_PLAINS_GET_THROUGH_US }, -4096, -48, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 1, { 3, 16, 3, MESSAGE_POKTE_PLAINS_LOOKS_LIKE_A_RUIN }, 0, 0, -6640, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 4, { 1, 17, 1, MESSAGE_POKTE_PLAINS_WHERE_DID_EVERYONE_GO }, -2048, -48, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 57, 224, { 0, 240, 0, 255 }, 176, -624, -7424, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 57, 224, { 0, 240, 0, 255 }, 768, -752, -256, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x00, 0, 57, 32, { 4, 112, 4, MESSAGE_POKTE_PLAINS_POKTE_NICE_DAY }, 2560, -32, 5888, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x00, 0, 57, 32, { 5, 100, 5, MESSAGE_POKTE_PLAINS_POKTE_EXERCISE }, -4512, -21, -256, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x00, 0, 57, 48, { 6, 241, 7, MESSAGE_POKTE_PLAINS_POKTE_CUTE_BABY }, -1408, -1, 2176, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x02, 0x00, 0, 57, 16, { 7, 241, 6, MESSAGE_POKTE_PLAINS_POKTE_NICE_GUY }, -1408, 0, 2080, 2048 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_area_spawn_scripts_data[] = {
    {"DAT/ST0CT.BIN", (void *)&g_calincaIslandAutoNavAreas, sizeof(g_calincaIslandAutoNavAreas)},
    {"DAT/ST0CT.BIN", (void *)&g_calincaIslandAutoNavExits, sizeof(g_calincaIslandAutoNavExits)},
    {"DAT/ST0DT.BIN", (void *)&g_calincaIslandAutoNavAreas, sizeof(g_calincaIslandAutoNavAreas)},
    {"DAT/ST0DT.BIN", (void *)&g_calincaIslandAutoNavExits, sizeof(g_calincaIslandAutoNavExits)},
    {"DAT/ST24T.BIN", (void *)&g_poktePlainsArea0Entities, sizeof(g_poktePlainsArea0Entities)},
    {0},
};

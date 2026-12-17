#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80101424 in DAT/ST41T.BIN */
CollisionShape g_ganburiLimbCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x80101450 in DAT/ST41T.BIN */
uint8_t g_ganburiLimbHitPatterns[4][8] = {
    { 0, 1, 0, 1, 1, 0, 1, 0 },
    { 0, 1, 0, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 0, 1, 0, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
};

/* 0x80101470 in DAT/ST41T.BIN */
uint8_t g_ganburiLimbHitPatternStarts[16] = {
    0, 0, 0, 8, 0, 8, 8, 16, 0, 8, 8, 16, 8, 16, 16, 24,
};

/* 0x80101480 in DAT/ST41T.BIN */
uint16_t g_ganburiLimbStrikeFrames[16] = {
    12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_ganburi_limb_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_ganburiLimbCollisionShape, sizeof(g_ganburiLimbCollisionShape)},
    {"DAT/ST41T.BIN", (void *)&g_ganburiLimbHitPatternStarts, sizeof(g_ganburiLimbHitPatternStarts)},
    {"DAT/ST41T.BIN", (void *)&g_ganburiLimbHitPatterns, sizeof(g_ganburiLimbHitPatterns)},
    {"DAT/ST41T.BIN", (void *)&g_ganburiLimbStrikeFrames, sizeof(g_ganburiLimbStrikeFrames)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiLimbCollisionShape, sizeof(g_ganburiLimbCollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiLimbHitPatternStarts, sizeof(g_ganburiLimbHitPatternStarts)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiLimbHitPatterns, sizeof(g_ganburiLimbHitPatterns)},
    {"DAT/ST42T.BIN", (void *)&g_ganburiLimbStrikeFrames, sizeof(g_ganburiLimbStrikeFrames)},
    {0},
};

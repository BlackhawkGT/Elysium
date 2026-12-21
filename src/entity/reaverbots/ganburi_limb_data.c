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

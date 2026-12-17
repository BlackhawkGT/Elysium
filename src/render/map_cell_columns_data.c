#include "scene_geometry_packets.h"

/* clang-format off */
/* 0x8006AD64 - corners (x, y, z, _) of pulsing shape 0 */
int16_t g_pulsingShape0Vertices[10][4] = {
    {   0, -64,   0,   0 }, {  16, -32,  16,   0 }, {  16, -32, -16,   0 }, { -16, -32, -16,   0 },
    { -16, -32,  16,   0 }, {  16,  32,  16,   0 }, {  16,  32, -16,   0 }, { -16,  32, -16,   0 },
    { -16,  32,  16,   0 }, {   0,  64,   0,   0 }
};

/* 0x8006ADB4 - corners (x, y, z, _) of pulsing shape 1 */
int16_t g_pulsingShape1Vertices[6][4] = {
    {   0, -32,   0,   0 }, {  16,   0,  16,   0 }, {  16,   0, -16,   0 }, { -16,   0, -16,   0 },
    { -16,   0,  16,   0 }, {   0,  32,   0,   0 }
};

/* 0x8006ADE4 - corners (x, y, z, _) of pulsing shape 2 */
int16_t g_pulsingShape2Vertices[16][4] = {
    { -16, -16, -16,   0 }, {  16, -16, -16,   0 }, { -16, -16,  16,   0 }, {  16, -16,  16,   0 },
    { -16,  16,  16,   0 }, {  16,  16,  16,   0 }, { -16,  16, -16,   0 }, {  16,  16, -16,   0 },
    {  16,  16,  16,   0 }, {  16, -16,  16,   0 }, {  16,  16, -16,   0 }, {  16, -16, -16,   0 },
    { -16,  16, -16,   0 }, { -16, -16, -16,   0 }, { -16,  16,  16,   0 }, { -16, -16,  16,   0 }
};
/* clang-format on */

/* 0x8006AE64 - the drawing code reads the corners as words */
uint32_t *g_pulsingShapeVertices[3] = {
    (uint32_t *)g_pulsingShape0Vertices,
    (uint32_t *)g_pulsingShape1Vertices,
    (uint32_t *)g_pulsingShape2Vertices,
};

/* 0x8006AE70 */
PulsingShapeColors g_pulsingShapeColors[9] = {
    { { 255, 255, 255, 0 }, { 64, 64, 72, 0 } }, { { 208, 255, 168, 0 }, { 0, 96, 32, 0 } },
    { { 232, 255, 176, 0 }, { 32, 128, 0, 0 } }, { { 255, 224, 176, 0 }, { 120, 112, 0, 0 } },
    { { 255, 176, 176, 0 }, { 104, 0, 0, 0 } },  { { 255, 176, 255, 0 }, { 88, 0, 72, 0 } },
    { { 216, 176, 255, 0 }, { 48, 0, 88, 0 } },  { { 176, 255, 255, 0 }, { 0, 80, 120, 0 } },
    { { 255, 152, 176, 0 }, { 136, 0, 48, 0 } },
};

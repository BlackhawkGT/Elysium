#include "ps1_libgpu.h"
#include "camera.h"
#include "draw_env.h"
#include "flutter_weapon_stats.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgpu.h"
#include "menu_drawing_data.h"
#include "packet_tags.h"
#include "struct_copies.h"

/* 0x800F34B0 */
void DrawWeaponPreviewInset(uint8_t *preview, int x, int y, int z)
{
    uint32_t *packet;
    uint32_t *ot;
    uint32_t *slot;
    ScreenRect rect = { 136, 96, 48, 48 };
    LongVector rotated;
    short point[3];
    short depth;
    Camera *camera = &g_cameraState;
    int left;
    int top;

    left = x - 58;
    top = y + 4;
    depth = 0;
    rotated = RotateVectorYXZ((EntityRotation *)&camera->rotation, g_weaponPreviewInsetPoint.x << 4,
                              g_weaponPreviewInsetPoint.y << 4, g_weaponPreviewInsetPoint.z << 4);
    point[0] = (short)camera->position.x + (rotated.x >> 16);
    point[1] = (short)camera->position.y + (rotated.y >> 16);
    point[2] = (short)camera->position.z + (rotated.z >> 16);
    ProjectRenderVector(point, 0, &depth);
    if (depth > 10) {
        depth -= 10;
    }
    packet = (uint32_t *)(*(DR_MOVE **)&g_nextPacket)++;
    rect.y += g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y;
    ot = g_orderingTable + depth;
    SetDrawMove((DR_MOVE *)packet, &rect, 768, 128);
    packet[0] = *ot | 0x5000000;
    *ot = PACKET_ADDRESS(packet);
    if (DrawWeaponPreviewUI(left, top)) /* native UI */
        return; /* native UI */
    packet = g_nextPacket;
    slot = &g_currentDrawBuffer->orderingTable[2];
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = 0xe100010c;
    packet += 2;
    packet[0] = PACKET_TAG(PACKET_AT(*slot), 4);
    packet[1] = 0x64808080;
    packet[2] = (top << 16) | (left & 0xffff);
    packet[3] = 0x7f118000;
    packet[4] = 0x300030;
    *slot = PACKET_ADDRESS(g_nextPacket);
    packet += 5;
    g_nextPacket = packet;
}

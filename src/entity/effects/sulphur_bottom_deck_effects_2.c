#include "frame_counter.h"
#include "ps1_libc.h"
#include "draw_env.h"
#include "effect_ellipse.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "sulphur_bottom_deck_effect_data.h"
#include "units.h"

/* 0x800F3D0C */
void SulphurBottomDeckUnit_DrawFlickeringGlowDisk(Unit *self)
{
    short *position;
    int radiusY;
    int radiusX;
    int i;
    uint32_t *ot;
    uint32_t *packet;
    EllipseCenter center;
    EllipsePoint previousPoint;
    EllipsePoint point;
    uint32_t color = 0xc0c0c0;

    position = (short *)&self->position;
    TransformPlayerRenderVector(position, &center.x);
    if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
        radiusY = ProjectRenderVector(
            position, (short)((signed char)self->spawn.settings.spawnSetting + (g_frameCounter & 1)) * 4, 0);
        radiusX = ProjectRenderVector(
            position, (short)((signed char)self->spawn.settings.spawnSetting2 + (g_frameCounter & 1)) * 4, 0);
    } else {
        radiusY = ProjectRenderVector(position, (signed char)self->spawn.settings.spawnSetting * 4, 0);
        radiusX = ProjectRenderVector(position, (signed char)self->spawn.settings.spawnSetting2 * 4, 0);
    }
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    setDrawTPage(packet, 1, 1, 0x3e);
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + 2, 1);
    packet += 2;
    previousPoint.x = center.x;
    previousPoint.y = center.y + radiusY;
    for (i = 0; i < 64; i++) {
        point.x = center.x + g_sinTable64[(i + 1) & 0x3f] * radiusX / 4096;
        point.y = center.y + g_cosTable64[(i + 1) & 0x3f] * radiusY / 4096;
        memcpy(&((POLY_G3 *)packet)->x0, &previousPoint, sizeof(previousPoint));
        memcpy(&((POLY_G3 *)packet)->x1, &center, sizeof(previousPoint));
        memcpy(&((POLY_G3 *)packet)->x2, &point, sizeof(point));
        HookCornersMadeFrom(packet, 7, &center); /* frame interpolation */
        PRIM_RGBC((POLY_G3 *)packet) = 0x32000000;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 1) = color;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 2) = 0;
        ((POLY_G3 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G3), 6);
        packet += GPU_PACKET_WORDS(POLY_G3);
        previousPoint = point;
    }
    packet -= GPU_PACKET_WORDS(POLY_G3);
    ((POLY_G3 *)packet)->tag = PACKET_TAG(PACKET_AT(*ot), 6);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += GPU_PACKET_WORDS(POLY_G3);
    g_nextPacket = packet;
}

/* 0x800F3BF0 */
void SulphurBottomDeckUnit_PulseScreenTint(Unit *self)
{
    uint32_t *packet;
    SulphurBottomDeckTintData *data;

    data = SULPHUR_BOTTOM_DECK_TINT_DATA(self);
    if (self->step == 0) {
        data->color = 0x4000;
        data->brightening = 0;
        self->step++;
    }
    if (data->brightening != 0) {
        if ((data->color += 0x400) == 0x4000) {
            data->brightening = 0;
        }
    } else {
        if ((data->color -= 0x400) == 0x4000) {
            data->brightening = 1;
        }
    }
    packet = g_nextPacket;
    setDrawTPage(packet, 1, 1, (signed char)self->spawn.settings.spawnSetting4 << 5 | 0x1e);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    packet[1] = data->color | 0x62000000;
    packet[2] = 0;
    packet[3] = 0xf00140;
    packet[0] = g_currentDrawBuffer->orderingTable[1] | 0x3000000;
    g_currentDrawBuffer->orderingTable[1] = PACKET_ADDRESS(g_nextPacket);
    packet += 4;
    g_nextPacket = packet;
}

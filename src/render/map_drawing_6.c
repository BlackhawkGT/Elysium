#include "background_layers.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "point_projection.h"
#include "draw_env.h"
#include "gpu_primitives.h"
#include "main_video_task.h"

/* 0x800BEEF0 */
void DrawBackgroundGradient(void)
{
    uint32_t *packet;
    uint32_t *start;
    int columns, layerHeight;
    uint32_t point[2];
    short out[2];
    int y, yy;
    uint32_t *bandColors;
    uint32_t color;
    P_TAG *last;
    DrawBuffer *buffer;
    if (g_drawClearBackground == 0 && (g_showBackgroundGradient & 2) != 0) {
        packet = g_nextPacket;
        start = packet;
        if ((g_backgroundLayers[0].flags & 2) != 0) {
            columns = g_backgroundLayers[0].columns;
            layerHeight = g_backgroundLayers[0].height;
        } else {
            columns = 80;
            layerHeight = 576;
        }
        point[0] = 0;
        point[1] = (columns * 2 - 80) * 160;
        BuildBillboardTransform(point, (uint16_t *)out);
        y = layerHeight + out[1] - 120;
        BeginFIGradient(g_backgroundGradient, y); /* frame interpolation */
        bandColors = g_backgroundGradient + (y / 32) * 2;
        for (yy = -(y % 32); yy < 240; yy += 32) {
            packet[2] = (uint32_t)yy << 16;
            packet[4] = (uint32_t)yy << 16 | 320;
            packet[6] = (uint32_t)(yy + 32) << 16;
            packet[8] = (uint32_t)(yy + 32) << 16 | 320;
            color = bandColors < g_backgroundGradient ? 0 : *bandColors;
            bandColors++;
            if ((int)color < 0) {
                break;
            }
            packet[1] = color & 0xffffff | GPU_GOURAUD_QUAD_COLOR;
            packet[3] = color;
            color = bandColors < g_backgroundGradient ? 0 : *bandColors;
            bandColors++;
            packet[5] = color;
            packet[7] = color;
            packet[0] = PACKET_TAG(packet + 9, 8);
            packet += 9;
        }
        last = (P_TAG *)(packet - 9);
        buffer = g_currentDrawBuffer;
        last->tag = (last->tag & 0xff000000) | (buffer->orderingTable[7] & 0xffffff);
        buffer->orderingTable[7] = (buffer->orderingTable[7] & 0xff000000) | PACKET_LINK(start);
        g_nextPacket = packet;
        EndFIGradient(); /* frame interpolation */
    }
}

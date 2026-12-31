#include "angles.h"
#include "background_layer_data.h"
#include "background_layer_drawing.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "camera.h"
#include "draw_env.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "main_video.h"
#include "main_video_task.h"
#include "packet_tags.h"
#include "position_math_functions.h"
#include "ps1_libgte.h"

/* 0x800BEE9C */
void SetBackgroundGradient(uint32_t *gradient)
{
    g_backgroundGradient = gradient;
    if (gradient != 0) {
        g_showBackgroundGradient = 2;
        g_drawClearBackground = 0;
    } else {
        g_showBackgroundGradient = 0;
        g_drawClearBackground = 1;
    }
    SetDrawBuffersClear();
}

/* 0x800BF0B4 */
void WrapBackgroundLayerScroll(BackgroundLayer *layer)
{
    int wrap;
    if (layer->style != 0) {
        wrap = layer->columns << 21;
        while (layer->cur.x.value >= wrap) {
            layer->cur.x.value -= wrap;
        }
        while (layer->cur.x.value < 0) {
            layer->cur.x.value += wrap;
        }
    }
    wrap = layer->rows << 21;
    while (layer->cur.y.value >= wrap) {
        layer->cur.y.value -= wrap;
    }
    while (layer->cur.y.value < 0) {
        layer->cur.y.value += wrap;
    }
}

/* 0x800BE438 */
void SetupBackgroundLayers(BackgroundLayerSettings **layers)
{
    BackgroundLayer *layer;
    uint16_t *src;
    int i;

    layer = g_backgroundLayers;
    g_backgroundFrameCount = 0;
    g_backgroundDrift = 0;
    g_backgroundLayerSources = layers;
    if (layers == 0) {
        for (i = 10; i >= 0; i--) {
            *(uint16_t *)&layer->flags = 0;
            layer++;
        }
        return;
    }
    i = 0;
    do {
        src = (uint16_t *)g_backgroundLayerSources[i];
        if (src != 0) {
            *(uint16_t *)&layer->flags = *src++;
            layer->columns = *src++;
            layer->rows = *src++;
            layer->tpage = *src++;
            layer->texturePage = *src++;
            layer->speed[0] = *src++;
            layer->speed[1] = 0;
            layer->heading = *src++;
            layer->height = *src++;
            *(uint16_t *)&layer->colorData.color = *src++;
            ((uint16_t *)&layer->colorData.color)[1] = *src++;
            *(uint16_t *)&layer->semiTransparent = *src++;
            src += 5;
            layer->tiles = (uint32_t *)src;
            if (layer->style != 0) {
                layer->cur.x.value = layer->prev.x.value = (uint32_t)layer->heading << 16;
                layer->cur.y.value = layer->prev.y.value = (uint32_t)layer->height << 16;
            }
        } else {
            *(uint16_t *)&layer->flags = 0;
        }
        i++;
        layer++;
    } while (i < BACKGROUND_LAYER_COUNT);
}

/* 0x800BE578 */
void DrawBackgroundLayers(void)
{
    BackgroundLayer *layer;
    int dy;
    int dx;
    int value;
    int distance;
    int depth;
    int x;
    int angle;
    BackgroundBillboardWork work;
    if (g_screenWipeActive == 0) {
        depth = g_cameraState.previousPosition.x;
        dx = g_cameraState.position.x - depth;
        dy = g_cameraState.position.z - g_cameraState.previousPosition.z;
        value = dx * dx + dy * dy;
        distance = SquareRoot0(value);
        if (distance != 0) {
            distance = (value / distance + distance) >> 1;
        }
        g_backgroundFrameCount++;
        angle = (g_cameraState.rotation.angles.yaw - ratan2(dx, dy)) & ANGLE_MASK;
        g_backgroundDrift -= distance * rcossin_tbl[angle * 2] / 24;
        for (layer = g_backgroundLayers; layer < g_backgroundLayers + BACKGROUND_LAYER_COUNT; layer++) {
            if (layer->flags & BACKGROUND_LAYER_UPDATED) {
                layer->prev = layer->cur;
                depth = layer->columns;
                if (!(layer->style & BACKGROUND_LAYER_OWN_SCROLL)) {
                    if (!(layer->style & BACKGROUND_LAYER_NO_DRIFT)) {
                        value =
                            (g_cameraState.rotation.angles.yaw + layer->heading + g_backgroundDrift / (depth * depth)) *
                            8;
                    } else {
                        value = (g_cameraState.rotation.angles.yaw + layer->heading) * 8;
                    }
                    x = ((value + (layer->speed[0] * g_backgroundFrameCount >> 8) & 0x7fff) << 5) * depth;
                    work.input.a = 0;
                    work.input.b = (depth * 2 - 80) * 192;
                    layer->cur.x.value = x * 2;
                    BuildBillboardTransform((unsigned int *)&work.input, (unsigned short *)&work.output);
                    layer->cur.y.value = (layer->height + work.output.y - 120) << 16;
                } else {
                    layer->cur.x.value += layer->speed[0] << 8;
                    layer->cur.y.value += layer->speed[1] << 8;
                }
                WrapBackgroundLayerScroll(layer);
            }
            if (layer->flags & BACKGROUND_LAYER_DRAWN) {
                BeginFIBackgroundLayer(layer); /* frame interpolation */
                if (!(layer->style & BACKGROUND_LAYER_CURVED)) {
                    DrawFlatBackgroundLayer(layer);
                } else {
                    DrawCurvedBackgroundLayer(layer);
                }
                EndFIBackgroundLayer(); /* frame interpolation */
            }
        }
    }
}

/* 0x800BE88C */
void DrawFlatBackgroundLayer(BackgroundLayer *layer)
{
    uint32_t *start;
    uint32_t *primitive;
    int texturePage;
    int semiTransparent;
    int rowCount, columnCount;
    uint32_t *tiles;
    int row, col0, col;
    int x, y;
    uint32_t tile;
    int16_t scrollY;

    primitive = g_nextPacket;
    start = primitive;
    ((DR_TPAGE *)primitive)->code[0] = 0xe1000200 | layer->tpage | (layer->blendMode << 5);
    ((DR_TPAGE *)primitive)->tag = PACKET_TAG(primitive + GPU_PACKET_WORDS(SPRT), 1);
    /* The texture page packet takes up as much room as a sprite packet. */
    primitive += GPU_PACKET_WORDS(SPRT);
    scrollY = layer->cur.y.parts.units;
    texturePage = layer->texturePage << 14;
    semiTransparent = layer->semiTransparent << 25;
    columnCount = layer->columns;
    rowCount = layer->rows;
    tiles = layer->tiles;
    row = scrollY / 32;
    col0 = WideLayerFirstColumn(layer->cur.x.parts.units / 32, columnCount); /* widescreen */
    for (y = -(scrollY % 32); y < 240; y += 32) {
        col = col0;
        for (x = -(layer->cur.x.parts.units % 32) - LAYER_EXTRA_WIDTH; x < 320 + g_screenExtraWidth; x += 32) { /* widescreen */
            tile = tiles[row * columnCount + col];
            if ((tile & 0xffff) != 0) {
                PRIM_XY((SPRT *)primitive, 0) = GPU_XY(x, y);
                PRIM_UV((SPRT *)primitive) = tile + texturePage;
                ((SPRT *)primitive)->tag = PACKET_TAG(primitive + GPU_PACKET_WORDS(SPRT), 4);
                PRIM_RGBC((SPRT *)primitive) = 0x64000000 | (layer->colorData.color & 0xffffff) | semiTransparent;
                PRIM_WH((SPRT *)primitive) = GPU_WH(32, 32);
                primitive += GPU_PACKET_WORDS(SPRT);
            }
            col++;
            if (col >= columnCount) {
                col = 0;
            }
        }
        row++;
        if (row >= rowCount) {
            row = 0;
        }
    }
    if (start != primitive) {
        addPrims(&g_currentDrawBuffer->orderingTable[layer->colorData.values.layer], start, &((SPRT *)primitive)[-1]);
        g_nextPacket = primitive;
    }
}

/* 0x800BEACC */
void DrawCurvedBackgroundLayer(BackgroundLayer *layer)
{
    int rows;
    uint32_t *start;
    uint32_t *packet;
    uint32_t *tiles;
    uint32_t tpage;
    uint32_t semiTransparent;
    uint32_t tile;
    uint32_t p0;
    uint32_t p1;
    int cols;
    int row;
    int col;
    int col0;
    int x;
    int y;
    int yy0;
    int leftBend;
    int rightBend;
    int center;

    packet = g_nextPacket;
    start = packet;
    tpage = layer->texturePage << 14;
    semiTransparent = layer->semiTransparent << 25;
    cols = layer->columns;
    rows = layer->rows;
    tiles = layer->tiles;
    row = layer->cur.y.parts.units / 32 - 1;
    x = layer->cur.x.parts.units / 32;
    col0 = WideLayerFirstColumn(x, cols); /* widescreen */
    yy0 = layer->cur.y.parts.units - layer->height - (g_cameraState.target.y >> 5) - 120;
    y = -(layer->cur.y.parts.units % 32) - 32;
    row = CurvedLayerFirstRow(&y, yy0, row, rows); /* widescreen */
    if (y < 240) {
        do {
            center = 160;
            col = col0;
            x = -(layer->cur.x.parts.units % 32) - LAYER_EXTRA_WIDTH; /* widescreen */
            leftBend = x - center;
            if (leftBend < 0) {
                leftBend = center - x;
            }
            leftBend *= leftBend;
            rightBend = x - 128;
            if (rightBend < 0) {
                rightBend = 128 - x;
            }
            p0 = GPU_XY(x, y + ((y + yy0) * leftBend * 7 >> 21));
            p1 = GPU_XY(x, y + ((y + yy0 + 32) * leftBend * 7 >> 21) + 32);
            rightBend *= rightBend;
            for (;;) {
                tile = tiles[row * cols + col];
                if ((tile & 0xffff) != 0) {
                    GPU_PACKET_FIELD(packet, POLY_FT4, x0) = p0;
                    GPU_PACKET_FIELD(packet, POLY_FT4, x2) = p1;
                    p0 = GPU_XY(x + 32, y + ((y + yy0) * rightBend * 7 >> 21));
                    GPU_PACKET_FIELD(packet, POLY_FT4, x1) = p0;
                    p1 = GPU_XY(x + 32, y + ((y + yy0 + 32) * rightBend * 7 >> 21) + 32);
                    GPU_PACKET_FIELD(packet, POLY_FT4, u0) = tile + tpage;
                    GPU_PACKET_FIELD(packet, POLY_FT4, x3) = p1;
                    GPU_PACKET_FIELD(packet, POLY_FT4, u1) =
                        (tile + 0x1f) & 0xffff | (layer->tpage | layer->blendMode << 5) << 16;
                    GPU_PACKET_FIELD(packet, POLY_FT4, u2) = tile + 0x1f00;
                    GPU_PACKET_FIELD(packet, POLY_FT4, u3) = tile + 0x1f1f;
                    GPU_PACKET_FIELD(packet, POLY_FT4, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_FT4), 9);
                    GPU_PACKET_FIELD(packet, POLY_FT4, r0) =
                        (layer->colorData.color & 0xffffff) | 0x2c000000 | semiTransparent;
                    packet += GPU_PACKET_WORDS(POLY_FT4);
                } else {
                    p0 = GPU_XY(x + 32, y + ((y + yy0) * rightBend * 7 >> 21));
                    p1 = GPU_XY(x + 32, y + ((y + yy0 + 32) * rightBend * 7 >> 21) + 32);
                }
                col++;
                if (col >= cols) {
                    col = 0;
                }
                x += 32;
                if (x >= 320 + g_screenExtraWidth) { /* widescreen */
                    break;
                }
                rightBend = x - 128;
                if (rightBend < 0) {
                    rightBend = 128 - x;
                }
                rightBend *= rightBend;
            }
            row++;
            if (row >= rows) {
                row = 0;
            }
            y += 32;
        } while (y < 240 || (g_screenExtraWidth > 0 && CURVED_LAYER_SIDE_Y(y, yy0) < 240)); /* widescreen */
    }
    if (start != packet) {
        addPrims(&g_currentDrawBuffer->orderingTable[layer->colorData.values.layer], start,
                 packet - GPU_PACKET_WORDS(POLY_FT4));
        g_nextPacket = packet;
    }
}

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

#include "draw_env.h"
#include "entity.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "menu_drawing_data.h"
#include "packet_tags.h"
#include "screen_wave_steps.h"

/* 0x800F6044 */
void DrawScrollingScreenWave(Unit *self, ScreenWaveData *data)
{
    uint32_t *packet;
    uint32_t *ot;
    short i;
    int wave;
    DrawArea *area;
    int color;
    short row;
    uint32_t wrappedRow;
    short source;
    short mirrorSource;
    short mirrorRow;

    if (self->phase == 0) {
        self->phase = 1;
        data->scroll = 0;
    }
    area = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex];
    color = (self->spawn.spawnSettings & 0xffffff) | GPU_SPRITE_COLOR;
    LinkScreenRipple(1, self->spawn.settings.spawnSetting4, self->spawn.spawnSettings, &data->scroll); return; /* screen ripple */
    ot = &g_currentDrawBuffer->orderingTable[3];
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 3, 2);
    /* Drawn pixels get the mask bit; the closing packet clears it again. */
    packet[1] = 0xe6000001;
    packet[2] = 0;
    packet += 3;
    /* 15-bit texture pages over the draw buffer, at x 0 for the left 256 columns and at x 256 for the last 64. */
    packet[1] = GPU_DRAW_MODE(((area->rectangle.y & 0x100) >> 4) | 0x100 | ((area->rectangle.y & 0x200) << 2), 0, 0);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    for (i = 0; i < 64; i++) {
        wave = g_sinTable64[(i & 0x7f) >> 1] * (signed char)self->spawn.settings.spawnSetting4 >> 12;
        row = i + data->scroll;
        mirrorRow = (row + 128) & 0xff;
        source = row + wave;
        mirrorSource = (source + 128) & 0xff;
        if (row >= 0) {
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = row << 16;
            PRIM_UV((SPRT *)packet) = source << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x100, 1);
            packet += 5;
        }
        if (mirrorRow < 240U) {
            if (mirrorSource >= 240) {
                mirrorSource = mirrorRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = mirrorRow << 16;
            PRIM_UV((SPRT *)packet) = mirrorSource << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x100, 1);
            packet += 5;
        }
    }
    for (i = 127; i >= 64; i--) {
        wave = g_sinTable64[(i & 0x7f) >> 1] * (signed char)self->spawn.settings.spawnSetting4 >> 12;
        wrappedRow = (uint8_t)(i + data->scroll);
        source = (wrappedRow + wave) & 0xff;
        mirrorRow = (wrappedRow + 128) & 0xff;
        mirrorSource = (source + 128) & 0xff;
        if (wrappedRow < 240) {
            if (source >= 240) {
                source = wrappedRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = wrappedRow << 16;
            PRIM_UV((SPRT *)packet) = source << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x100, 1);
            packet += 5;
        }
        if (mirrorRow < 240U) {
            if (mirrorSource >= 240) {
                mirrorSource = mirrorRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = mirrorRow << 16;
            PRIM_UV((SPRT *)packet) = mirrorSource << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x100, 1);
            packet += 5;
        }
    }
    packet[1] = GPU_DRAW_MODE(((area->rectangle.y & 0x100) >> 4) | 0x104 | ((area->rectangle.y & 0x200) << 2), 0, 0);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    for (i = 0; i < 64; i++) {
        wave = g_sinTable64[(i & 0x7f) >> 1] * (signed char)self->spawn.settings.spawnSetting4 >> 12;
        row = i + data->scroll;
        mirrorRow = (row + 128) & 0xff;
        source = row + wave;
        mirrorSource = (source + 128) & 0xff;
        if (row >= 0) {
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = row << 16 | 0x100;
            PRIM_UV((SPRT *)packet) = source << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x40, 1);
            packet += 5;
        }
        if (mirrorRow < 240U) {
            if (mirrorSource >= 240) {
                mirrorSource = mirrorRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = mirrorRow << 16 | 0x100;
            PRIM_UV((SPRT *)packet) = mirrorSource << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x40, 1);
            packet += 5;
        }
    }
    for (i = 127; i >= 64; i--) {
        wave = g_sinTable64[(i & 0x7f) >> 1] * (signed char)self->spawn.settings.spawnSetting4 >> 12;
        wrappedRow = (uint8_t)(i + data->scroll);
        source = (wrappedRow + wave) & 0xff;
        mirrorRow = (wrappedRow + 128) & 0xff;
        mirrorSource = (source + 128) & 0xff;
        if (wrappedRow < 240) {
            if (source >= 240) {
                source = wrappedRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = wrappedRow << 16 | 0x100;
            PRIM_UV((SPRT *)packet) = source << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x40, 1);
            packet += 5;
        }
        if (mirrorRow < 240U) {
            if (mirrorSource >= 240) {
                mirrorSource = mirrorRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = mirrorRow << 16 | 0x100;
            PRIM_UV((SPRT *)packet) = mirrorSource << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x40, 1);
            packet += 5;
        }
    }
    data->scroll = (data->scroll + 1) & 0x7f;
    packet[0] = *ot | 0x2000000;
    packet[1] = 0xe6000000;
    packet[2] = 0;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}

/* 0x800F7A44 */
void DrawScrollingScreenWaveWithShift(Unit *self, ScreenWaveData *data)
{
    uint32_t *packet;
    uint32_t *ot;
    short i;
    int wave;
    DrawArea *area;
    int color;
    int shift;
    int round;
    short row;
    uint32_t wrappedRow;
    short source;
    short mirrorSource;
    short mirrorRow;

    if (self->phase == 0) {
        self->phase = 1;
        data->scroll = 0;
    }
    area = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex];
    color = (self->spawn.spawnSettings & 0xffffff) | GPU_SPRITE_COLOR;
    if (self->variant == 5) {
        shift = 12 - (signed char)self->spawn.settings.spawnSetting4;
    } else {
        shift = 12 - data->strength;
    }
    round = 1 << (shift - 1);
    LinkScreenRipple(0, shift, self->spawn.spawnSettings, &data->scroll); return; /* screen ripple */
    ot = &g_currentDrawBuffer->orderingTable[3];
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 3, 2);
    /* Drawn pixels get the mask bit; the closing packet clears it again. */
    packet[1] = 0xe6000001;
    packet[2] = 0;
    packet += 3;
    /* 15-bit texture pages over the draw buffer, at x 0 for the left 256 columns and at x 256 for the last 64. */
    packet[1] = GPU_DRAW_MODE(((area->rectangle.y & 0x100) >> 4) | 0x100 | ((area->rectangle.y & 0x200) << 2), 0, 0);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    for (i = 0; i < 64; i++) {
        wave = (g_sinTable64[(i & 0x7f) >> 1] + round) >> shift;
        row = i + data->scroll;
        mirrorRow = (row + 128) & 0xff;
        source = row + wave;
        mirrorSource = (source + 128) & 0xff;
        if (row >= 0) {
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = row << 16;
            PRIM_UV((SPRT *)packet) = source << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x100, 1);
            packet += 5;
        }
        if (mirrorRow < 240U) {
            if (mirrorSource >= 240) {
                mirrorSource = mirrorRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = mirrorRow << 16;
            PRIM_UV((SPRT *)packet) = mirrorSource << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x100, 1);
            packet += 5;
        }
    }
    for (i = 127; i >= 64; i--) {
        wave = (g_sinTable64[(i & 0x7f) >> 1] + round) >> shift;
        wrappedRow = (uint8_t)(i + data->scroll);
        source = (wrappedRow + wave) & 0xff;
        mirrorRow = (wrappedRow + 128) & 0xff;
        mirrorSource = (source + 128) & 0xff;
        if (wrappedRow < 240) {
            if (source >= 240) {
                source = wrappedRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = wrappedRow << 16;
            PRIM_UV((SPRT *)packet) = source << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x100, 1);
            packet += 5;
        }
        if (mirrorRow < 240U) {
            if (mirrorSource >= 240) {
                mirrorSource = mirrorRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = mirrorRow << 16;
            PRIM_UV((SPRT *)packet) = mirrorSource << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x100, 1);
            packet += 5;
        }
    }
    packet[1] = GPU_DRAW_MODE(((area->rectangle.y & 0x100) >> 4) | 0x104 | ((area->rectangle.y & 0x200) << 2), 0, 0);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    for (i = 0; i < 64; i++) {
        wave = (g_sinTable64[(i & 0x7f) >> 1] + round) >> shift;
        row = i + data->scroll;
        mirrorRow = (row + 128) & 0xff;
        source = row + wave;
        mirrorSource = (source + 128) & 0xff;
        if (row >= 0) {
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = row << 16 | 0x100;
            PRIM_UV((SPRT *)packet) = source << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x40, 1);
            packet += 5;
        }
        if (mirrorRow < 240U) {
            if (mirrorSource >= 240) {
                mirrorSource = mirrorRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = mirrorRow << 16 | 0x100;
            PRIM_UV((SPRT *)packet) = mirrorSource << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x40, 1);
            packet += 5;
        }
    }
    for (i = 127; i >= 64; i--) {
        wave = (g_sinTable64[(i & 0x7f) >> 1] + round) >> shift;
        wrappedRow = (uint8_t)(i + data->scroll);
        source = (wrappedRow + wave) & 0xff;
        mirrorRow = (wrappedRow + 128) & 0xff;
        mirrorSource = (source + 128) & 0xff;
        if (wrappedRow < 240) {
            if (source >= 240) {
                source = wrappedRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = wrappedRow << 16 | 0x100;
            PRIM_UV((SPRT *)packet) = source << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x40, 1);
            packet += 5;
        }
        if (mirrorRow < 240U) {
            if (mirrorSource >= 240) {
                mirrorSource = mirrorRow;
            }
            packet[0] = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = color;
            PRIM_XY((SPRT *)packet, 0) = mirrorRow << 16 | 0x100;
            PRIM_UV((SPRT *)packet) = mirrorSource << 8;
            PRIM_WH((SPRT *)packet) = GPU_WH(0x40, 1);
            packet += 5;
        }
    }
    data->scroll = (data->scroll + 1) & 0x7f;
    packet[0] = *ot | 0x2000000;
    packet[1] = 0xe6000000;
    packet[2] = 0;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 3;
    g_nextPacket = packet;
}

/* 0x800EE658 */
void ScreenWave_DoNothing(Unit *self, ScreenWaveData *data)
{
}

/* 0x800EE660 */
void ScreenWave_DoNothing2(Unit *self, ScreenWaveData *data)
{
}

/* 0x800EE668 */
void ScreenWave_DoNothing3(Unit *self, ScreenWaveData *data)
{
}

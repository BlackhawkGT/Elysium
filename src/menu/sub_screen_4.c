#include "frame_counter.h"
#include "default_options.h"
#include "libgpu.h"
#include "draw_env.h"
#include "controller.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "menu_data.h"
#include "menus.h"
#include "mission_banner.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "sulphur_bottom_deck_effect_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "gameplay_state.h"
#include "load_game_screen.h"
#include "sub_screen_layout.h"
#include "menu_drawing_data.h"
#include "sub_screen_page.h"
#include "texture_pages.h"

/* 0x80050C34 */
void DrawMenuWindow(SubScreenMenu *unused, int x, int y, int width, int height, int style)
{
    uint32_t *ot, *packet;
    WindowFramePiece *framePiece;
    int firstPiece, middleWidth, middleHeight, row, col, rowHeight, columnWidth, cx, cy;
    ot = &g_currentDrawBuffer->orderingTable[5];
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    firstPiece = style * 9;
    framePiece = &g_menuWindowFrames[firstPiece];
    middleWidth = width - g_menuWindowFrames[firstPiece].w - g_menuWindowFrames[firstPiece + 2].w;
    middleHeight = height - g_menuWindowFrames[firstPiece].h - g_menuWindowFrames[firstPiece + 6].h;
    if (middleWidth >= 0 && middleHeight >= 0) {
        cy = y;
        for (row = 0; row < 3; row++) {
            if (row == 1)
                rowHeight = middleHeight;
            else
                rowHeight = framePiece->h;
            cx = x;
            for (col = 0; col < 3; col++) {
                if (col == 1)
                    columnWidth = middleWidth;
                else
                    columnWidth = framePiece->w;
                if (col == 1 || row == 1) {
                    ((P_TAG *)packet)->tag = PACKET_TAG(packet + 10, 9);
                    PRIM_RGBC((POLY_FT4 *)packet) = 0x2c808080;
                    ((POLY_FT4 *)packet)->clut = framePiece->clut;
                    setTPage((POLY_FT4 *)packet, 0, 0, 448, 0);
                    setXYWH((POLY_FT4 *)packet, cx, cy, columnWidth, rowHeight);
                    setUVWH((POLY_FT4 *)packet, framePiece->u, framePiece->v, (uint8_t)framePiece->w,
                            (uint8_t)framePiece->h);
                    packet += 10;
                } else {
                    ((P_TAG *)packet)->tag = PACKET_TAG(packet + 5, 4);
                    PRIM_RGBC((SPRT *)packet) = 0x64808080;
                    PRIM_XY((SPRT *)packet, 0) = (uint32_t)cy << 16 | (uint32_t)cx;
                    PRIM_UV((SPRT *)packet) = *(uint32_t *)framePiece;
                    PRIM_WH((SPRT *)packet) = *(uint32_t *)&framePiece->w;
                    packet += 5;
                }
                cx += columnWidth;
                framePiece++;
            }
            cy += rowHeight;
        }
        if (style == 2) {
            rowHeight = (height >> 1) - 8;
            ((P_TAG *)packet)->tag = PACKET_TAG(packet + 5, 4);
            PRIM_RGBC((SPRT *)packet) = 0x64808080;
            PRIM_XY((SPRT *)packet, 0) = (uint32_t)(y + rowHeight) << 16 | (uint32_t)(x + width - 16);
            PRIM_UV((SPRT *)packet) = 0x7f122030;
            PRIM_WH((SPRT *)packet) = GPU_WH(16, 16);
            packet += 5;
        }
        *(packet - 5) = *ot | 0x4000000;
        *ot = PACKET_ADDRESS(g_nextPacket);
        g_nextPacket = packet;
    }
}

/* 0x80050934 */
void DrawSubScreenBackground(SubScreenMenu *menu)
{
    uint32_t *packet;
    uint32_t *ot;

    DrawScrollingBackground(menu->transition);
    if (menu->navigation.menu.screen >= 3 || menu->transition > 0) {
        if (DrawSubScreenBarUI(0x68 - 0x10, 7, g_gameplayState.gameMode == 3, menu->navigation.menu.screen)) /* native UI */
            return; /* native UI */
        packet = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[4];
        *packet = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
        ((DR_TPAGE *)packet)->code[0] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        if (g_gameplayState.gameMode == 3) {
            ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
            PRIM_RGBC((SPRT *)packet) = 0x64808080;
            PRIM_XY((SPRT *)packet, 0) = GPU_XY(16, 18);
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(128, 0, 0x7f10);
            PRIM_WH((SPRT *)packet) = GPU_WH(64, 16);
            packet += GPU_PACKET_WORDS(SPRT);
            ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
            PRIM_RGBC((SPRT *)packet) = 0x64808080;
            PRIM_XY((SPRT *)packet, 0) = GPU_XY(240, 18);
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(192, 0, 0x7f10);
            PRIM_WH((SPRT *)packet) = GPU_WH(64, 16);
            packet += GPU_PACKET_WORDS(SPRT);
        }
        ((SPRT *)packet)->tag = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 4);
        PRIM_RGBC((SPRT *)packet) = 0x64808080;
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(104, 208);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(16, 0, 0x7f10);
        PRIM_WH((SPRT *)packet) = GPU_WH(112, 16);
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += GPU_PACKET_WORDS(SPRT);
        g_nextPacket = packet;
    }
}

/* 0x80050AA4 */
void DrawScrollingBackground(int transition)
{
    uint32_t *ot;
    uint32_t *tile;
    uint16_t frame;
    uint16_t scroll;
    uint8_t u;
    uint8_t v;
    short tp;
    uint16_t left;
    uint16_t top;
    uint8_t tu;
    uint8_t tv;
    short i;
    short j;

    if (g_ticksPerFrame == 1) {
        frame = g_frameCounter >> 1;
    } else {
        frame = g_frameCounter;
    }
    BeginFIScrollingBackground(*(uint8_t *)&g_frameCounter, g_ticksPerFrame); /* frame interpolation */
    scroll = frame & 0x3f;
    tile = g_nextPacket;
    tp = 0xD;
    u = 48;
    v = 32;
    if (transition > 0) {
        ot = &g_currentDrawBuffer->orderingTable[2];
    } else {
        ot = &g_currentDrawBuffer->orderingTable[6];
    }
    GPU_PACKET_FIELD(tile, DR_TPAGE, tag) = PACKET_TAG(tile + GPU_PACKET_WORDS(DR_TPAGE), 1);
    GPU_PACKET_FIELD(tile, DR_TPAGE, code[0]) = GPU_DRAW_MODE(tp, 0, 0);
    tile += GPU_PACKET_WORDS(DR_TPAGE);
    j = 0;
    do {
        i = -((g_screenExtraWidth + 15) >> 4); /* widescreen */
        do {
            left = (i << 4) + (scroll & 0xf) - 16;
            top = (j << 4) + (scroll & 0xf) - 16;
            tu = u + ((i - (scroll >> 4)) << 4 & 0x3f);
            tv = v + ((j - (scroll >> 4)) << 4 & 0x3f);
            GPU_PACKET_FIELD(tile, SPRT_16, tag) = PACKET_TAG(tile + GPU_PACKET_WORDS(SPRT_16), 3);
            GPU_PACKET_FIELD(tile, SPRT_16, r0) = 0x7c808080;
            GPU_PACKET_FIELD(tile, SPRT_16, x0) = ((uint32_t)top << 16) | left;
            GPU_PACKET_FIELD(tile, SPRT_16, u0) = (0x7f920000 | (uint32_t)tv << 8) | tu;
            tile += GPU_PACKET_WORDS(SPRT_16);
            i++;
        } while (i < 0x15 + ((g_screenExtraWidth + 15) >> 4)); /* widescreen */
        j++;
    } while (j < 16);
    *(tile - GPU_PACKET_WORDS(SPRT_16)) = *ot | 0x3000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = tile;
    EndFIScrollingBackground(); /* frame interpolation */
}

/* 0x800501B8 */
void DrawMenuLayout(void)
{
    uint32_t *ot;
    uint32_t *tiles;
    uint32_t *tileSprite;
    uint8_t *tileNumbers;
    int x;
    int y;
    MenuLayout *layout = g_englishVersion ? &g_menuLayout : &g_menuLayoutJapanese;

    tileSprite = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[5];
    tiles = layout->tbl;
    tileNumbers = (uint8_t *)&tiles[layout->idx];
    GPU_PACKET_FIELD(tileSprite, DR_TPAGE, tag) = PACKET_TAG(tileSprite + GPU_PACKET_WORDS(DR_TPAGE), 1);
    GPU_PACKET_FIELD(tileSprite, DR_TPAGE, code[0]) = GPU_DRAW_MODE(layout->tp, 1, 0);
    tileSprite += GPU_PACKET_WORDS(DR_TPAGE);
    if (layout->mode == 8) {
        for (y = 0; y < layout->h; y++) {
            for (x = 0; x < layout->w; x++) {
                GPU_PACKET_FIELD(tileSprite, SPRT_8, tag) = PACKET_TAG(tileSprite + GPU_PACKET_WORDS(SPRT_8), 3);
                GPU_PACKET_FIELD(tileSprite, SPRT_8, r0) = 0x74808080;
                GPU_PACKET_FIELD(tileSprite, SPRT_8, x0) = (y << 19) | (x << 3);
                GPU_PACKET_FIELD(tileSprite, SPRT_8, u0) = tiles[SubScreenGridTile(x, y, *tileNumbers++)]; /* native UI */
                tileSprite += GPU_PACKET_WORDS(SPRT_8);
            }
        }
        ((SPRT_8 *)tileSprite)[-1].tag = *ot | 0x3000000;
    } else {
        for (y = 0; y < layout->h; y++) {
            for (x = 0; x < layout->w; x++) {
                GPU_PACKET_FIELD(tileSprite, SPRT_16, tag) = PACKET_TAG(tileSprite + GPU_PACKET_WORDS(SPRT_16), 3);
                GPU_PACKET_FIELD(tileSprite, SPRT_16, r0) = 0x7c808080;
                GPU_PACKET_FIELD(tileSprite, SPRT_16, x0) = (y << 20) | (x << 4);
                GPU_PACKET_FIELD(tileSprite, SPRT_16, u0) = tiles[*tileNumbers++];
                tileSprite += GPU_PACKET_WORDS(SPRT_16);
            }
        }
        ((SPRT_16 *)tileSprite)[-1].tag = *ot | 0x3000000;
    }
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = tileSprite;
}

/* 0x800507CC */
void RedrawLastFrame(void)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    uint32_t *packet;
    uint32_t *ot;
    short pageY;

    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[2];
    BeginScreenOverlay(ot); /* widescreen */
    *packet = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), 2);
    ((DR_MODE *)packet)->code[0] = 0xe6000001;
    ((DR_MODE *)packet)->code[1] = 0;
    packet += GPU_PACKET_WORDS(DR_MODE);
    pageY = g_screenModeDrawAreas[g_screenMode][1 - g_drawBufferIndex].rectangle.y & 0x100;
    ((DR_TPAGE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
    ((DR_TPAGE *)packet)->code[0] = GPU_DRAW_MODE((pageY >> 4) | 0x100, 0, 0);
    packet += GPU_PACKET_WORDS(DR_TPAGE);
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_XY((SPRT *)packet, 0) = GPU_XY(0, 0);
    PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0);
    PRIM_WH((SPRT *)packet) = GPU_WH(256, 240);
    packet += GPU_PACKET_WORDS(SPRT);
    ((DR_TPAGE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
    ((DR_TPAGE *)packet)->code[0] = GPU_DRAW_MODE((pageY >> 4) | 0x104, 0, 0);
    packet += GPU_PACKET_WORDS(DR_TPAGE);
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_XY((SPRT *)packet, 0) = GPU_XY(256, 0);
    PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0);
    PRIM_WH((SPRT *)packet) = GPU_WH(64, 240);
    packet += GPU_PACKET_WORDS(SPRT);
    ((DR_MODE *)packet)->tag = *ot | 0x2000000;
    ((DR_MODE *)packet)->code[0] = 0xe6000000;
    ((DR_MODE *)packet)->code[1] = 0;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += GPU_PACKET_WORDS(DR_MODE);
    g_nextPacket = packet;
    EndScreenOverlay(); /* widescreen */
}

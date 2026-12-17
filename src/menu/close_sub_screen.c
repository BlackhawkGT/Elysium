#include "frame_counter.h"
#include "colors.h"
#include "draw_env.h"
#include "equipment_page.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gameplay_transition_calls.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "render_data.h"
#include "sub_screen_menu_state.h"
#include "sub_screen_page.h"
#include "texture_pages.h"
#include "weapon.h"

/* 0x8004F740 */
void CloseSubScreen(SubScreenMenu *subScreen)
{
    Player *player = &g_player;

    if (subScreen->navigation.menu.page == 0 && g_gameplayState.gameMode == 1) {
        subScreen->navigation.menu.page = 1;
    }
    switch (subScreen->navigation.menu.page) {
        case 0:
            if (subScreen->savedSpecialWeapon != player->currentSpecialWeapon &&
                (player->weaponFireFlags & PLAYER_FIRING_SPECIAL) != 0) {
                ClearPlayerActionFlags(player);
                UpdateWeaponEnergyFlags(player);
            }
            if (subScreen->savedRapidLevel != player->weaponLevels[WEAPON_MEGA_BUSTER][STAT_RAPID] &&
                (player->weaponFireFlags & PLAYER_FIRING_MAIN) != 0) {
                ClearPlayerActionFlags(player);
                UpdateWeaponEnergyFlags(player);
            }
            RefreshSceneDatSelection();
            subScreen->navigation.menu.page++;
            break;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                player->appliedTint = 0;
                g_modelBufferIndex = subScreen->savedRenderBuffer;
                SelectActorRenderBuffer();
                ResetAllMessageBoxes(1);
                g_ticksPerFrame = subScreen->savedTicksPerFrame;
                subScreen->navigation.menu.page++;
            }
            break;
    }
    RedrawLastFrame(subScreen);
}

/* 0x8004F890 */
void DrawSubScreenMenu(SubScreenMenu *menu)
{
    uint16_t timeDigits[6];
    uint16_t timeDigitX[6] = { 118, 130, 150, 162, 182, 194 };
    int divisor;
    uint32_t *ot;
    uint32_t *packet;
    int i;
    int zennyLeft;
    int value;
    int x;
    int y;
    int pulse;
    uint32_t playTime;
    int clut;
    TabSprite *boxSprite;
    Player *player = &g_player;
    int weapon;
    short item;
    int tabsDrawn, statusDrawn, barDrawn; /* native UI */
    divisor = 1000000;
    if (g_gameplayState.gameMode == 1 || menu->transition > 0) {
        return;
    }
    DrawMenuLayout();
    tabsDrawn = DrawSubScreenTabsUI(menu); /* native UI */
    statusDrawn = DrawSubScreenStatusUI(); /* native UI */
    barDrawn = DrawSubScreenBarUI(0x68 - 0x10, 13, 0, 1); /* native UI */
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[4];
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 1, 0);
    packet += 2;
    if (!tabsDrawn) { /* native UI */
    boxSprite = g_subScreenTabs;
    for (i = 0; i < 5; i++) {
        clut = menu->cursor == i ? 0x7f13 : 0x7f12;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
        packet[2] = boxSprite->xy;
        packet[3] = (clut << 16) | (boxSprite->uv & 0xffff);
        packet[4] = boxSprite->wh;
        boxSprite++;
        packet += 5;
    }
    } /* end of native UI */
    if (!statusDrawn) { /* native UI */
    zennyLeft = g_gameplayState.zenny;
    x = 120;
    i = 6;
    do {
        value = zennyLeft / divisor;
        zennyLeft = zennyLeft % divisor;
        divisor = divisor / 10;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
        packet[2] = GPU_XY(x, 78);
        packet[3] = ((value * 8 + 0x80) & 0xff) | 0x7f116800;
        packet[4] = GPU_WH(8, 16);
        packet += 5;
        x += 10;
    } while (i-- > 0u);
    playTime = g_gameplayState.playTime;
    value = playTime / 216000;
    timeDigits[0] = value / 10;
    timeDigits[1] = value % 10;
    value = playTime % 216000 / 3600;
    timeDigits[2] = value / 10;
    timeDigits[3] = value % 10;
    value = playTime % 3600 / 60;
    timeDigits[4] = value / 10;
    timeDigits[5] = value % 10;
    for (i = 0; i < 6; i++) {
        if (i != 0 || timeDigits[0] != 0) {
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
            packet[2] = GPU_XY(timeDigitX[i], 102);
            packet[3] = ((timeDigits[i] * 8 + 0x80) & 0xff) | 0x7f116800;
            packet[4] = GPU_WH(8, 16);
            packet += 5;
        }
    }
    } /* end of native UI */
    x = 260;
    y = 117;
    value = (int16_t)player->maxLife >> 4;
    for (i = 0; i < value; i++, y -= 8) {
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
        packet[2] = (y << 16) | (x & 0xffff);
        packet[3] = GPU_UV_CLUT(136, 88, 0x7f10);
        packet[4] = GPU_WH(8, 7);
        packet += 5;
    }
    y = 117;
    if (player->life == 0) {
        pulse = (g_frameCounter >> 1) & 0x1f;
        pulse = pulse <= 16 ? pulse * 8 + 127 : 255 - (pulse - 16) * 8;
        value = (int16_t)player->maxLife >> 4;
        y = 117;
        for (i = 0; i < value; i++, y -= 8) {
            packet[0] = PACKET_TAG(packet + 7, 5);
            packet[1] = pulse | 0x28000000;
            ((POLY_F4 *)packet)->x0 = 261;
            ((POLY_F4 *)packet)->y0 = y;
            ((POLY_F4 *)packet)->x1 = 267;
            ((POLY_F4 *)packet)->y1 = y;
            ((POLY_F4 *)packet)->x2 = 261;
            ((POLY_F4 *)packet)->y2 = y + 7;
            ((POLY_F4 *)packet)->x3 = 267;
            ((POLY_F4 *)packet)->y3 = y + 7;
            packet += 7;
        }
    } else {
        x = 260;
        value = player->life >> 4;
        for (i = 0; i < value; i++, y -= 8) {
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
            packet[2] = (y << 16) | (x & 0xffff);
            packet[3] = GPU_UV_CLUT(128, 88, 0x7f10);
            packet[4] = GPU_WH(8, 7);
            packet += 5;
        }
        value = player->life % 16;
        value = (value * 7 + 15) / 16;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
        packet[2] = ((y + (7 - value)) << 16) | (x & 0xffff);
        packet[3] = GPU_UV_CLUT(128, 88, 0x7f10);
        packet[4] = value << 16 | 8;
        packet += 5;
    }
    for (i = 0; i < 4; i++) {
        if (player->status & ((PLAYER_FREEZING | PLAYER_ON_FREEZING_FLOOR) << i)) {
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
            packet[2] = ((i * 16 + 64) << 16) | 272;
            packet[3] = GPU_UV_CLUT(192, i * 16 + 32, 0x7f93);
            packet[4] = GPU_WH(16, 16);
            packet += 5;
        }
    }
    if (player->specialWeaponMode == 0 && !statusDrawn) { /* native UI */
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = GPU_SPRITE_COLOR | 0x505050;
        packet[2] = GPU_XY(104, 152);
        packet[3] = GPU_UV_CLUT(192, 96, g_englishVersion ? 0x7f90 : 0x7f12);
        packet[4] = GPU_WH(16, 8);
        packet += 5;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = GPU_SPRITE_COLOR | 0x505050;
        packet[2] = GPU_XY(104, 160);
        packet[3] = GPU_UV_CLUT(192, 120, g_englishVersion ? 0x7f90 : 0x7f12);
        packet[4] = GPU_WH(16, 8);
        packet += 5;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = GPU_SPRITE_COLOR | 0x505050;
        packet[2] = GPU_XY(120, 152);
        packet[3] = GPU_UV_CLUT(216, 96, 0x7f12);
        packet[4] = GPU_WH(40, 16);
        packet += 5;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = GPU_SPRITE_COLOR | 0x505050;
        packet[2] = GPU_XY(160, 152);
        packet[3] = GPU_UV_CLUT(208, 112, 0x7f12);
        packet[4] = GPU_WH(48, 16);
        packet += 5;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = GPU_SPRITE_COLOR | 0x505050;
        packet[2] = GPU_XY(208, 152);
        packet[3] = GPU_UV_CLUT(112, 96, 0x7f12);
        packet[4] = GPU_WH(6, 16);
        packet += 5;
    }
    packet[0] = PACKET_TAG(PACKET_AT(*ot & 0xffffff), barDrawn ? 0 : 4); /* native UI */
    packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
    packet[2] = GPU_XY(104, 208);
    packet[3] = GPU_UV_CLUT(16, 0, 0x7f10);
    packet[4] = GPU_WH(112, 16);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 5;
    g_nextPacket = packet;
    DrawAreaLocationName(0xb865, g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area);
    weapon = g_player.currentSpecialWeapon;
    item = weapon;
    if (item >= 0) {
        ParseMessageScriptSegment(0x21865, (unsigned char *)g_itemNames, item >= 0x380 ? item - 0x380 : item, 0x13);
    }
}

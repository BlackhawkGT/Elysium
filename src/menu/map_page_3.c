#include "menus.h"
#include "audio_data.h"
#include "equipment_page.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "map_page_menu.h"
#include "map_window_drawing.h"
#include "options_menu.h"
#include "packet_tags.h"
#include "draw_env.h"
#include "texture_pages.h"

/* 0x801D7220 */
void DrawSubScreenMapWindow(SubScreenMenu *menu)
{
    uint32_t *ot;
    uint32_t *packet;
    MapMenuData *map;
    short xpos;
    short ypos;
    map = (MapMenuData *)&g_mapScreenRuntimeState;
    if (menu->mapLoaded != 0) {
        if (g_stageMapDrawer != 0) {
            BeginShiftedMapWindow(); /* widescreen */
            g_stageMapDrawer();
            EndShiftedMapWindow(); /* widescreen */
        } else {
            ot = &g_currentDrawBuffer->orderingTable[3];
            packet = g_nextPacket;
            GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
            GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(TILE), 3);
            GPU_PACKET_FIELD(packet, TILE, r0) = 0x62202020;
            GPU_PACKET_FIELD(packet, TILE, x0) = PACK_XY(map->screen.windowX, map->screen.windowY);
            GPU_PACKET_FIELD(packet, TILE, w) = PACK_XY(map->screen.windowW, map->screen.windowH);
            packet += GPU_PACKET_WORDS(TILE);
            xpos = (map->screen.windowW >> 1) + map->screen.windowX - 15;
            ypos = (map->screen.windowH >> 1) + map->screen.windowY - 4;
            GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 4);
            GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
            GPU_PACKET_FIELD(packet, SPRT, u0) = GPU_UV_CLUT(192, 112, 0x7F11);
            GPU_PACKET_FIELD(packet, SPRT, x0) = PACK_XY(xpos, ypos);
            GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(30, 8);
            *ot = PACKET_ADDRESS(g_nextPacket);
            packet += GPU_PACKET_WORDS(SPRT);
            g_nextPacket = packet;
        }
        if (GetAutoNavState() & 2) {
            ot = &g_currentDrawBuffer->orderingTable[3];
            packet = g_nextPacket;
            GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
            GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 3);
            GPU_PACKET_FIELD(packet, TILE, r0) = 0x62202020;
            GPU_PACKET_FIELD(packet, TILE, x0) = PACK_XY(map->screen.windowX, map->screen.windowY);
            GPU_PACKET_FIELD(packet, TILE, w) = PACK_XY(map->screen.windowW, map->screen.windowH);
            packet += GPU_PACKET_WORDS(TILE);
            *ot = PACKET_ADDRESS(g_nextPacket);
            g_nextPacket = packet;
        }
    } else {
        ot = &g_currentDrawBuffer->orderingTable[3];
        packet = g_nextPacket;
        GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
        GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(TILE), 3);
        GPU_PACKET_FIELD(packet, TILE, r0) = 0x62202020;
        GPU_PACKET_FIELD(packet, TILE, x0) = PACK_XY(map->screen.windowX, map->screen.windowY);
        GPU_PACKET_FIELD(packet, TILE, w) = PACK_XY(map->screen.windowW, map->screen.windowH);
        packet += GPU_PACKET_WORDS(TILE);
        xpos = (map->screen.windowW >> 1) + map->screen.windowX - 32;
        ypos = (map->screen.windowH >> 1) + map->screen.windowY - 4;
        GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 4);
        GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
        GPU_PACKET_FIELD(packet, SPRT, x0) = PACK_XY(xpos, ypos);
        GPU_PACKET_FIELD(packet, SPRT, u0) = GPU_UV_CLUT(192, 104, 0x7F11);
        GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(64, 8);
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += GPU_PACKET_WORDS(SPRT);
        g_nextPacket = packet;
    }
}

/* 0x801E03EC */
void DrawOptionSettings(SubScreenMenu *menu)
{
#if MML2_REGION_JP
    enum { OPTIONS_ROW_HEIGHT = 16, OPTIONS_ROW_COUNT = 7, OPTIONS_FOOTER_Y = 148, OPTIONS_VOLUME_Y = 134 };
#else
    enum { OPTIONS_ROW_HEIGHT = 18, OPTIONS_ROW_COUNT = 6, OPTIONS_FOOTER_Y = 145, OPTIONS_VOLUME_Y = 128 };
#endif
    MenuChoice *optionChoices[9];
    uint8_t choices[8];
    uint32_t *packet;
    uint32_t *ot;
    uint32_t *frontOt;
    uint32_t option;
    uint32_t choice;
    MenuChoice *header;
    MenuChoice *choiceSprite;
    int barWidth;
    uint16_t clut;
    uint32_t color;
    if (g_controller0.type == CONTROLLER_TYPE_ANALOG) {
        choices[0] = g_gameplayState.buttonSettings.values.analogButtonLayout;
        optionChoices[0] = g_controllerButtonChoices;
    } else {
        choices[0] = g_gameplayState.buttonSettings.values.buttonLayout;
        optionChoices[0] = g_digitalControllerButtonChoices;
    }
    packet = g_nextPacket;
    choices[1] = g_gameplayState.buttonSettings.values.invertLook;
    choices[2] = g_gameplayState.autoLockSettings.values.mainWeaponAutoLockOn;
    choices[3] = g_gameplayState.autoLockSettings.values.specialWeaponAutoLockOn;
    choices[4] = g_gameplayState.buttonSettings.values.vibrationOff;
#if MML2_REGION_JP
    choices[5] = 1 - g_gameplayState.messageRubyEnabled;
    choices[6] = g_gameplayState.monoSound;
#else
    choices[5] = g_gameplayState.monoSound;
#endif
    optionChoices[1] = g_pointOfViewChoices;
    optionChoices[2] = g_mainWeaponAimChoices;
    optionChoices[3] = g_specialWeaponAimChoices;
    optionChoices[4] = g_vibrationChoices;
#if MML2_REGION_JP
    optionChoices[5] = g_rubyTextChoices;
    optionChoices[6] = g_soundOutputChoices;
    optionChoices[7] = g_lockOnChoices;
    optionChoices[8] = g_soundVolumeChoices;
#else
    optionChoices[5] = g_soundOutputChoices;
    optionChoices[6] = g_lockOnChoices;
    optionChoices[7] = g_soundVolumeChoices;
#endif
    frontOt = &g_currentDrawBuffer->orderingTable[5];
    GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
    GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += GPU_PACKET_WORDS(DR_TPAGE);
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_FOOTER_Y << 16) | 16U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f122000;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100020;
    packet += GPU_PACKET_WORDS(SPRT);
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_FOOTER_Y << 16) | 48U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f122010;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100010;
    packet += GPU_PACKET_WORDS(SPRT);
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(PACKET_AT(*frontOt & 0xffffff), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_FOOTER_Y << 16) | 64U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f12c000;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100020;
    *frontOt = PACKET_ADDRESS(g_nextPacket);
    packet += GPU_PACKET_WORDS(SPRT);
    g_nextPacket = packet;
#if MML2_REGION_JP
    DrawMenuWindow(menu, 16, 31, 288, 125, 2);
#else
    DrawMenuWindow(menu, 16, 31, 288, 122, 2);
#endif
    ot = &g_currentDrawBuffer->orderingTable[4];
    packet = g_nextPacket;
    GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
    GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += GPU_PACKET_WORDS(DR_TPAGE);
    option = 0;
    do {
        GPU_PACKET_FIELD(packet, POLY_FT4, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_FT4), 9);
        setClut((POLY_FT4 *)packet, 288, 508);
        GPU_PACKET_FIELD(packet, POLY_FT4, r0) = 0x2c808080;
        setTPage((POLY_FT4 *)packet, 0, 0, 448, 0);
        setXYWH((POLY_FT4 *)packet, 76, option * OPTIONS_ROW_HEIGHT + 44, 204, 8);
        setUVWH((POLY_FT4 *)packet, 0x88, 0x90, 8, 8);
        packet += GPU_PACKET_WORDS(POLY_FT4);
        GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
        GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
        GPU_PACKET_FIELD(packet, SPRT, x0) = (option * OPTIONS_ROW_HEIGHT + 44) << 16 | 0x44;
        GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f129080;
        GPU_PACKET_FIELD(packet, SPRT, w) = 0x80008;
        packet += GPU_PACKET_WORDS(SPRT);
        GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
        GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
        GPU_PACKET_FIELD(packet, SPRT, x0) = (option * OPTIONS_ROW_HEIGHT + 44) << 16 | 0x118;
        GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f129090;
        GPU_PACKET_FIELD(packet, SPRT, w) = 0x80008;
        packet += GPU_PACKET_WORDS(SPRT);
        option++;
    } while (option < OPTIONS_ROW_COUNT);
    for (option = 0; option < OPTIONS_ROW_COUNT + 2; option++) {
        choiceSprite = optionChoices[option];
        header = choiceSprite;
        choiceSprite++;
        for (choice = 0; choice < header->data.header.count; choice++) {
            color = 0x808080;
            if (option < OPTIONS_ROW_COUNT) {
                clut = 0x7f51;
                if (choice == choices[option]) {
                    clut = 0x7f50;
                }
            } else {
                clut = 0x7f90;
            }
            GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
            GPU_PACKET_FIELD(packet, SPRT, r0) = GPU_SPRITE_COLOR | color;
            GPU_PACKET_FIELD(packet, SPRT, x0) = choiceSprite->data.icon.y << 16 | choiceSprite->data.icon.x;
            GPU_PACKET_FIELD(packet, SPRT, u0) = clut << 16 | choiceSprite->data.icon.uv;
            GPU_PACKET_FIELD(packet, SPRT, w) = choiceSprite->data.icon.w;
            choiceSprite++;
            packet += GPU_PACKET_WORDS(SPRT);
        }
    }
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_VOLUME_Y << 16) | 120U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f919000;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100040;
    packet += GPU_PACKET_WORDS(SPRT);
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_VOLUME_Y << 16) | 216U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f919000;
    GPU_PACKET_FIELD(packet, SPRT, w) = 0x100040;
    packet += GPU_PACKET_WORDS(SPRT);
    barWidth = ((g_audioState.musicVolume + 7) >> 3) * 3 + 8;
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_VOLUME_Y << 16) | 120U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f919040;
    GPU_PACKET_FIELD(packet, SPRT, w) = barWidth & 0xffff | 0x100000;
    packet += GPU_PACKET_WORDS(SPRT);
    barWidth = ((g_audioState.effectsVolume + 7) >> 3) * 3 + 8;
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (OPTIONS_VOLUME_Y << 16) | 216U;
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f919040;
    GPU_PACKET_FIELD(packet, SPRT, w) = barWidth & 0xffff | 0x100000;
    packet += GPU_PACKET_WORDS(SPRT);
    GPU_PACKET_FIELD(packet - GPU_PACKET_WORDS(SPRT), SPRT, tag) = *ot | 0x4000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "audio_reverb.h"
#include "camera.h"
#include "controller.h"
#include "demo_cpu.h"
#include "demo_menu.h"
#include "demo_title_text.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_render_list.h"
#include "gameplay_state.h"
#include "gameplay_update.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "load_game_menu.h"
#include "load_game_screen.h"
#include "main_disc.h"
#include "main_draw_commands.h"
#include "main_flow_boot.h"
#include "main_memory_card_io.h"
#include "main_resource_updates.h"
#include "main_tables.h"
#include "main_task_switch.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "texture_pages.h"
#include "title_screen.h"
#include "units.h"
#include "weapon.h"
#include "weapon_development_weapon_list.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800AE3A0 */
void DrawTitleText(TitleScreen *title)
{
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *ot;
    uint32_t color;
    uint32_t tag;
    if (DrawTitleUI(title, TITLE_UI_TEXT)) /* native UI */
        return; /* native UI */
    if (g_screenWipeActive == 0) {
        packet = g_nextPacket;
        firstPacket = packet;
        color = title->fade;
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xA, 1, 0);
        color = (color << 16) | (color << 8) | color;
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
#if MML2_REGION_US
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(64, 404);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 176, 0x7C02);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 48);
#else
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(64, 416);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 208, 0x7C02);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 24);
#endif
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
#if MML2_REGION_US
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(320, 416);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 224, 0x7C02);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 32);
#else
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(320, 416);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 232, 0x7C02);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 24);
#endif
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        if (title->timer & 0x20) {
            ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xB, 1, 0);
            ((DR_MODE *)packet)->code[1] = 0;
            ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
            packet += GPU_PACKET_WORDS(DR_MODE);
            PRIM_XY((SPRT *)packet, 0) = GPU_XY(140, 336);
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 176, 0x7C41);
            PRIM_WH((SPRT *)packet) = GPU_WH(256, 40);
            PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
            ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
            packet += GPU_PACKET_WORDS(SPRT);
            PRIM_XY((SPRT *)packet, 0) = GPU_XY(396, 336);
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 216, 0x7C41);
            PRIM_WH((SPRT *)packet) = GPU_WH(104, 40);
            PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
            ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
            packet += GPU_PACKET_WORDS(SPRT);
        }
        ot = &g_currentDrawBuffer->orderingTable[TITLE_ORDERING_TABLE_SLOT];
        ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag =
            (((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag & 0xff000000) | (*ot & 0xffffff);
        tag = (*ot & 0xff000000) | PACKET_ADDRESS(firstPacket);
        g_nextPacket = packet;
        *ot = tag;
    }
}

/* 0x800AD8A0 */
void MoveTitleMenuCursor(TitleScreen *menu)
{
    uint32_t input = g_controller0Pressed;
    if (menu->slideFrames == 0) {
    int pointed = TitleUIPointedChoice(menu->menuCursor); /* native UI */
        if ((input & (PAD_UP | PAD_DOWN)) != 0 || pointed >= 0) { /* native UI */
            menu->timer = (3 - g_ticksPerFrame) << 10;
            menu->slideFrames = 3;
            menu->slideFrom = menu->menuCursor;
            PlaySound(SOUND_MENU_CURSOR);
            if (pointed >= 0) { /* native UI */
                menu->menuCursor = (signed char)pointed;
                return;
            } /* end of native UI */
            if (input & PAD_UP) {
                if (--menu->menuCursor < 0) {
                    menu->menuCursor = 3;
                    return;
                }
            } else {
                if (++menu->menuCursor > 3) {
                    menu->menuCursor = 0;
                    return;
                }
            }
        }
    } else {
        menu->slideFrames--;
    }
}

/* 0x800ADAE8 */
void UpdateDifficultyMenu(TitleScreen *menu)
{
    int highest;
    uint32_t input;
    signed char choice;
    highest = g_gameplayState.highestDifficultyCleared;
    if (highest > 3) {
        highest = 3;
    }
    input = g_controller0Pressed;
    if (menu->slideFrames == 0) {
    int pointed = TitleUIPointedChoice(menu->difficultyCursor); /* native UI */
        if ((input & (PAD_UP | PAD_DOWN)) != 0 || pointed >= 0) { /* native UI */
            menu->timer = (3 - g_ticksPerFrame) << 10;
            menu->slideFrames = 3;
            menu->slideFrom = menu->difficultyCursor;
            PlaySound(SOUND_MENU_CURSOR);
            if (pointed >= 0) { /* native UI */
                menu->difficultyCursor = (signed char)pointed;
                return;
            } /* end of native UI */
            if (input & PAD_UP) {
                choice = menu->difficultyCursor - 1;
                menu->difficultyCursor = choice;
                if (choice < 0) {
                    menu->difficultyCursor = (char)highest;
                }
            } else {
                menu->difficultyCursor++;
                if (menu->difficultyCursor > highest) {
                    menu->difficultyCursor = 0;
                }
            }
        }
    } else {
        menu->slideFrames--;
    }
}

/* 0x800AFD88 */
void ResetBackgroundScreenState(void)
{
    ZeroWordRange(&g_saveMenu, (uint32_t *)&g_saveMenu + 3);
}

/* 0x800AF07C */
void DrawDifficultyHeader(TitleScreen *title)
{
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *ot;
    uint32_t color;
    uint32_t tag;
    if (g_screenWipeActive == 0) {
        packet = g_nextPacket;
        firstPacket = packet;
        color = title->fade;
        color = (color << 16) | (color << 8) | color;
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xC, 1, 0);
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        ((DR_MODE *)packet)->code[1] = 0;
        packet += GPU_PACKET_WORDS(DR_MODE);
#if MML2_REGION_US
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(184, 104);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(32, 0, 0x7C81);
        PRIM_WH((SPRT *)packet) = GPU_WH(224, 32);
#else
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(176, 104);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C81);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 32);
#endif
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
#if MML2_REGION_US
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(408, 104);
#else
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(432, 104);
#endif
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 32, 0x7C81);
        PRIM_WH((SPRT *)packet) = GPU_WH(32, 32);
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ot = &g_currentDrawBuffer->orderingTable[TITLE_ORDERING_TABLE_SLOT];
        ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag =
            (((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag & 0xff000000) | (*ot & 0xffffff);
        tag = (*ot & 0xff000000) | PACKET_ADDRESS(firstPacket);
        g_nextPacket = packet;
        *ot = tag;
    }
}

/* 0x800AF7E4 */
void DrawMenuImageWithHeader(TitleScreen *title)
{
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *ot;
    uint32_t color;
    uint32_t tag;
    if (g_screenWipeActive == 0) {
        color = title->fade;
        packet = g_nextPacket;
        firstPacket = packet;
        color = (color << 16) | (color << 8) | color;
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x8A, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(0, 80);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C00);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 256);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x9A, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(0, 336);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C00);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 160);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x8C, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(256, 80);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C00);
        PRIM_WH((SPRT *)packet) = GPU_WH(32, 256);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(288, 144);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(32, 0, 0x7C40);
        PRIM_WH((SPRT *)packet) = GPU_WH(224, 256);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x9C, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(256, 336);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C00);
        PRIM_WH((SPRT *)packet) = GPU_WH(32, 160);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(288, 400);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(32, 0, 0x7C40);
        PRIM_WH((SPRT *)packet) = GPU_WH(224, 80);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x8E, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(512, 144);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C40);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 256);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x9E, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(512, 400);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C40);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 80);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x1A, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(0, 0);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 144, 0x7C80);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 80);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x1B, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(256, 0);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 144, 0x7C80);
        PRIM_WH((SPRT *)packet) = GPU_WH(32, 80);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x1D, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(288, 0);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 80, 0x7C80);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 144);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x1E, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(544, 0);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 80, 0x7C80);
        PRIM_WH((SPRT *)packet) = GPU_WH(96, 144);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ot = &g_currentDrawBuffer->orderingTable[7];
        ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag =
            (((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag & 0xff000000) | (*ot & 0xffffff);
        tag = (*ot & 0xff000000) | PACKET_ADDRESS(firstPacket);
        g_nextPacket = packet;
        *ot = tag;
    }
}

/* 0x800AF4C8 */
void DrawMenuBackground(TitleScreen *title)
{
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *ot;
    uint32_t color;
    uint32_t tag;
    if (g_screenWipeActive == 0) {
        color = title->fade;
        packet = g_nextPacket;
        firstPacket = packet;
        color = (color << 16) | (color << 8) | color;
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x8A, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(0, 0);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C00);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 256);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x8C, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(256, 0);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C00);
        PRIM_WH((SPRT *)packet) = GPU_WH(64, 256);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(320, 0);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(64, 0, 0x7C40);
        PRIM_WH((SPRT *)packet) = GPU_WH(192, 256);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x8E, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(512, 0);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C40);
        PRIM_WH((SPRT *)packet) = GPU_WH(128, 256);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x9A, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(0, 256);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C00);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 224);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x9C, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(256, 256);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C00);
        PRIM_WH((SPRT *)packet) = GPU_WH(64, 224);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(320, 256);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(64, 0, 0x7C40);
        PRIM_WH((SPRT *)packet) = GPU_WH(192, 224);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x9E, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(512, 256);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C40);
        PRIM_WH((SPRT *)packet) = GPU_WH(128, 224);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ot = &g_currentDrawBuffer->orderingTable[7];
        ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag =
            (((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag & 0xff000000) | (*ot & 0xffffff);
        tag = (*ot & 0xff000000) | PACKET_ADDRESS(firstPacket);
        g_nextPacket = packet;
        *ot = tag;
    }
}

/* 0x800AFDB0 */
int RunBackgroundScreen(void)
{
    MainMemoryCardState *card;

    card = &g_memoryCardState;
    g_saveMenu.cardStatus = g_memoryCardStatus;
    g_loadGameMenuSteps[g_saveMenu.progress.bytes.step].withCard(&g_saveMenu, card);
    DrawScrollingBackground(0);
    if (g_saveMenu.flagData.flagsLow & LOAD_GAME_MENU_DONE) {
        ResetAllMessageBoxes(1);
        ClearGameFlag(FLAG_PAUSE_AND_RESET_DISABLED);
        if (g_saveMenu.flagData.flagsLow & LOAD_GAME_MENU_CANCELED)
            return 2;
        return 1;
    }
    return 0;
}

/* The Japanese menu cursor sits eight pixels farther right. */
#if MML2_REGION_JP
#define TITLE_CURSOR_X 180
#else
#define TITLE_CURSOR_X 172
#endif

/* 0x800AE574 */
void DrawTitleMenu(TitleScreen *menu)
{
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *ot;
    uint32_t color;
    int i;
    if (DrawTitleUI(menu, TITLE_UI_MENU)) /* native UI */
        return; /* native UI */
    if (g_screenWipeActive == 0) {
        color = menu->fade;
        packet = g_nextPacket;
        color = (color << 16) | (color << 8) | color;
        firstPacket = packet;
        for (i = 0; i < 4; i++) {
            if (i == menu->menuCursor) {
                ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xA, 1, 0);
                ((DR_MODE *)packet)->code[1] = 0;
                ((DR_MODE *)packet)->tag =
                    PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
                packet += GPU_PACKET_WORDS(DR_MODE);
                PRIM_UV((SPRT *)packet) = i * 0x2800 | GPU_UV_CLUT(0, 0, 0x7C00);
            } else {
                ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xB, 1, 0);
                ((DR_MODE *)packet)->code[1] = 0;
                ((DR_MODE *)packet)->tag =
                    PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
                packet += GPU_PACKET_WORDS(DR_MODE);
                PRIM_UV((SPRT *)packet) = i * 0x2800 | GPU_UV_CLUT(0, 0, 0x7C40);
            }
            PRIM_XY((SPRT *)packet, 0) = ((i * 40 + 272) << 16) | 212;
            PRIM_WH((SPRT *)packet) = GPU_WH(216, 40);
            PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
            ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
            packet += GPU_PACKET_WORDS(SPRT);
        }
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xA, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) =
            ((rcossin_tbl[(g_frameCounter << 6 & 0xfc0) * 2] >> 10) + TITLE_CURSOR_X) |
            ((menu->menuCursor * 40 + (menu->slideFrom - menu->menuCursor) * menu->slideFrames * 10 + 276) << 16);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(224, 0, 0x7C01);
        PRIM_WH((SPRT *)packet) = GPU_WH(32, 32);
        PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ot = &g_currentDrawBuffer->orderingTable[TITLE_ORDERING_TABLE_SLOT];
        g_nextPacket = packet;
        addPrims(ot, firstPacket, packet - GPU_PACKET_WORDS(SPRT));
    }
}

/* 0x800AE02C */
void UpdateAndDrawActors(void)
{
    SwitchToFastMemoryStack();
    UpdateActors();
    RestoreStack();
    DrawEntities();
    addPrims(&g_currentDrawBuffer->orderingTable[4], SceneOrderingTable(g_drawBufferIndex) + SceneDepths() - 1, /* farther view */
             SceneOrderingTable(g_drawBufferIndex)); /* farther view */
}

/* The title picture is drawn in 128-pixel-wide pieces from VRAM X 640 on; the two versions use pictures of different
   sizes. */
#if MML2_REGION_JP
#define TITLE_PICTURE_PIECES 4
#define TITLE_PICTURE_X 80
#define TITLE_PICTURE_LAST_WIDTH 96
#define TITLE_PICTURE_HEIGHT 224
#else
#define TITLE_PICTURE_PIECES 5
#define TITLE_PICTURE_X 48
#define TITLE_PICTURE_LAST_WIDTH 32
#define TITLE_PICTURE_HEIGHT 240
#endif

/* 0x800AE0D0 */
void DrawTitleBackground(TitleScreen *title)
{
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t brightness;
    uint32_t red;
    uint32_t green;
    uint32_t blue;
    uint32_t topColor;
    uint32_t bottomColor;
    int i;

    if (DrawTitleUI(title, TITLE_UI_BACKGROUND)) /* native UI */
        return; /* native UI */
    if (g_screenWipeActive != 0)
        return;
    packet = g_nextPacket;
    brightness = title->fade;
    red = brightness * 0x45 >> 7;
    green = brightness * 0x47 >> 7;
    blue = brightness * 0xff >> 7;
    topColor = GPU_GOURAUD_QUAD_COLOR | blue << 16 | green << 8 | red;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 1) = topColor;
    PRIM_RGBC((POLY_G4 *)packet) = topColor;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 3) = topColor;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 2) = topColor;
    PRIM_XY((POLY_G4 *)packet, 0) = GPU_XY(0, 0);
    PRIM_XY((POLY_G4 *)packet, 1) = GPU_XY(640, 0);
    PRIM_XY((POLY_G4 *)packet, 2) = GPU_XY(0, 128);
    PRIM_XY((POLY_G4 *)packet, 3) = GPU_XY(640, 128);
    ((POLY_G4 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G4), GPU_PACKET_WORDS(POLY_G4) - 1);
    firstPacket = packet;
    packet += GPU_PACKET_WORDS(POLY_G4);
    red = brightness * 0xcf >> 7;
    green = brightness * 0xff >> 7;
    blue = brightness * 0xff >> 7;
    bottomColor = GPU_GOURAUD_QUAD_COLOR | blue << 16 | green << 8 | red;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 1) = topColor;
    PRIM_RGBC((POLY_G4 *)packet) = topColor;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 3) = bottomColor;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 2) = bottomColor;
    PRIM_XY((POLY_G4 *)packet, 0) = GPU_XY(0, 128);
    PRIM_XY((POLY_G4 *)packet, 1) = GPU_XY(640, 128);
    PRIM_XY((POLY_G4 *)packet, 2) = GPU_XY(0, 352);
    PRIM_XY((POLY_G4 *)packet, 3) = GPU_XY(640, 352);
    ((POLY_G4 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G4), GPU_PACKET_WORDS(POLY_G4) - 1);
    packet += GPU_PACKET_WORDS(POLY_G4);
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 1) = bottomColor;
    PRIM_RGBC((POLY_G4 *)packet) = bottomColor;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 3) = bottomColor;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 2) = bottomColor;
    PRIM_XY((POLY_G4 *)packet, 0) = GPU_XY(0, 352);
    PRIM_XY((POLY_G4 *)packet, 1) = GPU_XY(640, 352);
    PRIM_XY((POLY_G4 *)packet, 2) = GPU_XY(0, 480);
    PRIM_XY((POLY_G4 *)packet, 3) = GPU_XY(640, 480);
    ((POLY_G4 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G4), GPU_PACKET_WORDS(POLY_G4) - 1);
    packet += GPU_PACKET_WORDS(POLY_G4);
    brightness = title->fade;
    brightness = (brightness << 16) | (brightness << 8) | brightness;
    for (i = 0; i < TITLE_PICTURE_PIECES; i++) {
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x90 | ((i * 0x40 + 640) & 0x3ff) >> 6, 1, 0);
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = (i * 128 + TITLE_PICTURE_X) | GPU_XY(0, 32);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7DC0);
        if (i < TITLE_PICTURE_PIECES - 1) {
            PRIM_WH((SPRT *)packet) = GPU_WH(128, TITLE_PICTURE_HEIGHT);
        } else {
            PRIM_WH((SPRT *)packet) = GPU_WH(TITLE_PICTURE_LAST_WIDTH, TITLE_PICTURE_HEIGHT);
        }
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
    }
    g_nextPacket = packet;
    addPrims(&g_currentDrawBuffer->orderingTable[7], firstPacket, packet - GPU_PACKET_WORDS(SPRT));
}

/* 0x800AF324 */
void DrawGameOverScreen(TitleScreen *gameOver)
{
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t brightness;
    uint32_t color;
    int i;

    if (g_screenWipeActive == 0) {
        packet = g_nextPacket;
        brightness = gameOver->fade;
        color = (brightness * 14 >> 7) << 16 | GPU_GOURAUD_QUAD_COLOR;
        PRIM_VERTEX_COLOR((POLY_G4 *)packet, 1) = color;
        PRIM_VERTEX_COLOR((POLY_G4 *)packet, 0) = color;
        PRIM_VERTEX_COLOR((POLY_G4 *)packet, 3) = color;
        PRIM_VERTEX_COLOR((POLY_G4 *)packet, 2) = color;
        PRIM_XY((POLY_G4 *)packet, 1) = GPU_XY(640, 0);
        PRIM_XY((POLY_G4 *)packet, 2) = GPU_XY(0, 480);
        PRIM_XY((POLY_G4 *)packet, 0) = GPU_XY(0, 0);
        PRIM_XY((POLY_G4 *)packet, 3) = GPU_XY(640, 480);
        ((POLY_G4 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G4), GPU_PACKET_WORDS(POLY_G4) - 1);
        firstPacket = packet;
        packet += GPU_PACKET_WORDS(POLY_G4);
        brightness = brightness | ((brightness << 16) | (brightness << 8));
        for (i = 0; i < 4; i++) {
            ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x90 | ((640 + i * 64) & 0x3ff) >> 6, 1, 0);
            ((DR_MODE *)packet)->code[1] = 0;
            ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
            packet += GPU_PACKET_WORDS(DR_MODE);
            PRIM_XY((SPRT *)packet, 0) = (i * 128 + 72) | GPU_XY(0, 208);
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C00);
            if (i < 3) {
                PRIM_WH((SPRT *)packet) = GPU_WH(128, 64);
            } else {
                PRIM_WH((SPRT *)packet) = GPU_WH(112, 64);
            }
            PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
            ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
            packet += GPU_PACKET_WORDS(SPRT);
        }
        g_nextPacket = packet;
        addPrims(&g_currentDrawBuffer->orderingTable[TITLE_ORDERING_TABLE_SLOT], firstPacket, &((SPRT *)packet)[-1]);
    }
}

/* 0x800AF198 */
void DrawScrollingDifficultyBanner(TitleScreen *title)
{
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t drawMode;
    uint32_t color;
    int i;
    int tile;
    int scroll;
    int scrollPixels;
    DrawBuffer *buffer;

    if (g_screenWipeActive == 0) {
        drawMode = GPU_DRAW_MODE(0xC, 1, 0);
        color = title->fade;
        color = (color << 16 | color << 8) | color;
        packet = g_nextPacket;
        firstPacket = packet;
        if (title->difficultyCursor != 1) {
            drawMode = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 1, 0);
        }
        ((DR_MODE *)packet)->code[0] = drawMode;
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        scroll = title->scrollPosition;
        scrollPixels = scroll & 31;
        scroll >>= 5; /* in whole tiles */
        for (i = 0; i < 21; i++) {
            tile = scroll + i;
            if (tile >= 44) {
                tile -= 44;
            }
            tile = g_titleDifficultyBannerTiles[title->difficultyCursor][tile];
            PRIM_XY((SPRT *)packet, 0) = ((i * 32 - scrollPixels) & 0xffff) | GPU_XY(0, 414);
            PRIM_UV((SPRT *)packet) = ((tile & 0xf8) << 10) | GPU_UV_CLUT(0, 0, 0x7C82) | ((tile & 7) << 5);
            PRIM_WH((SPRT *)packet) = GPU_WH(32, 32);
            PRIM_RGBC((SPRT *)packet) = color | GPU_SPRITE_COLOR;
            ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
            packet += GPU_PACKET_WORDS(SPRT);
        }
        buffer = g_currentDrawBuffer;
        ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag =
            (((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag & 0xff000000) |
            (buffer->orderingTable[TITLE_ORDERING_TABLE_SLOT] & 0xffffff);
        buffer->orderingTable[TITLE_ORDERING_TABLE_SLOT] =
            (buffer->orderingTable[TITLE_ORDERING_TABLE_SLOT] & 0xff000000) | PACKET_ADDRESS(firstPacket);
        g_nextPacket = packet;
    }
}

/* 0x800AEB20 */
void DrawDemoSelectScreen(TitleScreen *title)
{
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *tilesPacket;
    uint32_t *ot;
    uint32_t brightness;
    uint32_t x;
    uint32_t y;
    if (g_screenWipeActive == 0) {
        brightness = title->fade;
        packet = g_nextPacket;
        firstPacket = packet;
        brightness = (brightness << 16) | (brightness << 8) | brightness;
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x8A, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
#if MML2_REGION_JP
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(56, 16);
#else
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(16, 16);
#endif
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7EC0);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 80);
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
#if MML2_REGION_JP
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(312, 16);
#else
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(272, 16);
#endif
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 80, 0x7EC0);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 80);
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
#if MML2_REGION_JP
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(568, 16);
#else
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(528, 16);
#endif
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 160, 0x7EC0);
#if MML2_REGION_JP
        PRIM_WH((SPRT *)packet) = GPU_WH(16, 80);
#else
        PRIM_WH((SPRT *)packet) = GPU_WH(96, 80);
#endif
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x9A, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(32 - (128 - title->fade) * 2, 144);
        PRIM_UV((SPRT *)packet) =
            title->difficultyCursor != 0 ? GPU_UV_CLUT(128, 0, 0x7D80) : GPU_UV_CLUT(128, 0, 0x7D00);
        PRIM_WH((SPRT *)packet) = GPU_WH(120, 240);
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY((128 - title->fade) * 4 + 480, 144);
        PRIM_UV((SPRT *)packet) = title->difficultyCursor != 2 ? GPU_UV_CLUT(0, 0, 0x7D40) : GPU_UV_CLUT(0, 0, 0x7CC0);
        PRIM_WH((SPRT *)packet) = GPU_WH(120, 240);
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x9C, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(164, 144 - (128 - title->fade) * 4);
        PRIM_UV((SPRT *)packet) = title->difficultyCursor != 1 ? GPU_UV_CLUT(0, 0, 0x7E00) : GPU_UV_CLUT(0, 0, 0x7DC0);
        PRIM_WH((SPRT *)packet) = GPU_WH(256, 240);
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0x9E, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = GPU_XY(420, 144 - (128 - title->fade) * 4);
        PRIM_UV((SPRT *)packet) = title->difficultyCursor != 1 ? GPU_UV_CLUT(0, 0, 0x7E00) : GPU_UV_CLUT(0, 0, 0x7DC0);
        PRIM_WH((SPRT *)packet) = GPU_WH(48, 240);
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
        ot = &g_currentDrawBuffer->orderingTable[6];
        ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag =
            (((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag & 0xff000000) | (*ot & 0xffffff);
        *ot = (*ot & 0xff000000) | PACKET_ADDRESS(firstPacket);
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xC, 1, 0);
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        tilesPacket = packet;
        packet += GPU_PACKET_WORDS(DR_MODE);
        for (y = 0; y < 96; y += 16) {
            for (x = 0; x < 640; x += 16) {
                PRIM_XY((SPRT *)packet, 0) = x | y << 16;
#if MML2_REGION_JP
                PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(48, 48, 0x7C80);
#else
                PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(32, 48, 0x7C80);
#endif
                PRIM_WH((SPRT *)packet) = GPU_WH(16, 16);
                PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
                ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
                packet += GPU_PACKET_WORDS(SPRT);
            }
        }
        for (y = 96; y < 400; y += 16) {
            for (x = 0; x < 640; x += 16) {
                PRIM_XY((SPRT *)packet, 0) = x | y << 16;
                PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(48, 32, 0x7C80);
                PRIM_WH((SPRT *)packet) = GPU_WH(16, 16);
                PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
                ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
                packet += GPU_PACKET_WORDS(SPRT);
            }
        }
        for (x = 0; x < 640; x += 16) {
            PRIM_XY((SPRT *)packet, 0) = x | 400 << 16;
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(32, 32, 0x7C80);
            PRIM_WH((SPRT *)packet) = GPU_WH(16, 16);
            PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
            ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
            PRIM_XY((SPRT *)packet + 1, 0) = x | 446 << 16;
            PRIM_UV((SPRT *)packet + 1) = GPU_UV_CLUT(64, 32, 0x7C80);
            PRIM_WH((SPRT *)packet + 1) = GPU_WH(16, 16);
            PRIM_RGBC((SPRT *)packet + 1) = brightness | GPU_SPRITE_COLOR;
            ((SPRT *)packet + 1)->tag = PACKET_TAG(packet + 2 * GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
            PRIM_XY((SPRT *)packet + 2, 0) = x | 462 << 16;
            PRIM_UV((SPRT *)packet + 2) = GPU_UV_CLUT(48, 32, 0x7C80);
            PRIM_WH((SPRT *)packet + 2) = GPU_WH(16, 16);
            PRIM_RGBC((SPRT *)packet + 2) = brightness | GPU_SPRITE_COLOR;
            ((SPRT *)packet + 2)->tag = PACKET_TAG(packet + 3 * GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
            packet += 3 * GPU_PACKET_WORDS(SPRT);
        }
        g_nextPacket = packet;
        ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag =
            (((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag & 0xff000000) |
            (g_currentDrawBuffer->orderingTable[7] & 0xffffff);
        g_currentDrawBuffer->orderingTable[7] =
            (g_currentDrawBuffer->orderingTable[7] & 0xff000000) | PACKET_ADDRESS(tilesPacket);
    }
}

/* 0x800ADE7C */
void ShowGameOverScreen(TitleScreen *screen)
{
    switch (screen->stateData.bytes.phase) {
        case 0:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS)) {
                QueueDiscFile(4);
                ++screen->stateData.bytes.phase;
            }
            break;
        case 1:
            if (!g_screenFadeDirection && g_drawBufferIndex) {
                SetScreenMode(2);
                ++screen->stateData.bytes.phase;
            }
            break;
        case 2:
            if (g_discRequestFlags & DISC_REQUESTS_QUEUED)
                break;
            StartScreenFade(FADE_CLEAR, 0);
            FinishAudioResourceTransfers();
            ApplyReverbPreset(1);
            PlaySoundAlways(MUSIC_GAME_OVER_2);
            screen->fade = 0;
            ++screen->stateData.bytes.phase;
        case 3:
            screen->fade += 2;
            if (screen->fade > 128) {
                screen->fade = 128;
                screen->timer = (3 - g_ticksPerFrame) << 8;
                ++screen->stateData.bytes.phase;
            }
            DrawGameOverScreen(screen);
            break;
        case 4:
            DrawGameOverScreen(screen);
            screen->timer--;
            if (screen->timer == 0 || (g_controller0Pressed & (PAD_START | CONFIRM_BUTTON | CANCEL_BUTTON))) {
                StartScreenFade(FADE_DIM_TO_BLACK_SLOW, 0);
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
                screen->stateData.stateAndPhase = 0;
                screen->unusedExitWord = 0;
            }
    }
}

/* The Japanese difficulty cursor sits 24 pixels farther right. */
#if MML2_REGION_JP
#define DIFFICULTY_CURSOR_X 208
#else
#define DIFFICULTY_CURSOR_X 184
#endif

/* 0x800AE794 */
void DrawDifficultyMenu(TitleScreen *title)
{
    GameplayState *state;
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t *ot;
    uint32_t brightness;
    uint32_t top;
    int highest;
    if (DrawTitleUI(title, TITLE_UI_DIFFICULTY)) /* native UI */
        return; /* native UI */
    if (g_screenWipeActive)
        return;
    state = &g_gameplayState;
    highest = state->highestDifficultyCleared;
    if (highest > 3)
        highest = 3;
    brightness = title->fade;
    packet = g_nextPacket;
    brightness = (brightness << 16) | (brightness << 8) | brightness;
    ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xC, 1, 0);
    ((DR_MODE *)packet)->code[1] = 0;
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
    firstPacket = packet;
    packet += GPU_PACKET_WORDS(DR_MODE);
    /* The list moves down one row for each difficulty that is still locked. */
    top = (3 - highest) * 20;
    if (!title->difficultyCursor)
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C80);
    else
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 120, 0x7C83);
#if MML2_REGION_JP
    PRIM_XY((SPRT *)packet, 0) = ((top + 272) << 16) | 256;
    PRIM_WH((SPRT *)packet) = GPU_WH(128, 40);
#else
    PRIM_XY((SPRT *)packet, 0) = ((top + 272) << 16) | 260;
    PRIM_WH((SPRT *)packet) = GPU_WH(120, 40);
#endif
    PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
    packet += GPU_PACKET_WORDS(SPRT);
#if MML2_REGION_JP
    if (title->difficultyCursor == 1)
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(128, 0, 0x7C80);
    else
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(128, 120, 0x7C83);
    PRIM_XY((SPRT *)packet, 0) = ((top + 312) << 16) | 272;
    PRIM_WH((SPRT *)packet) = GPU_WH(96, 40);
#else
    if (title->difficultyCursor == 1)
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 40, 0x7C80);
    else
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 160, 0x7C83);
    PRIM_XY((SPRT *)packet, 0) = ((top + 312) << 16) | 224;
    PRIM_WH((SPRT *)packet) = GPU_WH(192, 40);
#endif
    PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
    packet += GPU_PACKET_WORDS(SPRT);
    if (state->highestDifficultyCleared > 1) {
#if MML2_REGION_JP
        if (title->difficultyCursor == 2)
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 40, 0x7C80);
        else
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 160, 0x7C83);
        PRIM_XY((SPRT *)packet, 0) = ((top + 352) << 16) | 240;
        PRIM_WH((SPRT *)packet) = GPU_WH(160, 40);
#else
        if (title->difficultyCursor == 2)
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(120, 0, 0x7C80);
        else
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(120, 120, 0x7C83);
        PRIM_XY((SPRT *)packet, 0) = ((top + 352) << 16) | 256;
        PRIM_WH((SPRT *)packet) = GPU_WH(128, 40);
#endif
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
    }
    if (state->highestDifficultyCleared > 2) {
        if (title->difficultyCursor == 3)
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 80, 0x7C80);
        else
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 200, 0x7C83);
#if MML2_REGION_JP
        PRIM_XY((SPRT *)packet, 0) = ((top + 392) << 16) | 248;
        PRIM_WH((SPRT *)packet) = GPU_WH(160, 40);
#else
        PRIM_XY((SPRT *)packet, 0) = ((top + 392) << 16) | 216;
        PRIM_WH((SPRT *)packet) = GPU_WH(208, 40);
#endif
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
    }
    ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xA, 1, 0);
    ((DR_MODE *)packet)->code[1] = 0;
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
    packet += GPU_PACKET_WORDS(DR_MODE);
    PRIM_XY((SPRT *)packet, 0) = ((rcossin_tbl[(g_frameCounter << 6 & 0xfc0) * 2] >> 10) + DIFFICULTY_CURSOR_X) |
                                 ((title->difficultyCursor * 40 +
                                   (title->slideFrom - title->difficultyCursor) * title->slideFrames * 10 + 276 + top)
                                  << 16);
    PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(224, 0, 0x7C01);
    PRIM_WH((SPRT *)packet) = GPU_WH(32, 32);
    PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
    packet += GPU_PACKET_WORDS(SPRT);
    ot = &g_currentDrawBuffer->orderingTable[TITLE_ORDERING_TABLE_SLOT];
    g_nextPacket = packet;
    ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag =
        (((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag & 0xff000000) | (*ot & 0xffffff);
    *ot = (*ot & 0xff000000) | PACKET_ADDRESS(firstPacket);
}

/* 0x800AD308 */
/* Cycles through four demos. */
void WaitForInputOrStartDemo(TitleScreen *title)
{
    signed char step;
    GameplayState *state;
    step = title->stateData.bytes.phase;
    state = &g_gameplayState;
    switch (step) {
        case 0:
            if (g_screenFadeDirection != 0) {
                return;
            }
            if (g_discRequestFlags & DISC_REQUESTS_QUEUED) {
                return;
            }
            StartScreenFade(FADE_CLEAR, 0);
            title->fade = 0;
            title->stateData.bytes.phase++;
        case 1:
            title->fade += 2;
            if (title->fade > 128) {
                title->fade = 128;
                title->timer = (3 - g_ticksPerFrame) * 256;
                title->stateData.bytes.phase++;
            }
            DrawTitleBackground(title);
            DrawTitleText(title);
            break;
        case 2:
            DrawTitleBackground(title);
            DrawTitleText(title);
            title->timer--;
            if (title->timer == 0) {
                StartScreenFade(FADE_DIM_TO_BLACK_SLOW, 0);
                title->demoToggle = (title->demoToggle + 1) & 3;
                switch (title->demoToggle) {
                    case 0:
                        state->loadingSavedGame = 0;
                        state->startingLoadout = 0;
                        state->location.bytes.stage = 2;
                        state->location.bytes.area = 0;
                        state->storyProgress = 0;
                        state->sceneCommandCounter = 0;
                        state->region = 0;
                        state->savedPlayerBodyKind = 0;
                        state->difficulty = 1;
                        g_mainFlowStateAndPhase = 4;
                        RestartCurrentTask(MainFlowTaskLoop);
                        return;
                    case 1:
                        state->loadingSavedGame = 0;
                        state->startingLoadout = 2;
                        state->location.bytes.stage = 0x50;
                        state->location.bytes.area = 0;
                        state->storyProgress = 13;
                        state->sceneCommandCounter = 13;
                        state->region = 5;
                        state->savedPlayerBodyKind = 0;
                        state->difficulty = 1;
                        g_mainFlowStateAndPhase = 3;
                        RestartCurrentTask(MainFlowTaskLoop);
                        return;
                    case 2:
                        state->loadingSavedGame = 0;
                        state->startingLoadout = 3;
                        state->location.bytes.stage = 0x22;
                        state->location.bytes.area = 0;
                        state->storyProgress = 8;
                        state->sceneCommandCounter = 8;
                        state->region = 0;
                        state->savedPlayerBodyKind = 0;
                        state->difficulty = 1;
                        g_mainFlowStateAndPhase = 3;
                        RestartCurrentTask(MainFlowTaskLoop);
                        return;
                    case 3:
                        state->loadingSavedGame = 0;
                        state->startingLoadout = 4;
                        state->location.bytes.stage = 0x51;
                        state->location.bytes.area = 1;
                        state->storyProgress = 3;
                        state->sceneCommandCounter = 3;
                        state->region = 0;
                        state->savedPlayerBodyKind = 0;
                        state->difficulty = 1;
                        g_mainFlowStateAndPhase = 3;
                        RestartCurrentTask(MainFlowTaskLoop);
                        return;
                }
                return;
            }
            break;
    }
    if (g_controller0Pressed & (PAD_START | CONFIRM_BUTTON)) {
        ScreenFadeState *fade;
        PlaySound(SOUND_MENU_CONFIRM);
        fade = &g_screenFadeState;
        if (fade->direction <= 0 && *(uint16_t *)&fade->overlay != 0) {
            title->stateData.stateAndPhase = 2;
        } else {
            title->stateData.stateAndPhase = 0x102;
        }
        title->unusedExitWord = 0;
    }
    UpdateAndDrawActors();
}

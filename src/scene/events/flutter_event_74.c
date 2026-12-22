#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "diary_menu_drawing.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_event_74_steps.h"
#include "frame_counter.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "libgpu.h"
#include "main_disc.h"
#include "main_draw_commands.h"
#include "map_window_drawing.h"
#include "menu_data.h"
#include "menu_drawing_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "ps1_libgpu.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "texture_pages.h"
#include "units.h"
#include "world_units.h"

/* 0x800E78C8 */
void FlutterEvent74_ChooseDiaryEntry(EventScene *scene, DiaryMenu *menu)
{
    uint8_t entry;
    int result;
    uint32_t messageStatus;
    switch (menu->phase) {
        case 0:
            ResetMessageBox(1, 0);
            ResetMessageBox(2, 0);
            ResetMessageBox(3, 0);
            ResetMessageBox(4, 0);
            FlutterEvent74_BuildChoiceList(menu);
            menu->phase++;
        case 1:
            result = OpenMessageBox(4, g_rollDiaryMessages, MESSAGE_ROLL_DIARY_CHOOSE_ENTRY);
            if (result == -1) {
                break;
            }
            menu->phase++;
        case 2:
            result = OpenMessageBox(1, g_rollDiaryMessages, MESSAGE_ROLL_DIARY_BLANK_PANEL);
            if (result == -1) {
                break;
            }
            menu->phase++;
        case 3:
            messageStatus = GetMessageBoxStatus(1);
            if ((messageStatus & 4) != 0) {
                menu->phase++;
            }
            break;
        case 4:
            result = MoveShopMenuCursor((struct ShopMenu *)menu);
            entry = g_diaryMenuEntries[(uint32_t)menu->topRow + (uint32_t)menu->cursorRow];
            menu->chosenEntry = (uint16_t)(entry & 0x7f);
            if (result != 0) {
                if (menu->chosenEntry == 0x27) {
                    result = -1;
                }
                if (result > 0) {
                    ResetMessageBox(1, 0);
                    ResetMessageBox(4, 0);
                    DIARY_MENU_DATA(menu)->stateWord = 1;
                } else {
                    ResetMessageBox(1, 0);
                    ResetMessageBox(4, 0);
                    menu->phase = 6;
                }
            }
            break;
        case 6:
            result = GetMessageBoxStatus(1);
            if (result == 0) {
                EVENT_START_STEP(scene, 2);
            }
    }
    messageStatus = GetMessageBoxStatus(1);
    if ((messageStatus & 4) != 0) {
        FlutterEvent74_DrawChoiceList(menu);
    }
}

/* 0x800E770C */
void FlutterEvent74_StartDiary(EventScene *scene)
{
    DiaryMenuStateWord *menu = &g_diaryMenu;
    BeginEventSceneTimeline(g_flutterEvent74CameraScript, g_flutterEvent74Timeline);
    ResetSceneViewState();
    AdvanceEventSceneTimeline();
    ZeroWordRange(menu, &menu->menu.cursorSlide);
    EVENT_START_STEP(scene, 1);
}

/* 0x800E7774 */
void FlutterEvent74_RunDiaryUntilClosed(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        FlutterEvent74_RunCue(scene);
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800E7888 */
void FlutterEvent74_RunCue(EventScene *scene)
{
    uint8_t step = g_diaryMenu.menu.step;
    g_diaryMenuSteps[step](scene, &g_diaryMenu.menu);
}

/* 0x800E77C0 */
void FlutterEvent74_CloseDiaryAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            ResetMessageBox(1, 0);
            ResetMessageBox(2, 0);
            ResetMessageBox(3, 0);
            ResetMessageBox(4, 0);
            scene->phase++;
        case 1:
            ClearGameFlag(FLAG_FLUTTER_DIARY_REQUESTED);
            RestoreSceneControlLock();
            FinishEventScene();
            g_cameraMode = 2;
            g_waitingMessageBoxes &= ~1u;
            g_player.flags |= ENTITY_VISIBLE;
    }
}

/* 0x800E7AC4 */
void FlutterEvent74_ReadDiaryEntry(EventScene *scene, DiaryMenu *menu)
{
    /* The diary callback passes the scene as its unused first argument. */
    SaveGameplayState *state = &g_saveGameplayState;
    int i;
    uint8_t entry;
    switch (menu->phase) {
        case 0:
            ResetMessageBox(3, 0);
            menu->phase++;
        case 1:
            if (OpenMessageBox(3, g_rollDiaryMessages, menu->chosenEntry) == -1) {
                return;
            }
            menu->phase++;
        case 2:
            break;
        default:
            return;
    }
    if (GetMessageBoxStatus(3) == 0) {
        for (i = 0; i < 32; i++) {
            entry = state->rollDiaryEntries[i];
            if (entry == 0xff)
                break;
            if ((uint16_t)(entry & 0x7f) == menu->chosenEntry) {
                state->rollDiaryEntries[i] &= 0x7f;
                break;
            }
        }
        DIARY_MENU_DATA(menu)->stateWord = 0;
    }
}

/* 0x800E9E08 */
SceneWord g_flutterEvent74CameraScript[2] = {
    SCENE_AT_FRAME(0),
    SCENE_END,
};

/* 0x800E9E10 */
EventStep g_flutterEvent74Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, FlutterEvent74_RunCue),
    EVENT_END,
};

/* 0x800E8438 */
void FlutterEvent74_DrawMenuWindow(DiaryMenu *menu, short x, short y)
{
    uint32_t *primitive;
    uint32_t *orderingTable;
    short itemCount;
    short clampedItemCount;
    short count;
    int span;
    int y1;
    int thumbHeight;
    int slide;
    itemCount = menu->itemCount;
    clampedItemCount = menu->itemCount < 0 ? 0 : menu->itemCount;
    count = menu->visibleRows;
    y1 = y;
    span = (count - 2) * 16 + 8;
    primitive = g_nextPacket;
    orderingTable = &g_currentDrawBuffer->orderingTable[3];
    primitive[0] = PACKET_TAG(primitive + 2, 1);
    primitive[1] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
    primitive += 2;
    primitive[0] = PACKET_TAG(primitive + 5, 4);
    primitive[1] = 0x64808080;
    primitive[2] = (y1 << 16) | (x & 0xffff);
    primitive[3] = 0x7f5380f0;
    primitive[4] = 0x100008;
    primitive += 5;
    y1 += 16;
    primitive[0] = PACKET_TAG(primitive + 10, 9);
    primitive[1] = 0x2c808080;
    setClut((POLY_FT4 *)primitive, 304, 509);
    setTPage((POLY_FT4 *)primitive, 0, 0, 832, 0);
    setXYWH((POLY_FT4 *)primitive, x, y1, 8, span);
    setUVWH((POLY_FT4 *)primitive, 0xf0, 0x90, 8, 1);
    primitive += 10;
    primitive[0] = PACKET_TAG(primitive + 5, 4);
    primitive[1] = 0x64808080;
    primitive[2] = ((y1 + span) << 16) | (x & 0xffff);
    primitive[3] = 0x7f5398f0;
    primitive[4] = 0x100008;
    primitive += 5;
    slide = (signed char)menu->cursorSlide + (signed char)menu->scrollSlide;
    if (slide != 0) {
        if (slide < 0) {
            y1 = y + 8;
            primitive[0] = PACKET_TAG(primitive + 5, 4);
            primitive[1] = 0x64808080;
            primitive[2] = (y1 << 16) | (x & 0xffff);
            primitive[3] = 0x7f5380f8;
            primitive[4] = 0x80008;
            primitive += 5;
        } else {
            y1 = y + 16 + span;
            primitive[0] = PACKET_TAG(primitive + 5, 4);
            primitive[1] = 0x64808080;
            primitive[2] = (y1 << 16) | (x & 0xffff);
            primitive[3] = 0x7f5388f8;
            primitive[4] = 0x80008;
            primitive += 5;
        }
    }
    y1 = y + 16;
    if (itemCount <= 0) {
        thumbHeight = 0;
    } else if (count < clampedItemCount) {
        thumbHeight = (span * count + (clampedItemCount - 1)) / clampedItemCount;
        y1 += span * menu->topRow / clampedItemCount;
    } else {
        thumbHeight = span;
    }
    primitive[0] = *orderingTable | 0x9000000;
    primitive[1] = 0x2c808080;
    setClut((POLY_FT4 *)primitive, 304, 509);
    setTPage((POLY_FT4 *)primitive, 0, 0, 832, 0);
    setXYWH((POLY_FT4 *)primitive, x, y1, 7, thumbHeight);
    setUVWH((POLY_FT4 *)primitive, 0xf8, 0x90, 7, 1);
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    primitive += 10;
    g_nextPacket = primitive;
}

/* 0x800E7BD4 */
void FlutterEvent74_DrawChoiceList(DiaryMenu *menu)
{
    char active;
    uint8_t attr;
    ScreenRect clipRect;
    int y;
    uint32_t *packet;
    uint32_t *ot;
    int visibleCount;
    int i;
    int k;
    uint8_t entry;
    int x;
    if (DrawDiaryListUI(menu)) /* native UI */
        return; /* native UI */
    x = 94;
    y = 92;
    active = menu->active != 0;
    if ((signed char)menu->scrollSlide != 0 &&
        ((signed char)menu->scrollSlide >= 0 ? (signed char)menu->scrollSlide < 3
                                             : -(signed char)menu->scrollSlide < 3)) {
        if ((signed char)menu->scrollSlide > 0) {
            switch ((signed char)menu->scrollSlide % 3) {
                case 1:
                    y -= 10;
                    break;
                case 2:
                    y -= 5;
                    break;
            }
        } else {
            switch (-(signed char)menu->scrollSlide % 3) {
                case 1:
                    y -= 5;
                    break;
                case 2:
                    y -= 10;
                    break;
            }
        }
    }
    packet = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    packet[0] = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    if (menu->itemCount > 6) {
        visibleCount = 6;
    } else {
        visibleCount = menu->itemCount;
    }
    for (i = 0; i < visibleCount + 1; i++) {
        k = menu->topRow + i;
        if ((signed char)menu->scrollSlide < 0) {
            k--;
        }
        entry = g_diaryMenuEntries[k];
        attr = (entry >> 7) * 2;
        if (active) {
            attr |= 8;
        }
        ParseMessageScriptSegment((attr << 19) | ((y & 0x1ff) << 10) | ((x + 3) & 0x3ff), g_diaryEntryTitles,
                                  entry & 0x7f, 0x10);
        y += 16;
    }
    packet = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    clipRect.x = 82;
    clipRect.y = g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y + 91;
    clipRect.w = 276;
    clipRect.h = visibleCount * 16 - 1;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    packet[0] = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    if (menu->cursorRow != 0xff) {
        if (active) {
            x = 81;
            attr = 0x60;
        } else {
            x = g_diaryCursorBob[(g_frameCounter >> 1) % 16] + 81;
            attr = 0x80;
        }
        y = menu->cursorRow * 16 + 92;
        packet = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[3];
        GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
        GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(0x1f, 1, 0);
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        GPU_PACKET_FIELD(packet, SPRT, tag) = *ot | 0x04000000;
        GPU_PACKET_FIELD(packet, SPRT, r0) = GPU_SPRITE_COLOR | attr << 16 | attr << 8 | attr;
        GPU_PACKET_FIELD(packet, SPRT, x0) = PACK_XY(x, y);
        GPU_PACKET_FIELD(packet, SPRT, u0) = GPU_UV_CLUT(0xc0, 0x90, 0x7f3c);
        GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(12, 12);
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += GPU_PACKET_WORDS(SPRT);
        g_nextPacket = packet;
    }
    FlutterEvent74_DrawMenuWindow(menu, 234, 87);
}

/* 0x800E7FDC */
void FlutterEvent74_BuildChoiceList(DiaryMenu *menu)
{
    const SaveGameplayState *state = &g_saveGameplayState;
    int count = 0;
    unsigned int i = 32;
    while (i-- > 0) {
        uint8_t entry = state->rollDiaryEntries[i];
        if (entry != 0xFF)
            g_diaryMenuEntries[count++] = entry;
    }
    g_diaryMenuEntries[count++] = 0x27;
    menu->itemCount = count;
    menu->visibleRows = 6;
}

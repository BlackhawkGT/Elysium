#include "angles.h"
#include "audio_state.h"
#include "camera.h"
#include "colors.h"
#include "controller.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_spawn.h"
#include "equipment_page_controllers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "input_buttons_functions.h"
#include "item_ids.h"
#include "item_life_menu.h"
#include "items.h"
#include "main_thread_images.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sub_screen_tables.h"
#include "sulphur_bottom_deck_effect_data.h"
#include "texture_pages.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800504BC */
void AnimateMenuBoxesInTurn(SubScreenMenu *menu)
{
    PulseHighlightColor();
    if (menu->navigation.menu.screen == 2) {
        return;
    }
    if (menu->transition > 0) {
        switch (--menu->nextPage[3]) {
            case 4:
                menu->navigation.menu.innerStep = 2;
                return;
            case 3:
                menu->navigation.menu.subStep = 2;
                return;
            case 2:
                menu->navigation.menu.step = 2;
                return;
            case 1:
                menu->navigation.menu.page = 2;
                return;
            case 0:
                menu->navigation.menu.step = 0;
                menu->navigation.menu.subStep = 0;
                menu->navigation.menu.innerStep = 0;
                menu->savedCursor = menu->nextPage[2];
                menu->navigation.menu.screen = menu->nextPage[0];
                menu->navigation.menu.page = menu->nextPage[1];
                ResetAllMessageBoxes(1);
                SetMessageGlobalModeFlags(1);
                return;
        }
        return;
    }
    if (g_gameMode == 1) {
        return;
    }
    if (menu->transition == 0) {
        menu->transition--;
        return;
    }
    /* L2 and R2 turn the page. */
    if (menu->navigation.menu.screen > 2) {
        if (g_controller0Pressed & PAD_L2) {
            menu->transition = 1;
            menu->nextPage[2] = menu->navigation.menu.screen;
            menu->nextPage[2] %= 4;
            menu->nextPage[0] = 1;
            menu->nextPage[1] = 4;
            menu->nextPage[3] = 5;
        } else if (g_controller0Pressed & PAD_R2) {
            menu->transition = 1;
            menu->nextPage[2] = menu->navigation.menu.screen - 2;
            menu->nextPage[2] %= 4;
            menu->nextPage[0] = 1;
            menu->nextPage[1] = 4;
            menu->nextPage[3] = 5;
        }
    }
    if (!(g_controller0Pressed & PAD_SELECT)) {
        return;
    }
    menu->listFocused = 0;
    if (menu->navigation.menu.screen > 2) {
        menu->transition = 1;
        menu->nextPage[2] = 4;
        menu->nextPage[1] = 2;
        menu->nextPage[0] = 1;
        menu->nextPage[3] = 5;
        return;
    }
    if (menu->navigation.menu.screen != 1) {
        return;
    }
    menu->cursor = 6;
    menu->navigation.menu.screen = 1;
    menu->navigation.menu.page = 2;
}

/* 0x801DABDC */
void RunSpecialWeaponStatusMenu(SubScreenMenu *menu)
{
    int i;
    OrbitCenter origin;
    switch (menu->navigation.menu.step) {
        case 0:
            for (i = 0; i < 5; i++) {
                menu->barLengths[i] = 0;
                menu->oldBarLengths[i] = 0;
            }
            menu->barGrowth = 0;
            menu->transition = 0;
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            menu->shownWeapon = 0xff;
            menu->shownActor = 0;
            origin.v[0] = 0;
            origin.v[1] = 0;
            origin.v[2] = 0;
            FICameraCut(); /* frame interpolation */
            SetOrbitCamera(origin.v, 1024, 0, 0, 0);
            break;
        case 1:
            if (menu->navigation.menu.subStep == 0) {
                MoveMenuCursor(menu, 2);
                if (g_controller0Pressed & CONFIRM_BUTTON) {
                    menu->navigation.menu.step = g_specialWeaponMenuSteps[menu->cursor];
                    menu->navigation.menu.subStep = 0;
                    /* i stops at 18 when no special weapon (items 3 to 17) is owned. */
                    for (i = 3; i < 18; i++) {
                        if (IsGameFlagSet(i + ITEM_FLAG_BASE))
                            break;
                    }
                    switch (menu->navigation.menu.step) {
                        case 3:
                            if (g_equipmentPagePlayer->variant != 0)
                                OpenMessageBox(1, g_specialWeaponStatusMessages,
                                               MESSAGE_SPECIAL_WEAPON_LOCKED_FOR_CHARACTER);
                            else if (i == 18)
                                OpenMessageBox(1, g_specialWeaponStatusMessages, MESSAGE_SPECIAL_WEAPON_NONE_TO_SWAP);
                            else if (g_equipmentPagePlayer->carryFlags != 0 ||
                                     g_equipmentPagePlayer->action == PLAYER_ACTION_LIFT)
                                OpenMessageBox(1, g_specialWeaponStatusMessages,
                                               MESSAGE_SPECIAL_WEAPON_LOCKED_WHILE_LIFTING);
                            else
                                break;
                            menu->navigation.menu.step = 1;
                            menu->navigation.menu.subStep++;
                            break;
                        case 4:
                            if (i == 18) {
                                OpenMessageBox(1, g_specialWeaponStatusMessages,
                                               MESSAGE_SPECIAL_WEAPON_NONE_TO_EXAMINE);
                                menu->navigation.menu.step = 1;
                                menu->navigation.menu.subStep++;
                            }
                            break;
                    }
                }
            } else if (GetMessageBoxStatus(1) == 0) {
                menu->navigation.menu.subStep = 0;
            }
            break;
        case 2:
            break;
    }
    DrawCurrentEquipment(menu, 128, 54, 2, 0x701);
    DrawRatingBars(menu, 128, 114, (signed char)g_equipmentPagePlayer->equippedSpecialWeapon,
                   RATING_BARS_SPECIAL_WEAPON | RATING_BARS_WEAPON_LEVELS);
    if (menu->navigation.menu.step == 2) {
        ReturnToPreviousMenu(menu, 2);
        if (menu->shownActor != 0) {
            RemoveActor(menu->shownActor);
            menu->shownActor = 0;
        }
    }
}

/* 0x801D82E8 */
void ReturnToPreviousMenu(SubScreenMenu *menu, char depth)
{
    char *choice;
    signed char level = depth;
    if (level >= 1) {
        if ((signed char)menu->choicesSliding != 0) {
            menu->choicesSliding = 2;
        } else {
            menu->choicesSlideStep = 0;
        }
        choice = (char *)menu;
        do {
            level--;
            choice++;
        } while (level != 0);
        choice--;
        menu->savedCursor = (uint8_t)(*choice - 3);
        *choice = 1;
        choice[1] = 0;
    }
}

/* 0x801E2824 */
uint8_t g_specialWeaponMenuSteps[8] = { 3, 4, 2, 0, 3, 4, 0, 0 };

/* 0x801E27F0 */
Player *g_equipmentPagePlayer = &g_player;

/* 0x801DB31C */
void ChangeEquippedBodyPart(SubScreenMenu *menu)
{
    uint8_t bodyPart;
    uint8_t partId;
    int cursorResult;
    int step;
    step = (uint8_t)menu->navigation.menu.step - 3;
    /* The original has this do-nothing test. */
    if ((uint8_t)step == 0 || (uint8_t)step == 2) {
        cursorResult = 0;
    }
    bodyPart = step;
    DrawCurrentEquipment(menu, 128, 54, 1, 0x100 << bodyPart | 3);
    DrawPartsList(menu, 128, 82, 5, (uint8_t)step + 3,
                  PARTS_LIST_CURSOR | PARTS_LIST_DESCRIPTION | PARTS_LIST_EMPTY_ENTRY);
    step = menu->navigation.menu.subStep;
    switch (step) {
        case 0:
            ResetMenuCursor(menu);
            menu->choicesSliding = 0;
            menu->navigation.menu.subStep = 1;
            break;
        case 1:
            cursorResult = MoveListCursor(menu);
            if (cursorResult == 1) {
                PlaySoundAlways(SOUND_MENU_CONFIRM);
                menu->listFocused = 0;
                partId = g_menuList[menu->listCursor + menu->listTop];
                if (bodyPart == 0) {
                    g_equipmentPagePlayer->helmet = partId;
                } else if (bodyPart != 1) {
                    g_equipmentPagePlayer->shoes = partId;
                } else {
                    g_equipmentPagePlayer->armor = partId;
                    g_equipmentPagePlayer->armorStrength = g_armorStrengthLevels[partId];
                }
                /* Choosing a part also returns to the previous menu. */
            } else {
                if (cursorResult == -1) {
                    menu->navigation.menu.subStep = 2;
                }
                break;
            }
        case 2:
            ReturnToPreviousMenu(menu, 3);
            break;
    }
    menu->cursor = menu->savedCursor;
}

/* 0x801DB540 */
void RunBusterPartsMenu(SubScreenMenu *menu)
{
    short partCount;
    short i;
    short j;
    partCount = 0;
    switch (menu->navigation.menu.step) {
        case 0:
            for (i = 0; i < 32; i++) {
                if (g_equipmentPagePlayer->ownedBusterParts[i] == 0) {
                    break;
                }
                partCount++;
            }
            for (i = 0; i < partCount; i++) {
                if (IsGameFlagSet(g_equipmentPagePlayer->ownedBusterParts[i] +
                                  (ITEM_FLAG_BASE + ITEM_FIRST_BUSTER_PART)) == 0) {
                    for (j = i; j < partCount - 1; j++) {
                        g_equipmentPagePlayer->ownedBusterParts[j] = g_equipmentPagePlayer->ownedBusterParts[j + 1];
                    }
                    partCount--;
                    i--;
                    g_equipmentPagePlayer->ownedBusterParts[partCount] = 0;
                }
            }
            for (i = 1; i < 32; i++) {
                if (IsGameFlagSet(i + (ITEM_FLAG_BASE + ITEM_FIRST_BUSTER_PART)) != 0) {
                    for (j = 0; j < partCount; j++) {
                        if (g_equipmentPagePlayer->ownedBusterParts[j] == i) {
                            break;
                        }
                    }
                    if (j == partCount) {
                        g_equipmentPagePlayer->ownedBusterParts[partCount++] = i;
                        g_equipmentPagePlayer->ownedBusterParts[partCount] = 0;
                    }
                }
            }
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            break;
        case 1:
            MoveMenuCursor(menu, 2);
            if ((g_controller0Pressed & CONFIRM_BUTTON) != 0) {
                menu->navigation.menu.step = g_busterPartsMenuSteps[menu->cursor];
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
    }
    DrawCurrentEquipment(menu, 128, 54, 3, 0x702);
    DrawPartsList(menu, 128, 114, 3, 2, PARTS_LIST_HIDE_EQUIPPED);
    DrawRatingBars(menu, 16, 122, ITEM_MEGA_BUSTER, RATING_BARS_WEAPON_LEVELS);
}

/* 0x801DE220 */
void DrawBarriers(SubScreenMenu *menu, short x, short y)
{
    uint32_t *packet;
    uint32_t *ot;
    DrawMenuWindow(menu, x, y, 84, 48, 1);
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[4];
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FLAME_BARRIER)) {
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
        PRIM_RGBC((SPRT *)packet) = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
        PRIM_XY((SPRT *)packet, 0) = ((y + 8) << 16) | ((x + 8) & 0xffff);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 144, 0x7f12);
        PRIM_WH((SPRT *)packet) = GPU_WH(32, 32);
        packet += GPU_PACKET_WORDS(SPRT);
    }
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LIGHT_BARRIER)) {
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
        PRIM_RGBC((SPRT *)packet) = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
        PRIM_XY((SPRT *)packet, 0) = ((y + 8) << 16) | ((x + 44) & 0xffff);
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(32, 144, 0x7f12);
        PRIM_WH((SPRT *)packet) = GPU_WH(32, 32);
        packet += GPU_PACKET_WORDS(SPRT);
    }
    packet[0] = PACKET_TAG(PACKET_AT(*ot), 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 2;
    g_nextPacket = packet;
}

/* 0x801DBA04 */
void SelectNewBusterPart(SubScreenMenu *menu)
{
    uint8_t partIndex;
    uint8_t *busterStats;
    short i;
    int cursorResult;
    uint8_t equippedParts[3];
    partIndex = menu->navigation.menu.subStep - 3;
    for (i = 0; i < 3; i++) {
        equippedParts[i] = g_equipmentPagePlayer->busterParts[i];
    }
    busterStats = &g_equipmentPagePlayer->weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK];
    DrawCurrentEquipment(menu, 128, 54, 1, 0x100 << partIndex | 2);
    DrawPartsList(menu, 128, 82, 5, 2,
                  PARTS_LIST_CURSOR | PARTS_LIST_DESCRIPTION | PARTS_LIST_EMPTY_ENTRY | PARTS_LIST_HIDE_EQUIPPED);
    switch (menu->navigation.menu.innerStep) {
        case 0:
            menu->savedBusterStats[0] = busterStats[0];
            menu->savedBusterStats[1] = busterStats[1];
            menu->savedBusterStats[2] = busterStats[2];
            menu->savedBusterStats[3] = busterStats[3];
            menu->savedBusterStats[4] = busterStats[4];
            ResetMenuCursor(menu);
            menu->navigation.menu.innerStep = 1;
            equippedParts[partIndex] = g_menuList[menu->listCursor + menu->listTop];
            CalculateBusterRatings(menu, equippedParts);
            break;
        case 1:
            cursorResult = MoveListCursor(menu);
            equippedParts[partIndex] = g_menuList[menu->listCursor + menu->listTop];
            CalculateBusterRatings(menu, equippedParts);
            if (cursorResult == 1) {
                PlaySoundAlways(SOUND_MENU_CONFIRM);
                menu->listFocused = 0;
                g_equipmentPagePlayer->busterParts[partIndex] = equippedParts[partIndex];
                goto returnToMenu;
            } else if (cursorResult == -1) {
                menu->navigation.menu.innerStep = 2;
            }
            break;
        case 2:
            busterStats[0] = menu->savedBusterStats[0];
            busterStats[1] = menu->savedBusterStats[1];
            busterStats[2] = menu->savedBusterStats[2];
            busterStats[3] = menu->savedBusterStats[3];
            busterStats[4] = menu->savedBusterStats[4];
            goto returnToMenu;
    }
    goto drawRatings;
returnToMenu:
    ReturnToPreviousMenu(menu, 4);
drawRatings:
    DrawRatingBars(menu, 16, 122, ITEM_MEGA_BUSTER, RATING_BARS_SAVED_BUSTER | RATING_BARS_WEAPON_LEVELS);
}

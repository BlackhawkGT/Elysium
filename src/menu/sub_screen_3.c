#include "default_options.h"
#include "message_ids.h"
#include "player_struct.h"
#include "controller.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "menus.h"
#include "message_functions.h"
#include "scene_data.h"
#include "sub_screen_menu_state.h"
#include "sub_screen_page.h"
#include "items.h"
#include "sound_names.h"
#include "audio_voice_parameters.h"
#include "player_functions.h"
#include "message_flags.h"

/* 0x801E0264 */
void RestoreDefaultOptions(SubScreenMenu *menu)
{
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            break;
        case 1:
            OpenMessageBox(0, g_restoreDefaultsMessages, MESSAGE_RESTORE_DEFAULTS_CONFIRM);
            menu->navigation.menu.step = 4;
        case 4:
            if (GetMessageBoxStatus(0) == 0) {
                switch (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(0)) {
                    case 0:
                    case 2:
                        menu->navigation.menu.step = 2;
                        break;
                    case 1:
                        menu->navigation.menu.step = 3;
                        break;
                }
            }
            break;
        case 3: {
            GameplayState *settings = &g_gameplayState;
            settings->buttonSettings.values.analogButtonLayout = 0;
            settings->buttonSettings.values.buttonLayout = 0;
            settings->buttonSettings.values.invertLook = 0;
            settings->autoLockSettings.values.mainWeaponAutoLockOn = 0;
            settings->autoLockSettings.values.specialWeaponAutoLockOn = 0;
            settings->buttonSettings.values.vibrationOff = 0;
#if MML2_REGION_JP
            settings->messageRubyEnabled = 1;
#else
            settings->messageRubyEnabled = 0;
#endif
            settings->monoSound = 0;
            if (g_controller0.type == CONTROLLER_TYPE_ANALOG) {
                CopyDefaultButtonLayout(&g_player, 3);
            } else {
                CopyDefaultButtonLayout(&g_player, 0);
            }
            g_musicVolume = AUDIO_MAX_VOLUME;
            g_effectsVolume = AUDIO_MAX_VOLUME;
            g_screenPositionX = 0;
            g_screenPositionY = 0;
            SetDrawBufferScreenPosition(&g_drawBuffers[0]);
            SetDrawBufferScreenPosition(&g_drawBuffers[1]);
        }
        case 2:
            ReturnToPreviousMenu(menu, 2);
    }
    menu->cursor = menu->savedCursor;
}

/* 0x8004F478 */
void RunSubScreenMenu(SubScreenMenu *menu)
{
    Player *player = &g_player;
    int i;

    switch (menu->navigation.menu.page) {
        case 0:
            menu->navigation.menu.page = 1;
        case 1:
            MoveMenuCursor(menu, 1);
            if (g_controller0Pressed & (g_englishVersion ? PAD_CIRCLE : PAD_TRIANGLE))
            {
                if (player->specialWeaponMode != 0) {
                    menu->navigation.menu.page = 50;
                    menu->navigation.menu.step = 0;
                    break;
                }
            } else if (g_controller0Pressed & CONFIRM_BUTTON) {
                if (g_subScreenPages[menu->cursor] == 2) {
                    menu->navigation.menu.page = 2;
                } else {
                    menu->navigation.menu.page = 3;
                }
                break;
            } else if (g_controller0Pressed & CANCEL_BUTTON) {
                menu->cursor = 6;
                break;
            }
            break;
        case 2:
            RedrawLastFrame(menu);
            menu->navigation.menu.screen = 2;
            menu->navigation.menu.page = 0;
            break;
        case 3:
            if (g_discRequestFlags & DISC_REQUESTS_QUEUED) {
                break;
            }
            menu->navigation.menu.page = 4;
        case 4:
            LoadPageData(menu, menu->cursor + 1);
            menu->navigation.menu.page = 10;
        case 10:
            if (WaitForPageData(menu) != 0) {
                *(uint32_t *)&menu->navigation = 0;
                menu->navigation.menu.screen = g_subScreenPages[menu->cursor];
            }
            break;
        case 50:
            MoveMenuCursor(menu, 1);
            switch (menu->navigation.menu.step) {
                case 0:
                    menu->navigation.menu.step++;
                case 1:
                    for (i = 3; i < 18; i++) {
                        if (IsGameFlagSet(i + ITEM_FLAG_BASE) != 0) {
                            break;
                        }
                    }
                    if (i == 18) {
                        OpenMessageBox(1, g_specialWeaponStatusMessages, MESSAGE_SPECIAL_WEAPON_NONE_TO_SWAP);
                        menu->navigation.menu.step = 10;
                        break;
                    }
                    if (player->variant != 0) {
                        OpenMessageBox(1, g_specialWeaponStatusMessages, MESSAGE_SPECIAL_WEAPON_LOCKED_FOR_CHARACTER);
                        menu->navigation.menu.step = 10;
                        break;
                    }
                    if (player->carryFlags != 0 || player->action == PLAYER_ACTION_LIFT) {
                        OpenMessageBox(1, g_specialWeaponStatusMessages, MESSAGE_SPECIAL_WEAPON_LOCKED_WHILE_LIFTING);
                        menu->navigation.menu.step = 10;
                        break;
                    }
                    menu->navigation.menu.step++;
                case 2:
                    if (player->specialWeaponAllowed != 0) {
                        player->specialWeaponAllowed = 0;
                    } else {
                        player->specialWeaponAllowed = 1;
                    }
                    SelectSpecialWeaponMode(player->specialWeaponMode);
                    PlaySoundAlways(SOUND_MENU_CONFIRM);
                    menu->navigation.menu.page = 1;
                    menu->navigation.menu.step = 0;
                    break;
                case 10:
                    if (GetMessageBoxStatus(1) == 0) {
                        menu->navigation.menu.page = 1;
                        menu->navigation.menu.step = 0;
                    }
            }
    }
    DrawSubScreenMenu(menu);
}

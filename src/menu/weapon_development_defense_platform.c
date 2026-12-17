#include "angles.h"
#include "dialogue_event.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menus.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player.h"
#include "player_animation_weapon_tables.h"
#include "quiz.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "state_tables.h"
#include "townsperson.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sub_screen_page.h"
#include "weapon_development_scene.h"
#include "message_functions.h"
#include "player_struct.h"
#include "stage_event_state.h"
#include "player_weapon_loading.h"
#include "gameplay_transition_calls.h"
#include "message_data.h"
#include "weapon_development_weapon_list.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity_spawn.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "minimap_runtime_state.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage57_scene.h"
#include "stage_functions.h"
#include "units.h"
#include "world_units.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"

/* 0x800F3878 */
void StartDefensePlatformCWeaponDevelopmentEvent(EventScene *scene)
{
    Player *player = &g_player;
    WeaponDevelopmentMenu *menu = &g_defensePlatformCWeaponDevelopmentMenu;
    StageEventState *stage;
    uint8_t phase;
    int busy;
    phase = scene->phase;
    switch (phase) {
        case 0:
            WeaponDevelopment_RedrawLastFrame();
            scene->phase++;
        case 1:
            StartScreenFade(FADE_WIPE_FROM_LEFT, 0);
            ResetAllMessageBoxes(1);
            SetMessageGlobalModeFlags(3);
            player->controlLock = 0;
            player->invincible = 0;
            g_dialogueEvent.active = 0;
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            ZeroWordRange(menu, LAST_WORD(menu->preview));
            stage = &g_stageEventEntityTable.event;
            menu->savedSpecialWeapon = player->equippedSpecialWeapon;
            menu->savedPlayerPosition[0] = player->position.components.x.parts.units;
            menu->previewModel = -1;
            menu->preview = 0;
            menu->savedPlayerPosition[1] = player->position.components.y.parts.units;
            menu->savedPlayerPosition[2] = player->position.components.z.parts.units;
            menu->savedPlayerHeading = player->rotation.heading;
            if (stage->entities[1].bytes != 0 && stage->entities[1].body->type != 0x60) {
                stage->entities[1].bytes = 0;
            }
            scene->phase++;
            break;
        case 2:
            break;
        default:
            return;
    }
    busy = TryEnterPlayerEventState();
    if (busy == 0) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xff300000;
        player->position.components.y.value = 0xf8000000;
        player->position.components.z.value = 0xfa000000;
        player->rotation.heading = 0;
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
        BeginEventSceneTimeline(g_defensePlatformCWeaponDevelopmentCameraScript,
                                g_defensePlatformCWeaponDevelopmentTimeline);
        EVENT_START_STEP(scene, 1);
    }
}

/* 0x800F00A0 */
void DefensePlatformCWeaponDevelopmentEvent_RunMenu(EventScene *scene)
{
    uint8_t step = g_defensePlatformCWeaponDevelopmentMenu.progress.menu.page;
    g_weaponDevelopmentMenuPages[step](scene, &g_defensePlatformCWeaponDevelopmentMenu);
}

/* 0x800EAFB4 */
void WeaponDevelopmentMenu_BrowseWeapons(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    short item;
    int choice;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            ResetMessageBox(0, 0);
            ResetMessageBox(2, 0);
            ResetMessageBox(1, 0);
            BuildWeaponDevelopmentItemList(menu, DEVELOPMENT_LIST_WEAPONS);
            UpdateListCursorInput(menu);
            if (menu->counts.bytes.itemCount <= 0) {
                menu->rows.bytes.cursorRow = -1;
            }
            menu->rows.bytes.cursorRow = 0;
            menu->rows.bytes.topRow = 0;
            menu->movement.slides = 0;
            menu->previewModel = -1;
            menu->weaponItem =
                g_weaponDevelopmentItems[(signed char)menu->rows.bytes.topRow + menu->rows.bytes.cursorRow];
            menu->progress.menu.phases.bytes.phase++;
        case 1:
            choice = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CHOOSE_WEAPON);
            if (choice == -1) {
                break;
            }
            menu->progress.menu.phases.bytes.phase++;
        case 2:
            choice = OpenMessageBox(1, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_BLANK_PANEL);
            if (choice == -1) {
                break;
            }
            menu->progress.menu.phases.bytes.phase++;
        case 3:
            BuildWeaponDevelopmentItemList(menu, DEVELOPMENT_LIST_WEAPONS);
            choice = UpdateListCursorInput(menu);
            item = g_weaponDevelopmentItems[(signed char)menu->rows.bytes.topRow + menu->rows.bytes.cursorRow];
            menu->weaponItem = item;
            if (choice == 0) {
                break;
            }
            if (item == ITEM_LIST_END) {
                choice = -1;
            }
            if (choice > 0) {
                menu->progress.menu.pageStep = 1;
                menu->progress.menu.phases.bytes.phase = 0;
                return;
            }
            menu->progress.menu.phases.bytes.phase = 10;
            return;
        case 10:
            ResetMessageBox(0, 0);
            ResetMessageBox(1, 0);
            menu->progress.steps = 0;
    }
}

/* 0x800F3A6C */
void FinishDefensePlatformCWeaponDevelopmentEvent(EventScene *scene)
{
    WeaponDevelopmentMenu *menu = &g_defensePlatformCWeaponDevelopmentMenu;
    Player *player = &g_player;
    uint8_t phase;
    phase = scene->phase;
    switch (phase) {
        case 0:
            ClearGameFlag(FLAG_WEAPON_DEVELOPMENT_REQUESTED);
            player->equippedSpecialWeapon = menu->savedSpecialWeapon;
            SelectSpecialWeaponMode(player->specialWeaponMode);
            LoadSpecialWeaponStats(1);
            RefreshSceneDatSelection();
            scene->phase++;
            break;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                player->appliedTint = 0;
                LoadSpecialWeaponStats(1);
                ResetAllMessageBoxes(0);
                SetMessageGlobalModeFlags(0);
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = menu->savedPlayerPosition[0] << 16;
                player->position.components.y.value = menu->savedPlayerPosition[1] << 16;
                player->position.components.z.value = menu->savedPlayerPosition[2] << 16;
                player->rotation.heading = menu->savedPlayerHeading;
                scene->phase++;
                return;
            }
            break;
        case 2:
            StartScreenFade(FADE_WIPE_FROM_RIGHT, 0);
            player->flags |= ENTITY_VISIBLE;
            g_secondStageEntity.body->rotation.heading = 2048;
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            FinishEventScene();
            break;
    }
}

/* 0x800EBE4C */
void WeaponDevelopmentMenu_CombineItems(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    ItemCombination *combination;
    int index;
    int messageId;
    int opened;
    int found = 0;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            index = 0;
            for (combination = g_itemCombinations; combination->result != -1;
                 combination = &g_itemCombinations[index++]) {
                if (menu->combineItem == combination->firstItem) {
                    menu->partnerItem = combination->secondItem;
                    menu->combineMessage = combination->messageForFirst;
                    found = 1;
                    break;
                }
                if (menu->combineItem == combination->secondItem) {
                    menu->partnerItem = combination->firstItem;
                    menu->combineMessage = combination->messageForSecond;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                menu->progress.menu.phases.bytes.phase = 50;
                break;
            }
            menu->combinationKind = combination->kind;
            menu->resultItem = combination->result;
            if (menu->combinationKind == 2) {
                menu->combineMessage = combination->messageForSecond;
            }
            if (menu->partnerItem != -1 && IsGameFlagSet(menu->partnerItem) == 0) {
                menu->progress.menu.phases.bytes.phase = 40;
                break;
            }
            menu->progress.menu.phases.bytes.phase = 10;
            break;
        case 10:
            ResetMessageBox(4, 0);
            ResetMessageBox(2, 0);
            menu->progress.menu.phases.bytes.phase++;
        case 11:
            switch (menu->combinationKind) {
                case 1:
                    g_messageBoxes[4].itemValue = menu->resultItem;
                    messageId = 0x11;
                    break;
                case 2:
                    g_messageBoxes[4].itemValue = menu->resultItem;
                    messageId = menu->combineMessage;
                    break;
                default:
                    g_messageBoxes[4].itemValue = menu->partnerItem;
                    messageId = 0xF;
                    break;
            }
            opened = OpenMessageBox(4, g_weaponDevelopmentMessages, messageId);
            if (opened != -1) {
                if (menu->combinationKind == 2) {
                    menu->progress.menu.phases.bytes.phase = 14;
                    break;
                }
                menu->progress.menu.phases.bytes.phase++;
            }
            break;
        case 12:
            if (GetMessageBoxStatus(4) == 0) {
                if ((g_messageGlobalFlagsUpper16 & 0xF) == 0) {
                    menu->progress.menu.phases.bytes.phase++;
                } else if ((g_messageGlobalFlagsUpper16 & 0xF) < 3) {
                    menu->progress.menu.phases.bytes.phase = 30;
                }
            }
            break;
        case 13:
            switch (menu->combinationKind) {
                case 1:
                case 3:
                    messageId = 0x18;
                    break;
                default:
                    messageId = 0x17;
                    break;
            }
            g_messageBoxes[4].itemValue = menu->resultItem;
            opened = OpenMessageBox(4, g_weaponDevelopmentMessages, messageId);
            if (opened == -1)
                break;
            menu->progress.menu.phases.bytes.phase++;
        case 14:
            if (GetMessageBoxStatus(4) == 0) {
                SetGameFlag(menu->resultItem);
                ClearGameFlag(menu->combineItem);
                if (menu->partnerItem >= 0) {
                    ClearGameFlag(menu->partnerItem);
                }
                menu->progress.menu.phases.bytes.phase = 30;
            }
            break;
        case 30:
            menu->progress.menu.pageStep = 0;
            menu->progress.menu.phases.bytes.phase = 3;
            break;
        case 40:
            ResetMessageBox(4, 0);
            menu->progress.menu.phases.bytes.phase++;
        case 41:
            g_messageBoxes[4].itemValue = menu->partnerItem;
            opened = OpenMessageBox(4, g_weaponDevelopmentMessages, menu->combineMessage);
            if (opened == -1)
                break;
            menu->progress.menu.phases.bytes.phase++;
        case 42:
            if (GetMessageBoxStatus(4) == 0) {
                menu->progress.menu.phases.bytes.phase = 30;
            }
            break;
        case 50:
            ResetMessageBox(4, 0);
            menu->progress.menu.phases.bytes.phase++;
        case 51:
            opened = OpenMessageBox(4, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CANNOT_DEVELOP);
            if (opened == -1)
                break;
            menu->progress.menu.phases.bytes.phase++;
        case 52:
            if (GetMessageBoxStatus(4) == 0) {
                menu->progress.menu.phases.bytes.phase = 30;
            }
            break;
    }
}

#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "card_menu_status.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_weapon_stats.h"
#include "game_bin_functions.h"
#include "game_flag_load.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "gameplay_state.h"
#include "gameplay_transition_calls.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "libgpu.h"
#include "linked_entity_watcher.h"
#include "load_game_menu.h"
#include "long_vector_views.h"
#include "main_memory_card_io.h"
#include "main_video_task.h"
#include "math_macros.h"
#include "menu_data.h"
#include "menu_drawing_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "message_window.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_animation_weapon_tables.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "player_weapon_loading.h"
#include "quiz.h"
#include "render_functions.h"
#include "save_data.h"
#include "save_data_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "ps1_libgpu.h"
#include "sound_names.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sub_screen_page.h"
#include "townsperson.h"
#include "units.h"
#include "weapon.h"
#include "weapon_development_scene.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"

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

/* 0x800F3BCC */
void DefensePlatformCWeaponDevelopmentEvent_TurnActor(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cuePhase == 0) {
        g_secondStageEntity.body->rotation.heading = 2264;
        player->flags &= ~ENTITY_VISIBLE;
        scene->cuePhase++;
    }
    if ((signed char)g_screenFadeDirection == 0) {
        scene->cuePhase = 0;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800EAEEC */
void WeaponDevelopmentMenu_RunWeaponListPage(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    int item;
    uint32_t messageBoxStatus;
    g_weaponDevelopmentMenuWeaponListSteps[menu->progress.menu.pageStep](scene, menu);
    WeaponDevelopmentMenu_DrawItemList(menu, 16, 56, 3, 0);
    WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem, 0);
    if (menu->rows.bytes.cursorRow != 0xff) {
        messageBoxStatus = GetMessageBoxStatus(1);
        if ((messageBoxStatus & 4) != 0 && (item = menu->weaponItem) >= 0) {
            OpenMessageBox(2, g_itemDescriptions,
                           item >= ITEM_FLAG_BASE ? (short)(menu->weaponItem - ITEM_FLAG_BASE) : item);
        }
    }
}

/* Selecting the empty-item marker forces a cancel. */
/* 0x800EBC7C */
void WeaponDevelopmentMenu_BrowseCombineItems(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    int choice;
    short itemId;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            ResetMessageBox(1, 0);
            ResetMessageBox(0, 0);
            menu->rows.bytes.cursorRow = 0;
            menu->rows.bytes.topRow = 0;
            menu->movement.slides = 0;
            BuildWeaponDevelopmentItemList(menu, DEVELOPMENT_LIST_PARTS);
            UpdateListCursorInput(menu);
            if (menu->counts.bytes.itemCount <= 0) {
                menu->rows.bytes.cursorRow = 0xff;
            }
            menu->combineItem =
                g_weaponDevelopmentItems[(signed char)menu->rows.bytes.topRow + menu->rows.bytes.cursorRow];
            menu->progress.menu.phases.bytes.phase++;
        case 1:
            choice = OpenMessageBox(1, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_BLANK_PANEL);
            if (choice == -1)
                break;
            menu->progress.menu.phases.bytes.phase++;
        case 2:
            choice = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CHOOSE_ITEM);
            if (choice == -1)
                break;
            menu->progress.menu.phases.bytes.phase++;
        case 3:
            BuildWeaponDevelopmentItemList(menu, DEVELOPMENT_LIST_PARTS);
            choice = UpdateListCursorInput(menu);
            itemId = g_weaponDevelopmentItems[(signed char)menu->rows.bytes.topRow + menu->rows.bytes.cursorRow];
            menu->combineItem = itemId;
            if (choice != 0) {
                if (itemId == ITEM_LIST_END)
                    choice = -1;
                if (choice > 0) {
                    menu->progress.menu.pageStep = 1;
                    menu->progress.menu.phases.bytes.phase = 0;
                    return;
                }
                menu->progress.menu.phases.bytes.phase = 10;
                return;
            }
            break;
        case 10:
            ResetMessageBox(0, 0);
            ResetMessageBox(1, 0);
            menu->progress.steps = 0;
    }
}

/* 0x800F3A0C */
WeaponDevelopmentMenuStep g_weaponDevelopmentMenuWeaponListSteps[2] = {
    WeaponDevelopmentMenu_BrowseWeapons,
    WeaponDevelopmentMenu_ReadChoice,
};

/* 0x800EC1E0 */
int UpdateListCursorInput(WeaponDevelopmentMenu *list)
{
    signed char slide;
    short newRow;
    short newTop;
    signed char d;
    int clicked; /* native UI */
    slide = list->movement.bytes.cursorSlide;
    if (slide != 0) {
        if (slide > 0) {
            list->movement.bytes.cursorSlide--;
        } else {
            list->movement.bytes.cursorSlide++;
        }
        return 0;
    }
    if (list->movement.bytes.scrollSlide != 0) {
        if (ABS(list->movement.bytes.scrollSlide) < 3) {
            if (list->movement.bytes.scrollSlide > 0) {
                if ((--list->movement.bytes.scrollSlide) == 0) {
                    list->rows.bytes.topRow++;
                }
            } else {
                if ((++list->movement.bytes.scrollSlide) == 0) {
                    list->rows.bytes.topRow--;
                }
            }
            return 0;
        }
        if (list->movement.bytes.scrollSlide > 0) {
            list->movement.bytes.scrollSlide -= 3;
            list->rows.bytes.topRow++;
        } else {
            list->movement.bytes.scrollSlide += 3;
            list->rows.bytes.topRow--;
        }
        return 0;
    }
    if (g_controller0Pressed & CANCEL_BUTTON) {
        PlaySound(SOUND_MENU_CANCEL);
        return -1;
    }
    if (list->counts.bytes.itemCount == 0) {
        list->rows.bytes.cursorRow = 0xff;
        return 0;
    }
    if ((signed char)list->rows.bytes.topRow + list->counts.bytes.visibleRows > list->counts.bytes.itemCount) {
        if ((signed char)list->rows.bytes.topRow > 0) {
            list->rows.bytes.topRow -=
                (signed char)list->rows.bytes.topRow + list->counts.bytes.visibleRows - list->counts.bytes.itemCount;
            if ((signed char)list->rows.bytes.topRow < 0) {
                d = list->rows.bytes.topRow;
                list->rows.bytes.topRow = 0;
                list->rows.bytes.cursorRow -= d;
                if (list->rows.bytes.cursorRow >= list->counts.bytes.itemCount) {
                    list->rows.bytes.cursorRow = list->counts.bytes.itemCount - 1;
                }
            }
        } else if (list->rows.bytes.cursorRow >= list->counts.bytes.itemCount) {
            list->rows.bytes.cursorRow = list->counts.bytes.itemCount - 1;
        }
    }
    newRow = list->rows.bytes.cursorRow;
    newTop = (signed char)list->rows.bytes.topRow;
    if ((g_controller0.held & PAD_R1) == 0 || (g_controller0.held & PAD_L1) == 0) {
        if (g_controller0.repeat & PAD_R1) {
            if (newRow == list->counts.bytes.visibleRows - 1) {
                newTop = list->counts.bytes.visibleRows + newTop - 1;
            } else {
                newRow = list->counts.bytes.visibleRows - 1;
            }
        }
        if (g_controller0.repeat & PAD_L1) {
            if (newRow == 0) {
                newTop += 1 - list->counts.bytes.visibleRows;
            } else {
                newRow = 0;
            }
        }
    }
    if (g_controller0.repeat & PAD_UP) {
        newRow--;
    }
    if (g_controller0.repeat & PAD_DOWN) {
        newRow++;
    }
    clicked = ListPointer(list, &newRow, &newTop); /* native UI */
    if (newTop < 0) {
        newRow = 0;
        newTop = 0;
    }
    if (newRow < 0) {
        if (newRow + newTop < 0) {
            newTop = 0;
        } else {
            newTop--;
        }
        newRow = 0;
    }
    if (list->counts.bytes.itemCount > list->counts.bytes.visibleRows) {
        if (newRow + newTop >= list->counts.bytes.itemCount) {
            newRow = list->counts.bytes.visibleRows - 1;
            newTop = list->counts.bytes.itemCount - newRow - 1;
        } else if (newRow >= list->counts.bytes.visibleRows) {
            newRow = list->counts.bytes.visibleRows - 1;
            newTop++;
        }
    } else {
        newTop = 0;
        if (newRow >= list->counts.bytes.itemCount) {
            newRow = list->counts.bytes.itemCount - 1;
        }
    }
    if (newRow != list->rows.bytes.cursorRow || newTop != (signed char)list->rows.bytes.topRow) {
        if (newRow != list->rows.bytes.cursorRow) {
            list->movement.bytes.cursorSlide = newRow - list->rows.bytes.cursorRow;
            list->rows.bytes.cursorRow = newRow;
        } else {
            list->movement.bytes.scrollSlide = newTop - (signed char)list->rows.bytes.topRow;
            d = list->movement.bytes.scrollSlide;
            if (ABS(d) > 1) {
                d = list->movement.bytes.scrollSlide * 3;
            } else {
                d = list->movement.bytes.scrollSlide * 2;
            }
            list->movement.bytes.scrollSlide = d;
        }
        PlaySound(SOUND_MENU_CURSOR);
        return 0;
    }
    if ((g_controller0Pressed & CONFIRM_BUTTON) || clicked) { /* native UI */
        PlaySound(SOUND_MENU_CONFIRM);
        return 1;
    }
    return 0;
}

/* 0x800EC610 */
void BuildWeaponDevelopmentItemList(WeaponDevelopmentMenu *menu, int mode)
{
    int count;
    int i;
    int firstFlag;
    int start;
    count = 0;
    if (mode == DEVELOPMENT_LIST_PARTS) {
        start = 8;
        mode = 0x38;
        firstFlag = 0x400;
        menu->counts.bytes.visibleRows = 6;
    } else {
        start = 3;
        mode = 0x14;
        firstFlag = ITEM_FLAG_BASE;
        menu->counts.bytes.visibleRows = 3;
    }
    for (i = start; i < mode; i++) {
        if (IsGameFlagSet(firstFlag + i) != 0) {
            g_weaponDevelopmentItems[count] = firstFlag + i;
            count++;
        }
    }
    g_weaponDevelopmentItems[count++] = ITEM_LIST_END;
    menu->counts.bytes.itemCount = count;
}

/* The card is read asynchronously before the save data is checked. */
/* 0x800B0AE8 */
void LoadGameMenu_LoadSave(LoadGameMenu *menu, MainMemoryCardState *card)
{
    SaveData *save = &g_saveBuffer;
    uint32_t openResult;
    switch (menu->progress.bytes.phase) {
        case 0:
            ResetMessageBox(2, 0);
            menu->progress.bytes.phase = 2; break; /* save list */
            menu->progress.bytes.phase++;
        case 1:
            openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_LOADING);
            if (openResult == -1) {
                break;
            }
            menu->progress.bytes.phase++;
        case 2:
            if (g_memoryCardStatus) {
                menu->flagData.flagsLow |= 4;
                menu->progress.bytes.phase++;
            }
            break;
        case 3:
            if (BeginSaveFileRead(card, menu->selection.cardAndSave.slot, save, 3072) != -1) {
                menu->progress.bytes.phase++;
            }
            break;
        case 4:
            if (!FinishMemoryCardTransfer(card)) {
                break;
            }
            ResetMessageBox(2, 0);
            menu->progress.bytes.phase++;
        case 5:
            if (VerifySaveChecksum(save, 0) != 0) {
                menu->progress.bytes.step = 2;
                menu->progress.bytes.phase = 3;
                menu->progress.bytes.subPhase = 0;
                menu->progress.bytes.unusedErrorByte = 0;
                break;
            }
            menu->progress.bytes.phase++;
            break;
        case 6:
            openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_LOAD_DONE);
            if (openResult != -1) {
                menu->progress.bytes.phase++;
            }
            break;
        case 7:
            if ((GetMessageBoxStatus(2) & 4) != 0) {
                menu->flagData.flagsLow |= LOAD_GAME_MENU_LOADED;
                menu->progress.steps = 1;
            }
            break;
    }
    UpdateCardMenuStatus_Demo(menu, card);
}

/* 0x800EE5C8 */
void FinishFlutterWeaponDevelopmentEvent(EventScene *scene)
{
    WeaponDevelopmentMenu *menu = &g_flutterWeaponDevelopmentMenu;
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            ClearGameFlag(FLAG_WEAPON_DEVELOPMENT_REQUESTED);
            player->equippedSpecialWeapon = menu->savedSpecialWeapon;
            SelectSpecialWeaponMode(player->specialWeaponMode);
            LoadSpecialWeaponStats(1);
            RefreshSceneDatSelection();
            scene->phase++;
            return;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) != 0) {
                return;
            }
            player->appliedTint = 0;
            LoadSpecialWeaponStats(1);
            transition->posX = menu->savedPlayerPosition[0];
            transition->posY = menu->savedPlayerPosition[1];
            transition->state = 1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 4;
            transition->area = 0;
            transition->posZ = menu->savedPlayerPosition[2];
            transition->angle = menu->savedPlayerHeading;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            ResetMessageBox(1, 0);
            SetMessageGlobalModeFlags(0);
            scene->phase++;
        case 2: {
            signed char *transitionState = &transition->state;
            if (*transitionState == 2) {
                (*transitionState)++;
                scene->phase++;
                return;
            }
        } break;
        case 3:
            if (transition->state == 0) {
                StartScreenFade(FADE_WIPE_FROM_RIGHT, 0);
                player->flags |= ENTITY_VISIBLE;
                RestoreSceneControlLock();
                FinishEventScene();
            }
    }
}

/* 0x800EB370 */
void WeaponDevelopmentMenu_BrowseUpgrades(struct EventScene *scene, WeaponDevelopmentMenu *menu)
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
            choice = OpenMessageBox(1, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_BLANK_PANEL);
            if (choice == -1) {
                break;
            }
            menu->progress.menu.phases.bytes.phase++;
        case 2:
            choice = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CHOOSE_UPGRADE_WEAPON);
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
            } else {
                menu->progress.menu.phases.bytes.phase = 10;
            }
            break;
        case 10:
            ResetMessageBox(0, 0);
            ResetMessageBox(1, 0);
            menu->progress.steps = 0;
    }
    WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem, 0);
    if (menu->rows.bytes.cursorRow != 0xff && (GetMessageBoxStatus(1) & 4) != 0) {
        item = menu->weaponItem;
        if (item >= 0) {
            OpenMessageBox(2, g_itemDescriptions,
                           item >= ITEM_FLAG_BASE ? (short)(menu->weaponItem - ITEM_FLAG_BASE) : item);
        }
    }
}

/* 0x800F34B0 */
void DrawWeaponPreviewInset(uint8_t *preview, int x, int y, int z)
{
    uint32_t *packet;
    uint32_t *ot;
    uint32_t *slot;
    ScreenRect rect = { 136, 96, 48, 48 };
    LongVector rotated;
    short point[3];
    short depth;
    Camera *camera = &g_cameraState;
    int left;
    int top;

    left = x - 58;
    top = y + 4;
    depth = 0;
    rotated = RotateVectorYXZ((EntityRotation *)&camera->rotation, g_weaponPreviewInsetPoint.x << 4,
                              g_weaponPreviewInsetPoint.y << 4, g_weaponPreviewInsetPoint.z << 4);
    point[0] = (short)camera->position.x + (rotated.x >> 16);
    point[1] = (short)camera->position.y + (rotated.y >> 16);
    point[2] = (short)camera->position.z + (rotated.z >> 16);
    ProjectRenderVector(point, 0, &depth);
    if (depth > 10) {
        depth -= 10;
    }
    packet = (uint32_t *)(*(DR_MOVE **)&g_nextPacket)++;
    rect.y += g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y;
    ot = g_orderingTable + depth;
    SetDrawMove((DR_MOVE *)packet, &rect, 768, 128);
    packet[0] = *ot | 0x5000000;
    *ot = PACKET_ADDRESS(packet);
    if (DrawWeaponPreviewUI(left, top)) /* native UI */
        return; /* native UI */
    packet = g_nextPacket;
    slot = &g_currentDrawBuffer->orderingTable[2];
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = 0xe100010c;
    packet += 2;
    packet[0] = PACKET_TAG(PACKET_AT(*slot), 4);
    packet[1] = 0x64808080;
    packet[2] = (top << 16) | (left & 0xffff);
    packet[3] = 0x7f118000;
    packet[4] = 0x300030;
    *slot = PACKET_ADDRESS(g_nextPacket);
    packet += 5;
    g_nextPacket = packet;
}

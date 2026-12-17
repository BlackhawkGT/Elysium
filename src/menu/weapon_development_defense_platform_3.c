#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menus.h"
#include "message_ids.h"
#include "message_window.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "load_game_menu.h"
#include "effects_small.h"
#include "game_flag_load.h"
#include "main_memory_card_io.h"
#include "message_data.h"
#include "minimap_runtime_state.h"
#include "save_data.h"
#include "save_data_functions.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "area_transition.h"
#include "player_struct.h"
#include "player_weapon_loading.h"
#include "gameplay_transition_calls.h"
#include "message_functions.h"
#include "weapon_development_scene.h"
#include "card_menu_status.h"
#include "game_bin_functions.h"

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

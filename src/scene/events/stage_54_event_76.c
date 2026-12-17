#include "load_game_menu.h"
#include "clear_time_card_status.h"
#include "menus.h"
#include "message_ids.h"
#include "screen_fade_state.h"
#include "colors.h"
#include "dialogue_event.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_functions.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "townsperson.h"
#include "weapon.h"
#include "world_functions.h"
#include "message_data.h"
#include "minimap_runtime_state.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "event_scene_views.h"
#include "scene_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "clear_time_screen.h"
#include "gameplay_state.h"
#include "main_memory_card_io.h"
#include "clear_time_save.h"
#include "load_game_card_scan.h"
#include "scene_script.h"
#include "main_memory_card.h"
#include "save_game_menu_status.h"
#include "main_memory_card_file_list.h"
#include "save_data_functions.h"
#include "game_flag_load.h"
#include "card_menu_status.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_task_switch.h"
#include "main_video_task.h"
#include "message_flags.h"
#include "load_game_screen.h"


/* Where the save written after the ending is built. */
#define g_clearSaveBuffer (*(SaveData *)FILE_MEMORY(0x8010FC00))

/* 0x800EF3F8 */
void Stage54Event76_FadeOutAndRestartMainFlow(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            ResetAllMessageBoxes(1);
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            scene->phase++;
        case 1:
            if (g_screenFadeDirection == 0) {
                g_playerFlags |= (ENTITY_ACTIVE | ENTITY_VISIBLE);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                FinishEventScene();
                g_mainFlowStateAll = 2;
                RestartCurrentTask(MainFlowTaskLoop);
            }
    }
}

/* 0x800AFFEC */
void LoadGameMenu_HandleCardErrors(LoadGameMenu *menu, MainMemoryCardState *card)
{
    int result = UpdateCardMenuStatus_Demo(menu, card);
    uint32_t openResult;
    if (result == -1) {
        return;
    }
    if (menu->progress.bytes.subPhase == 0) {
        ResetMessageBox(2, 0);
        ResetMessageBox(3, 0);
        menu->flagData.flagsLow |= 0x11;
        card->checkState = 0;
        menu->cardRetry = 4;
        menu->flagData.flagBytes.cardStatusFrames = 0;
    }
    switch (menu->progress.bytes.phase) {
        case 1:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_NO_MEMORY_CARD);
                    if (openResult != -1) {
                        menu->flagData.flagsLow = 1;
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    if (result > 0) {
                        ResetMessageBox(2, 0);
                        menu->progress.bytes.step = 4;
                        menu->progress.bytes.phase = 1;
                        menu->progress.bytes.subPhase = 0;
                    }
                    break;
            }
            break;
        case 4:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_NO_SAVE_DATA);
                    if (openResult == -1) {
                        break;
                    }
                    menu->progress.bytes.subPhase++;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    break;
            }
            break;
        case 3:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVE_DATA_DAMAGED);
                    if (openResult != -1) {
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    break;
            }
            break;
        default:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVE_DATA_DAMAGED);
                    if (openResult != -1) {
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    break;
            }
            break;
    }
}

/* 0x800EF15C */
void PlayStage54Event76(EventScene *scene)
{
    g_stage54Event76Steps[scene->step](scene);
    DrawScrollingBackground(1);
}

/* 0x800EF7C8 */
void Stage54Event76_OpenOrCloseSaveMenu(LoadGameMenu *menu)
{
    signed char box;
    /* The save menu's writer is entered at step 4. */
    switch (menu->progress.bytes.step) {
        case 0:
            switch (menu->progress.bytes.phase) {
                case 0:
                    SetGameFlag(FLAG_PAUSE_AND_RESET_DISABLED);
                    ResetAllMessageBoxes(1);
                    menu->progress.bytes.phase++;
                case 1:
                    box = OpenMessageBox(1, g_stage54Event76Messages, MESSAGE_SAVE_GAME_TITLE);
                    if (box != -1) {
                        menu->progress.steps = 4;
                    }
            }
            break;
        case 1:
            ResetMessageBox(1, 0);
            ResetMessageBox(2, 0);
            ResetMessageBox(3, 0);
            ResetMessageBox(4, 0);
            menu->flagData.flagsLow |= LOAD_GAME_MENU_DONE;
            break;
    }
}

/* 0x800F05F8 */
void Stage54Event76_WriteClearSave(LoadGameMenu *menu, MainMemoryCardState *card)
{
    SaveData *save = &g_clearSaveBuffer;
    GameplayState *state = &g_gameplayState;
    SaveSlotSummary *summary;
    int result;
    switch (menu->progress.bytes.phase) {
        case 0:
            ResetMessageBox(2, 0);
            menu->progress.bytes.phase = 2; break; /* save list */
            menu->progress.bytes.phase++;
        case 1:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVING);
            if (result == -1)
                break;
            menu->progress.bytes.phase++;
        case 2:
            FillSaveSlotSummary(menu->selection.cardAndSave.slot, save, g_clearTime, 1);
            BuildSaveFileHeader(save, (uint32_t *)&g_saveSummaryText);
            save->playTime = g_clearTime;
            save->bestClearTime = state->bestClearTime;
            save->highestDifficultyCleared = state->highestDifficultyCleared;
            save->clearCount = state->clearCount;
            ComputeBlockChecksums(save);
            menu->progress.bytes.phase++;
        case 3:
            if (g_memoryCardStatus != 0) {
                menu->flagData.flagsLow |= 2;
                menu->progress.bytes.phase++;
            }
            break;
        case 4:
            result = BeginSaveFileWrite(card, menu->selection.cardAndSave.slot, save, 3072);
            if (result != -1)
                menu->progress.bytes.phase++;
            break;
        case 5:
            if (FinishMemoryCardTransfer(card) == 0)
                break;
            ResetMessageBox(2, 0);
            summary = SaveListSummary(menu->selection.cardAndSave.slot); /* save list */
            summary->info.fields.stage = save->stage;
            summary->info.fields.area = save->area;
            summary->info.fields.difficulty = save->difficulty;
            summary->info.fields.location = save->location;
            summary->playTime = save->playTime;
            menu->progress.bytes.phase++;
        case 6:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVE_DONE);
            if (result != -1)
                menu->progress.bytes.phase++;
            break;
        case 7:
            if (GetMessageBoxStatus(2) == 0) {
                menu->progress.steps = 4;
                menu->flagData.flagsLow &= ~2;
            }
            break;
    }
    UpdateCardMenuStatus(menu, card);
}

/* 0x800EF8B4 */
void RunSaveGameCardPrompt2(LoadGameMenu *menu, MainMemoryCardState *card)
{
    int result = UpdateCardMenuStatus(menu, card);
    uint32_t openResult;
    if (result == -1) {
        return;
    }
    if (menu->progress.bytes.subPhase == 0) {
        ResetMessageBox(2, 0);
        ResetMessageBox(3, 0);
        menu->flagData.flagsLow |= 0x11;
        card->checkState = 0;
        menu->cardRetry = 4;
        menu->flagData.flagBytes.cardStatusFrames = 0;
    }
    switch (menu->progress.bytes.phase) {
        case 1:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_NO_MEMORY_CARD);
                    if (openResult != -1) {
                        menu->flagData.flagsLow = 1;
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    if (result > 0) {
                        ResetMessageBox(2, 0);
                        menu->progress.bytes.step = 4;
                        menu->progress.bytes.phase = 1;
                        menu->progress.bytes.subPhase = 0;
                    }
                    break;
            }
            break;
        case 2:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_NOT_ENOUGH_BLOCKS);
                    if (openResult != -1) {
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    break;
            }
            break;
        default:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVE_DATA_DAMAGED);
                    if (openResult != -1) {
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    break;
            }
            break;
    }
}

/* 0x800EF1A0 */
void Stage54Event76_RecordClearTimeAndStart(EventScene *scene)
{
    uint32_t elapsed;
    uint32_t color = COLOR_NEUTRAL;
    uint8_t *time = scene->actorTimeData.data.bytes;
    LoadGameMenu *menu = &g_stage54SaveMenu;
    GameplayState *state = &g_gameplayState;
    uint8_t *playerFlags = &g_playerFlags;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_stage54Event76CameraScript, g_stage54Event76Timeline);
            ResetSceneViewState();
            AdvanceEventSceneTimeline();
            scene->flags |= EVENT_SKIP_LOCKED;
            ZeroWordRange(menu, &menu->cardStatus);
            g_clearTime = g_playTime;
            elapsed = g_clearTime / 60;
            time[2] = elapsed % 60;
            elapsed /= 60;
            time[1] = elapsed % 60;
            time[0] = elapsed / 60;
            if (state->bestClearTime > g_clearTime) {
                state->bestClearTime = g_clearTime;
            }
            if (state->highestDifficultyCleared < state->difficulty) {
                state->highestDifficultyCleared = state->difficulty;
            }
            state->clearCount++;
            scene->phase++;
            break;
        case 1:
            *playerFlags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
            scene->phase++;
        case 2:
            if (g_screenFadeDirection != 0) {
                DrawEventSprite(EVENT_SPRITE_THE_END, color, 6, CLEAR_TIME_SPRITE_OWN_POSITION);
                return;
            }
            EVENT_START_STEP(scene, 1);
            break;
    }
}

/* 0x800EF740 */
void Stage54Event76_RunClearDataSave(void)
{
    MainMemoryCardState *card = &g_memoryCardState;
    LoadGameMenu *menu = &g_stage54SaveMenu;
    menu->cardStatus = g_memoryCardStatus;
    g_clearDataSaveSteps[menu->progress.bytes.step].withCard(menu, card);
    if ((menu->flagData.flagsLow & LOAD_GAME_MENU_DONE) != 0) {
        ResetAllMessageBoxes(1);
        ClearGameFlag(FLAG_PAUSE_AND_RESET_DISABLED);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F6AC4 */
SceneWord g_stage54Event76CameraScript[2] = {
    SCENE_AT_FRAME(0),
    SCENE_END,
};

/* JP 0x800F6ACC; US 0x800F6AF0 */
EventStep g_stage54Event76Timeline[3] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage54Event76_ShowClearTime),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, Stage54Event76_RunClearDataSave),
    EVENT_END,
};

/* 0x800F0BA4 */
int IsMemoryCardSaveSlotUnavailable(MainMemoryCardState *card, int slot)
{
    int freeBlocks = 15 - card->blocksUsed;
    if (freeBlocks <= 0) {
        if (((card->fileSlots >> slot) & 1) == 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x800F034C */
void ChooseSaveGameSlot(LoadGameMenu *menu, MainMemoryCardState *card)
{
    int slot;
    int result;
    MessageWindow *window;
    int choice;
    switch (menu->progress.bytes.phase) {
        case 0:
            ResetMessageBox(2, 0);
            ResetMessageBox(3, 0);
            OpenSaveList(); /* save list */
            for (slot = 0; slot < MAIN_MEMORY_CARD_FILE_COUNT; slot++) {
                if (((g_saveSlotsPresent >> slot) & 1) != 0) {
                    break;
                }
            }
            if (slot == MAIN_MEMORY_CARD_FILE_COUNT &&
                IsMemoryCardSaveSlotUnavailable(card, menu->selection.cardAndSave.slot) != 0) {
                menu->progress.bytes.step = 2;
                menu->progress.bytes.phase = 2;
                menu->progress.bytes.subPhase = 0;
                break;
            }
            menu->progress.bytes.phase++;
        case 1:
            g_shownSaveSlot = 0;
            result = OpenMessageBox(3, g_stage54Event76Messages, MESSAGE_SAVE_GAME_FILE_ROW);
            if (result == -1)
                break;
            menu->progress.bytes.phase++;
        case 2:
            menu->selection.cardAndSave.slot = -1;
            result = OpenMessageBox(2, g_stage54Event76Messages, MESSAGE_SAVE_GAME_FILE_LIST);
            if (result == -1)
                break;
            ShowSaveList(); /* save list */
            menu->progress.bytes.phase++;
        case 3:
            window = &g_messageBoxes[2];
            choice = (window->flags & MESSAGE_CHOICE_MASK(2)) >> 8;
            g_shownSaveSlot = choice;
            if (GetMessageBoxStatus(2) != 0)
                break;
            g_shownSaveSlot = (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8;
            if (g_shownSaveSlot >= 0) {
                if (g_shownSaveSlot < MAIN_MEMORY_CARD_FILE_COUNT) {
                    menu->selection.cardAndSave.slot = g_shownSaveSlot;
                    menu->selection.cardAndSave.slot = SaveListSlot(g_shownSaveSlot); /* save list */
                    menu->progress.bytes.phase++;
                    break;
                }
            }
            ResetMessageBox(3, 0);
            ResetMessageBox(4, 0);
            menu->progress.steps = 1; /* save list */
            break;
        case 4:
            if ((SaveSlotUsed(menu->selection.cardAndSave.slot)) != 0) { /* save list */
                menu->progress.bytes.phase++;
                break;
            }
            menu->progress.bytes.phase = 10;
            break;
        case 5:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_OVERWRITE_ASK);
            if (result != -1) {
                menu->progress.bytes.phase++;
            }
            break;
        case 6:
            if (GetMessageBoxStatus(2) != 0)
                break;
            if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) != 0) {
                menu->progress.bytes.phase = 2;
                break;
            }
            menu->progress.steps = 6;
            break;
        case 10:
            if (IsMemoryCardSaveSlotUnavailable(card, menu->selection.cardAndSave.slot) != 0) {
                menu->progress.bytes.step = 2;
                menu->progress.bytes.phase = 2;
                menu->progress.bytes.subPhase = 0;
            } else {
                menu->progress.steps = 6;
            }
            break;
    }
    UpdateCardMenuStatus(menu, card);
}

/* 0x800EFD84 */
void Stage54Event76_ScanSaveGameCard(SaveGameMenu *menu, MainMemoryCardState *card)
{
    SaveData *save = &g_saveBuffer;
    SaveSlotSummary *summary;
    int result;
    uint32_t choice;
    switch (menu->progress.bytes.phase) {
        case 0:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    ResetMessageBox(3, 0);
                    ResetMessageBox(4, 0);
                    menu->flagData.flagsLow &= ~1;
                    SKIP_SAVE_CARD_QUESTION(menu, card); break; /* save list */
                    menu->progress.bytes.subPhase++;
                case 1:
                    result = OpenMessageBox(4, g_stage54Event76Messages, MESSAGE_SAVE_GAME_CLEARED_GAME_ASK);
                    if (result == -1)
                        break;
                    menu->progress.bytes.subPhase++;
                case 2:
                    result = OpenMessageBox(2, g_stage54Event76Messages, MESSAGE_SAVE_GAME_SLOT_CHOICE);
                    if (result != -1)
                        menu->progress.bytes.subPhase++;
                    break;
                case 3:
                    if (GetMessageBoxStatus(2) == 0) {
                        choice = (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8;
                        switch (choice) {
                            case 0:
                                menu->selection.cardAndSave.cardSlot = 0;
                                menu->progress.bytes.subPhase = 0;
                                menu->progress.bytes.phase++;
                                break;
                            case 1:
                                menu->selection.cardAndSave.cardSlot = 1;
                                menu->progress.bytes.subPhase = 0;
                                menu->progress.bytes.phase++;
                                break;
                            /* Cancel. Any number other than 0 and 1 compiles the same here. */
                            case 2:
                            default:
                                menu->progress.steps = 1;
                                break;
                        }
                        ResetMessageBox(4, 0);
                    }
                    break;
            }
            break;
        case 1:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    ResetMessageBox(3, 0);
                    ResetMessageBox(4, 0);
                    menu->flagData.flagsLow &= ~1;
                    menu->progress.bytes.subPhase++;
                case 1:
                    if (menu->selection.cardAndSave.cardSlot != 0)
                        result = OpenMessageBox(4, g_stage54Event76Messages, MESSAGE_SAVE_GAME_SLOT_2);
                    else
                        result = OpenMessageBox(4, g_stage54Event76Messages, MESSAGE_SAVE_GAME_SLOT_1);
                    if (result == -1)
                        break;
                    menu->progress.bytes.subPhase++;
                case 2:
                    result = OpenMessageBox(3, g_systemMessages, MESSAGE_SYSTEM_CHECKING_MEMORY_CARD);
                    if (result == -1)
                        break;
                    menu->progress.bytes.subPhase++;
                case 3:
                    card->checkState = 0;
                    card->slot = menu->selection.cardAndSave.cardSlot;
                    menu->readRetry = 6;
                    if (g_ticksPerFrame == 1)
                        menu->retryTimer = 150;
                    else
                        menu->retryTimer = 75;
                    menu->progress.bytes.subPhase++;
                case 4:
                    if (--menu->retryTimer != 0) {
                        result = PollLoadGameCard(menu, card);
                        if (result == 0)
                            break;
                        if (result < 0) {
                            menu->readRetry--;
                            break;
                        }
                    } else if (g_memoryCardStatus == 0) {
                        g_memoryCardStatus = 0x20;
                    }
                    menu->progress.bytes.subPhase++;
                case 5:
                    result = ApplySaveGameMenuCardStatus(menu, card);
                    if (result == 0)
                        break;
                    if (result > 0) {
                        menu->progress.bytes.subPhase = 0;
                        menu->progress.bytes.phase++;
                    }
                    break;
            }
            break;
        case 2:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    ScanMemoryCardSaveFiles(card, g_saveDirectoryWorkspace);
                    menu->flagData.flagsLow |= 1;
                    card->checkState = 0;
                    menu->cardRetry = 4;
                    menu->selection.cardAndSave.slot = -1;
                    menu->progress.bytes.subPhase = 10; break; /* save list */
                    menu->progress.bytes.subPhase++;
                case 1:
                    if (g_memoryCardStatus != 0) {
                        menu->flagData.flagsLow |= 4;
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (++menu->selection.cardAndSave.slot >= MAIN_MEMORY_CARD_FILE_COUNT) {
                        menu->progress.bytes.subPhase = 10;
                        break;
                    }
                    if (((card->fileSlots >> menu->selection.cardAndSave.slot) & 1) == 0) {
                        menu->progress.bytes.subPhase = 8;
                        break;
                    }
                    menu->progress.bytes.subPhase++;
                case 3:
                    result = BeginSaveFileRead(card, menu->selection.cardAndSave.slot, save, 384);
                    if (result != -1)
                        menu->progress.bytes.subPhase++;
                    break;
                case 4:
                    if (FinishMemoryCardTransfer(card) == 0)
                        break;
                    if (VerifySaveChecksum(save, 1) != 0) {
                        menu->progress.bytes.subPhase = 9;
                        break;
                    }
                    summary = &g_saveSlotSummaries[menu->selection.cardAndSave.slot];
                    summary->info.fields.stage = save->stage;
                    summary->info.fields.area = save->area;
                    summary->info.fields.difficulty = save->difficulty;
                    summary->info.fields.location = save->location;
                    summary->playTime = save->playTime;
                    menu->progress.bytes.subPhase = 2;
                    break;
                case 8:
                    summary = &g_saveSlotSummaries[menu->selection.cardAndSave.slot];
                    summary->info.word = 0;
                    summary->info.fields.location = 0x1A;
                    summary->playTime = -1;
                    menu->progress.bytes.subPhase = 2;
                    break;
                case 9:
                    summary = &g_saveSlotSummaries[menu->selection.cardAndSave.slot];
                    summary->info.word = 0;
                    summary->info.fields.location = 0x1B;
                    summary->playTime = -1;
                    menu->progress.bytes.subPhase = 2;
                    break;
                case 10:
                    ResetMessageBox(3, 0);
                    menu->progress.steps = 5;
                    menu->flagData.flagsLow &= ~4;
                    break;
            }
            break;
    }
    UpdateCardMenuStatus(menu, card);
}

#include "main_memory_card_operation.h"
#include "main_flow.h"
#include "main_memory_card_file_list.h"
#include "main_memory_card_io.h"
#include "save_data.h"
#include "main_flow_save_scan.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "controller.h"
#include "main_flow_functions.h"
#include "main_memory_card.h"
#include "flag_names.h"
#include "main_flow_boot.h"
#include "game_flag_load.h"
#include "load_game_card_scan.h"
#include "main_video_task.h"

/* 0x80012CF0 */
void MainFlowBootSequence(MainFlowState *mainFlow)
{
    signed char phase;
    int result;
    GameplayState *gameplay = &g_gameplayState;
    MainMemoryCardState *card = &g_memoryCardState;
    phase = mainFlow->phase;
    switch (phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                SetPrimPacketBank(2);
                g_drawClearBackground = 1;
                SetScreenMode(2);
                mainFlow->phase++;
                return;
            }
            break;
        case 1:
            QueueDiscFile(8);
            mainFlow->phase++;
            return;
        case 2:
            if (g_screenFadeDirection != 0 || (g_discRequestFlags & DISC_REQUESTS_QUEUED) != 0) {
                break;
            }
            StartScreenFade(FADE_CLEAR, 0);
            mainFlow->brightness = 0;
            mainFlow->phase++;
        case 3:
            mainFlow->brightness += 4;
            if (mainFlow->brightness > 128) {
                mainFlow->brightness = 128;
                mainFlow->timer = 180;
                mainFlow->phase++;
            }
            BuildMainFlowOverlay(mainFlow);
            return;
        case 4:
            card->slot = 0;
            goto beginScan;
        case 6:
            card->slot = 1;
        beginScan:
            mainFlow->cardRetries = 16;
            mainFlow->phase++;
        case 5:
        case 7:
            result = ScanMemoryCardClearRecords(mainFlow, card);
            if (result != 0) {
                if (result > 0) {
                    if (result >= 2)
                        gameplay->saveFilesExist = 1;
                    mainFlow->phase++;
                } else {
                    mainFlow->cardRetries--;
                }
            }
            BuildMainFlowOverlay(mainFlow);
            mainFlow->timer--;
            return;
        case 8:
            BuildMainFlowOverlay(mainFlow);
            if ((g_controller0Pressed & (PAD_START | CONFIRM_BUTTON)) != 0 || --mainFlow->timer < 0) {
                StartScreenFade(FADE_DIM_TO_BLACK, 0);
                g_gameplayState.loadingSavedGame = 0;
                g_gameplayState.location.bytes.stage = 2;
                g_gameplayState.location.bytes.area = 0;
                g_gameplayState.storyProgress = 0;
                g_gameplayState.sceneCommandCounter = 0;
                g_gameplayState.region = 0;
                g_gameplayState.savedPlayerBodyKind = 0;
                /* State 4 is MainFlowStartGame. */
                g_mainFlowStateAndPhase = 4;
            }
    }
}

/* 0x800134B8 */
int ScanMemoryCardClearRecords(MainFlowState *mainFlow, MainMemoryCardState *card)
{
    SaveData *save = &g_saveBuffer;
    GameplayState *gameplay;
    int found;
    int slot;
    if (CheckMemoryCard(card) != 0) {
        if (g_memoryCardStatus == 4 && mainFlow->cardRetries != 0) {
            card->checkState = 0;
            return -1;
        }
        found = 0;
        if (g_memoryCardStatus == 1) {
            ScanMemoryCardSaveFiles(card, g_saveDirectoryWorkspace);
            slot = 0;
            gameplay = &g_gameplayState;
            do {
                if (SaveSlotUsed(slot)) { /* save list */
                    if (ReadSaveFileBytes(card, slot, save, 384) == 384) {
                        if (gameplay->highestDifficultyCleared < save->highestDifficultyCleared)
                            gameplay->highestDifficultyCleared = save->highestDifficultyCleared;
                        if (gameplay->bestClearTime > save->bestClearTime)
                            gameplay->bestClearTime = save->bestClearTime;
                        if (gameplay->clearCount < save->clearCount)
                            gameplay->clearCount = save->clearCount;
                    }
                    found = 1;
                }
                slot++;
            } while (slot < MAIN_MEMORY_CARD_FILE_COUNT || slot <= HighestSaveSlot()); /* save list */
        }
        return found + 1;
    }
    return 0;
}

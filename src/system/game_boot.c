#include "audio_hardware.h"
#include "controller.h"
#include "draw_buffer_setup.h"
#include "flag_names.h"
#include "game_flag_load.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "load_game_card_scan.h"
#include "main_controller_poll.h"
#include "main_draw_commands.h"
#include "main_flow.h"
#include "main_flow_boot.h"
#include "main_flow_functions.h"
#include "main_flow_save_scan.h"
#include "main_hardware.h"
#include "main_memory_card.h"
#include "main_memory_card_file_list.h"
#include "main_memory_card_io.h"
#include "main_memory_card_operation.h"
#include "main_memory_card_setup.h"
#include "main_resource_selection.h"
#include "main_thread_initialization.h"
#include "main_video.h"
#include "main_video_task.h"
#include "main_workspaces.h"
#include "message_window.h"
#include "render_functions.h"
#include "runtime_startup.h"
#include "save_data.h"
#include "ps1_libetc.h"
#include "ps1_libgpu.h"
#include "ps1_libgte.h"
#include "ps1_libpad.h"
#include "ps1_libspu.h"

ScreenRect g_wholeVramRect = { 0, 0, 1024, 512 };

/* 0x80011114 */
void InitializeGameRuntime(void)
{
    int i;
    int16_t *cosine;
    int16_t *cosTable;
    int16_t *sinTable;
    int16_t *sine;
    ResetCallback();
    ResetGraph(0);
    SpuInit();
    MuteSoundVoices(0xFFFFFF);
    SpuSetKey(0, 0xFFFFFF);
    SetVideoMode(0);
    InitGeom();
    SetGeomScreen(384);
    g_screenPositionX = 0;
    g_screenPositionY = 0;
    InitializeMemoryCardSystem();
    /* Clears 22 words of each controller's data. The range end is inclusive. */
    ZeroWordRange(&g_controller0, (uint8_t *)&g_controller0 + 0x54);
    ZeroWordRange(&g_controller1, (uint8_t *)&g_controller1 + 0x54);
    ZeroWordRange(&g_eventController, (uint8_t *)&g_eventController + 0x54);
    SetControllerRepeatRates(16, 1);
    PadInitDirect((uint8_t *)&g_controller0, (uint8_t *)&g_controller1);
    PadSetAct(0, g_controller0.actuators, 2);
    PadSetAct(0x10, g_controller1.actuators, 2);
    PadStartCom();
    ResetVibration();
    InitializeDiscSystem();
    InitializeAudioHardware();
    ClearImage(&g_wholeVramRect, 0, 0, 0);
    DrawSync(0);
    InitializeTaskStackArena();
    g_unusedRuntimeWord = 0;
    g_drawBufferIndex = 0;
    g_currentDrawBuffer = g_drawBuffers;
    g_ticksPerFrame = 2;
    g_vsyncCounter = 0;
    VSyncCallback(IncrementVSyncCounter);
    g_unusedStartupByte = 1;
    g_freezeDisplay = 0;
    g_screenWipeActive = 0;
    g_primPacketBank = 0;
    g_drawClearBackground = 1;
    g_backgroundRed = 0;
    g_backgroundGreen = 0;
    g_backgroundBlue = 0;
    SetScreenMode(0);
    i = 0;
    cosTable = g_cosTable64;
    sinTable = g_sinTable64;
    cosine = rcossin_tbl + 1;
    sine = cosine - 1;
    for (; i < 4096; i += 64) {
        cosTable[i >> 6] = cosine[(i & 0xFFF) * 2];
        sinTable[i >> 6] = sine[(i & 0xFFF) * 2];
    }
    InitializeDebugText();
    InitMessageBoxes();
    InitScreenFillPackets();
}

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

#include "game_player_animation.h"
#include "game_task_loop.h"
#include "gameplay_active.h"
#include "gpu_primitives.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800E0930 */
SavedPlayerState g_savedPlayerState = { 0, 0, 0, 0, 0, 0, 0, 0, 0, { { 0 }, { 0 } } };

/* 0x800E0942 */
uint16_t g_demoSavedControllerType = 0;

/* 0x800E0944 */
uint8_t g_playbackSavedButtonLayout = 0;

/* 0x800E0945 */
uint8_t g_playbackSavedAnalogButtonLayout = 0;

#if MML2_REGION_JP
uint16_t g_playbackSavedPadding = 0;
#else
uint8_t g_playbackSavedInvertLook = 0;
uint8_t g_playbackSavedSpecialAutoLockOn = 0;
uint8_t g_playbackSavedMainAutoLockOn = 0;
uint8_t g_playbackSavedPadding = 0;
uint16_t g_playbackSavedPadding2 = 0;
#endif

void GameplayStateLoadStage(GameplayState *gameplay);
void GameplayStateEnterArea(GameplayState *gameplay);
void GameplayStateMenuOverlay(GameplayState *gameplay);
void GameplayStateSubScreen(GameplayState *gameplay);
void GameplayStateQuitDiggerTest(GameplayState *gameplay);
void GameplayStateQuitRace(GameplayState *gameplay);
void GameplayStateDefeated(GameplayState *gameplay);

/* 0x800DB7B0 */
void (*g_gameplayStates[])(GameplayState *gameplay) = {
    GameplayStateInitialize,     GameplayStateLoadStage,   GameplayStateEnterArea,
    GameplayStateActive,         GameplayStateMenuOverlay, GameplayStateSubScreen,
    GameplayStateQuitDiggerTest, GameplayStateQuitRace,    GameplayStateDefeated,
};

/* 0x800DB7EC */
ScreenRect g_subScreenVramMoveRect = { 0, 0, 320, 240 };

/* 0x800DB7F4 */
ScreenRect g_subScreenSavedVramRect[1] = {
    { 448, 0, 192, 256 },
};

/* 0x800DB7FC */
ScreenRect g_subScreenSavedVramStripRect[1] = {
    { 0, 240, 320, 16 },
};

/* 0x800E0948 */
ActorFunc **g_subScreenSavedActorTypes = 0;

/* 0x800E094C */
uint8_t g_subScreenSavedClearBackground = 0;

/* 0x800DB7D4 */
ScreenRect g_frameBufferRect = { 0, 0, 320, 240 };

/* 0x800DB7DC */
ScreenRect g_pauseSavedVramLeftRect = { 320, 0, 256, 240 };

/* 0x800DB7E4 */
ScreenRect g_pauseSavedVramRightRect = { 576, 0, 64, 240 };

/* 0x800DB81C */
ScreenRect g_raceVramMoveRect = { 0, 0, 320, 240 };

/* 0x800DB824 */
ScreenRect g_raceSavedVramRect = { 320, 0, 256, 240 };

/* 0x800DB82C */
ScreenRect g_raceSavedVramStripRect = { 576, 0, 64, 240 };

/* 0x800E0950 */
uint32_t g_pausedMessageFlags = 0;

/* 0x800E0954 */
uint32_t g_pausedWaitingMessageBoxes = 0;

#if MML2_REGION_US
/* 0x800E0BC4 */
/* Padding so the next variable starts on an 8-byte boundary; it holds leftover memory. */
uint32_t g_pausedWaitingMessageBoxesPadding = 0x00ACBABA;
#endif

/* 0x800DB804 */
ScreenRect g_diggerTestVramMoveRect = { 0, 0, 320, 240 };

/* 0x800DB80C */
ScreenRect g_diggerTestSavedVramRect = { 320, 0, 256, 240 };

/* 0x800DB814 */
ScreenRect g_diggerTestSavedVramStripRect = { 576, 0, 64, 240 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_player_gameplay_core_data[] = {
    {"COMMON/GAME.BIN", &g_demoSavedControllerType, sizeof(g_demoSavedControllerType)},
    {"COMMON/GAME.BIN", &g_diggerTestSavedVramRect, sizeof(g_diggerTestSavedVramRect)},
    {"COMMON/GAME.BIN", &g_diggerTestSavedVramStripRect, sizeof(g_diggerTestSavedVramStripRect)},
    {"COMMON/GAME.BIN", &g_diggerTestVramMoveRect, sizeof(g_diggerTestVramMoveRect)},
    {"COMMON/GAME.BIN", &g_frameBufferRect, sizeof(g_frameBufferRect)},
    {"COMMON/GAME.BIN", &g_pauseSavedVramLeftRect, sizeof(g_pauseSavedVramLeftRect)},
    {"COMMON/GAME.BIN", &g_pauseSavedVramRightRect, sizeof(g_pauseSavedVramRightRect)},
    {"COMMON/GAME.BIN", &g_pausedMessageFlags, sizeof(g_pausedMessageFlags)},
    {"COMMON/GAME.BIN", &g_pausedWaitingMessageBoxes, sizeof(g_pausedWaitingMessageBoxes)},
    {"COMMON/GAME.BIN", &g_playbackSavedAnalogButtonLayout, sizeof(g_playbackSavedAnalogButtonLayout)},
    {"COMMON/GAME.BIN", &g_playbackSavedButtonLayout, sizeof(g_playbackSavedButtonLayout)},
    {"COMMON/GAME.BIN", &g_playbackSavedInvertLook, sizeof(g_playbackSavedInvertLook)},
    {"COMMON/GAME.BIN", &g_playbackSavedMainAutoLockOn, sizeof(g_playbackSavedMainAutoLockOn)},
    {"COMMON/GAME.BIN", &g_playbackSavedSpecialAutoLockOn, sizeof(g_playbackSavedSpecialAutoLockOn)},
    {"COMMON/GAME.BIN", &g_raceSavedVramRect, sizeof(g_raceSavedVramRect)},
    {"COMMON/GAME.BIN", &g_raceSavedVramStripRect, sizeof(g_raceSavedVramStripRect)},
    {"COMMON/GAME.BIN", &g_raceVramMoveRect, sizeof(g_raceVramMoveRect)},
    {"COMMON/GAME.BIN", &g_savedPlayerState, sizeof(g_savedPlayerState)},
    {"COMMON/GAME.BIN", &g_subScreenSavedActorTypes, sizeof(g_subScreenSavedActorTypes)},
    {"COMMON/GAME.BIN", &g_subScreenSavedClearBackground, sizeof(g_subScreenSavedClearBackground)},
    {"COMMON/GAME.BIN", &g_subScreenSavedVramRect, sizeof(g_subScreenSavedVramRect)},
    {"COMMON/GAME.BIN", &g_subScreenSavedVramStripRect, sizeof(g_subScreenSavedVramStripRect)},
    {"COMMON/GAME.BIN", &g_subScreenVramMoveRect, sizeof(g_subScreenVramMoveRect)},
    {0},
};

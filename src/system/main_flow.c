#include "ps1_libgpu.h"
#include "map_render_state.h"
#include "game_functions.h"
#include "game_globals.h"
#include "main_flow_functions.h"
#include "game_macros.h"
#include "screen_fades.h"
#include "title_screen.h"
#include "main_flow.h"
#include "packet_tags.h"
#include "draw_env.h"
#include "main_flow_boot.h"
#include "main_task_dispatch.h"
#include "main_task_switch.h"

/* 0x80067FC8 */
MainFlowAction g_mainFlowStates[6] = {
    MainFlowInitialize, MainFlowBootSequence, MainFlowStartTitle,
    MainFlowStartDemo,  MainFlowStartGame,    MainFlowShowGameOver,
};

/* 0x80012F3C */
void MainFlowStartTitle(MainFlowState *mainFlow)
{
    signed char phase;
    phase = mainFlow->phase;
    switch (phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                SetPrimPacketBank(2);
                mainFlow->phase++;
            }
            break;
        case 1:
            QueueDiscFile(2);
            mainFlow->phase++;
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                g_gameplayState.gameMode = 1;
                g_titleState = 0;
                g_titleTimer = 0;
                g_titleScroll = 0;
                g_modelBufferIndex ^= 1;
                g_mapBufferIndex ^= 1;
                RestartCurrentTask(TitleTaskLoop);
                return;
            }
            break;
    }
}

/* 0x80013040 */
void MainFlowStartDemo(MainFlowState *mainFlow)
{
    signed char phase;
    phase = mainFlow->phase;
    switch (phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                SetPrimPacketBank(2);
                mainFlow->phase++;
            }
            break;
        case 1:
            QueueDiscFile(3);
            mainFlow->phase++;
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                g_gameplayState.startupSentinelA = 0xffff;
                g_gameplayState.startupSentinelB = 0xffff;
                g_gameplayState.loadedBodyFile = 0xffff;
                g_gameplayState.loadedSpecialWeaponFile = 0xffff;
                g_gameplayState.gameMode = 2;
                g_gameplayState.stateData.word = 0;
                g_gameplayState.unusedStartupWord = 0;
                g_gameplayState.reset.word = 0;
                RestartCurrentTask(GameplayTaskLoop);
                return;
            }
            break;
    }
}

/* 0x80013128 */
void MainFlowStartGame(MainFlowState *mainFlow)
{
    signed char phase;
    phase = mainFlow->phase;
    switch (phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                SetPrimPacketBank(2);
                mainFlow->phase++;
            }
            break;
        case 1:
            QueueDiscFile(3);
            mainFlow->phase++;
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                g_gameplayState.startupSentinelA = 0xffff;
                g_gameplayState.startupSentinelB = 0xffff;
                g_gameplayState.loadedBodyFile = 0xffff;
                g_gameplayState.loadedSpecialWeaponFile = 0xffff;
                g_gameplayState.gameMode = 3;
                g_gameplayState.stateData.word = 0;
                g_gameplayState.unusedStartupWord = 0;
                g_gameplayState.reset.word = 0;
                RestartCurrentTask(GameplayTaskLoop);
                return;
            }
            break;
    }
}

/* 0x80013214 */
void MainFlowShowGameOver(MainFlowState *mainFlow)
{
    signed char phase;
    phase = mainFlow->phase;
    switch (phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                SetPrimPacketBank(2);
                mainFlow->phase++;
            }
            break;
        case 1:
            QueueDiscFile(2);
            mainFlow->phase++;
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                g_gameplayState.gameMode = 1;
                g_titleState = 6;
                g_titleTimer = 0;
                g_titleScroll = 0;
                RestartCurrentTask(TitleTaskLoop);
                return;
            }
            break;
    }
}

/* 0x80012B44 */
void MainFlowTaskLoop(void)
{
    MainFlowState *mainFlow = &g_mainFlowState;
    for (;;) {
        g_mainFlowStates[(signed char)mainFlow->state](mainFlow);
        WaitTaskFrames(1);
    }
}

/* 0x80012B94 */
void MainFlowInitialize(MainFlowState *mainFlow)
{
    SetDispMask(1);
    /* COMMON/INIT.BIN holds the shared images, among them the message text colors at VRAM (960, 508). */
    QueueDiscFile(7);
    g_mapScaleShift = 0;
    g_mapCellCountZ = 0;
    g_mapCellCountX = 0;
    g_mapCellMaxZ = 0;
    g_mapCellMaxX = 0;
    g_mapCellMinZ = 0;
    g_mapCellMinX = 0;
    g_nearDrawDistance = 1;
    g_drawDistance = 3584;
    g_pointDrawDistances[0] = 3584;
    g_drawDistances[0] = 3584;
    g_pointDrawDistances[1] = 1792;
    g_drawDistances[1] = 1792;
    g_pointDrawDistances[2] = 896;
    g_drawDistances[2] = 896;
    g_nearTileDistance = 2560;
    g_highDetailDistance = 2816;
    g_mediumDetailDistance = 5632;
    g_mapSplitDistance = 384;
    /* g_titleState is the start of the title screen's data. */
    ((TitleScreen *)&g_titleState)->demoToggle = 0;
    g_gameplayState.startupSentinelA = 0xffff;
    g_gameplayState.startupSentinelB = 0xffff;
    g_gameplayState.loadedBodyFile = 0xffff;
    g_gameplayState.loadedSpecialWeaponFile = 0xffff;
    g_modelBufferIndex = 0;
    g_mapBufferIndex = 0;
    g_gameplayState.saveFilesExist = 0;
    g_gameplayState.bestClearTime = 0xffffffff;
    g_gameplayState.highestDifficultyCleared = 0;
    g_gameplayState.clearCount = 0;
    g_gameplayState.difficulty = 1;
    g_gameplayState.monoSound = 0;
    g_gameplayState.minimapSetting = 1;
#if MML2_REGION_JP
    g_gameplayState.messageRubyEnabled = 1;
#else
    g_gameplayState.messageRubyEnabled = 0;
#endif
    g_gameplayState.buttonSettings.word = 0;
    g_gameplayState.autoLockSettings.word = 0;
    UseGameOptions(); /* options */
    g_gameplayState.gameMode = 0;
    mainFlow->state++;
}

/* 0x800132F4 */
void BuildMainFlowOverlay(MainFlowState *mainFlow)
{
    uint32_t *pk;
    uint32_t *start;
    uint32_t color;
    color = mainFlow->brightness;
    color |= (color << 16) | (color << 8);
    pk = g_nextPacket;
    start = pk;
    PRIM_RGBC((TILE *)pk) = (color << 1) - 0x10101 | 0x60000000;
    PRIM_XY((TILE *)pk, 0) = 0;
    PRIM_WH((TILE *)pk) = GPU_WH(640, 480);
    ((TILE *)pk)->tag = PACKET_TAG(pk + 4, 3);
    pk += 4;
    ((DR_MODE *)pk)->code[0] = GPU_DRAW_MODE(0xa, 1, 0);
    ((DR_MODE *)pk)->tag = PACKET_TAG(pk + 3, 2);
    ((DR_MODE *)pk)->code[1] = 0;
    pk += 3;
    PRIM_XY((SPRT *)pk, 0) = GPU_XY(48, 192);
    PRIM_UV((SPRT *)pk) = GPU_UV_CLUT(0, 0, 0x7c00);
    PRIM_WH((SPRT *)pk) = GPU_WH(256, 96);
    PRIM_RGBC((SPRT *)pk) = color | GPU_SPRITE_COLOR;
    ((SPRT *)pk)->tag = PACKET_TAG(pk + 5, 4);
    pk += 5;
    ((DR_MODE *)pk)->code[0] = GPU_DRAW_MODE(0xb, 1, 0);
    ((DR_MODE *)pk)->code[1] = 0;
    ((DR_MODE *)pk)->tag = PACKET_TAG(pk + 3, 2);
    pk += 3;
    PRIM_XY((SPRT *)pk, 0) = GPU_XY(304, 192);
    PRIM_UV((SPRT *)pk) = GPU_UV_CLUT(0, 0, 0x7c00);
    PRIM_WH((SPRT *)pk) = GPU_WH(256, 96);
    PRIM_RGBC((SPRT *)pk) = color | GPU_SPRITE_COLOR;
    ((SPRT *)pk)->tag = PACKET_TAG(pk + 5, 4);
    pk += 5;
    ((DR_MODE *)pk)->code[0] = GPU_DRAW_MODE(0xc, 1, 0);
    ((DR_MODE *)pk)->code[1] = 0;
    ((DR_MODE *)pk)->tag = PACKET_TAG(pk + 3, 2);
    pk += 3;
    PRIM_RGBC((SPRT *)pk) = color | GPU_SPRITE_COLOR;
    PRIM_XY((SPRT *)pk, 0) = GPU_XY(560, 192);
    PRIM_UV((SPRT *)pk) = GPU_UV_CLUT(0, 0, 0x7c00);
    PRIM_WH((SPRT *)pk) = GPU_WH(32, 96);
    ((SPRT *)pk)->tag = PACKET_TAG(pk + 5, 4);
    pk += 5;
    addPrims(&g_currentDrawBuffer->orderingTable[7], start, pk - 5);
    g_nextPacket = pk;
}

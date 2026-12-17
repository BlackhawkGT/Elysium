#include "frame_counter.h"
#include "ps1_libgpu.h"
#include "ps1_libetc.h"
#include "main_game_loop.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_drawing_data.h"
#include "packet_tags.h"
#include "audio_sequence_engine.h"
#include "debug_font.h"
#include "main_draw_commands.h"
#include "render_data.h"

/* 0x80010ED4 */
int main(void)
{
    int ticks;

    InitializeExceptionHandler();
    InitializeGameRuntime();
    g_mainFlowStateAll = 0;
    CreateCooperativeTask(0, MainFlowTaskLoop);
    for (;;) {
        if (g_screenMode != 0) {
            VSync(0);
        } else {
            /* The VBlank callback updates this counter while the loop waits. */
            while (g_vsyncCounter < g_ticksPerFrame) {}
        }
        g_vsyncCounter = 0;
        ticks = VSync(1);
        g_frameHblanks = ticks;
        g_frameHblanksCopy = ticks;
        DrawSync(0);
        ResetGraph(1);
        CommitDirtyVramStagingRows();
        UpdateScreenFadeOverlay();
        if (g_freezeDisplay == 0) {
            PutDispEnv(&g_currentDrawBuffer->display);
            DrawOTagEnv((unsigned long *)(g_currentDrawBuffer->orderingTable + 7), &g_currentDrawBuffer->draw);
        }
        g_drawBufferIndex ^= 1;
        g_currentDrawBuffer = &g_drawBuffers[g_drawBufferIndex];
        g_orderingTable = g_orderingTableBuffers[g_drawBufferIndex];
        ClearOTagR((unsigned long *)g_currentDrawBuffer->orderingTable, 8);
        ClearOTagR((unsigned long *)g_orderingTableBuffers[g_drawBufferIndex], 4096);
        ClearOTagR((unsigned long *)g_playerOrderingTables[g_drawBufferIndex], 512);
        g_nextPacket = (uint32_t *)g_primPacketAreas[g_primPacketBank][g_drawBufferIndex];
        g_nextEffectPacket = (uint32_t *)(MAIN_EFFECT_PACKET_BASE + g_drawBufferIndex * MAIN_EFFECT_PACKET_AREA_SIZE);
        PollBothControllerStates();
        RunCooperativeTasks();
        ProcessPendingDatLoads();
        UpdateAudioSequenceEngine();
        UpdateVibration();
        UpdateMessageSystem();
        DrawDebugText();
        DrawSync(0);
        UploadVramStagingStrips();
        g_frameCounter++;
    }
}

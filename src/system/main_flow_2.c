#include "ps1_libspu.h"
#include "main_video_task.h"
#include "main_draw_commands.h"

#include "ps1_libgte.h"

#include "ps1_libgpu.h"

#include "ps1_libpad.h"

#include "ps1_libetc.h"
#include "game_globals.h"
#include "game_macros.h"
#include "controller.h"
#include "main_video.h"
#include "main_controller_poll.h"
#include "main_memory_card_setup.h"
#include "main_thread_initialization.h"
#include "main_hardware.h"
#include "main_workspaces.h"
#include "main_flow_boot.h"
#include "main_resource_selection.h"
#include "draw_buffer_setup.h"
#include "message_window.h"
#include "game_functions.h"
#include "render_functions.h"
#include "audio_hardware.h"
#include "runtime_startup.h"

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

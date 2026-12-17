#include "ps1_libgpu.h"
#include "disc_restart_task.h"
#include "game_functions.h"
#include "message_ids.h"

DiscScreenRestoreState g_discScreenRestoreState;
MainTaskModeBlock g_savedMainTaskModes;

/* 0x80069488 */
DrawArea g_discScreenDrawAreas[3][2] = {
    {
        { .rectangle = { 0, 0, 320, 240 } },
        { .rectangle = { 0, 256, 320, 240 } },
    },
    {
        { .rectangle = { 0, 0, 640, 240 } },
        { .rectangle = { 0, 256, 640, 240 } },
    },
    {
        { .rectangle = { 0, 0, 640, 480 } },
        { .rectangle = { 0, 0, 640, 480 } },
    },
};

/* 0x8001CF84 */
void SaveScreenForDiscTask(DiscReadState *state)
{
    if (g_drawBufferIndex != 0) {
        uint8_t startupByte = g_unusedStartupByte;
        uint8_t screenWipeActive = g_screenWipeActive;
        uint8_t clearBackground = g_drawClearBackground;
        uint8_t packetBank = g_primPacketBank;
        uint8_t screenMode = g_screenMode;

        g_savedMainTaskModes = g_mainTaskModes;
        g_unusedStartupByte = 1;
        g_screenWipeActive = 0;
        g_drawClearBackground = 1;
        g_primPacketBank = 0;
        g_mainTaskModes.modes[8] = 0;
        g_discScreenRestoreState.startupByte = startupByte;
        g_discScreenRestoreState.screenWipeActive = screenWipeActive;
        g_discScreenRestoreState.clearBackground = clearBackground;
        g_discScreenRestoreState.packetBank = packetBank;
        g_discSavedScreenMode = screenMode;
        SetScreenMode(0);
        WaitTaskFrames(1);
        g_discScreenRestoreState.message.control.bytes.state = 1;
    }
}

/* 0x8001D08C */
void ShowDiscTaskMessage(DiscReadState *state)
{
    MainDiscMessageState *message = &g_discScreenRestoreState.message;

    switch (message->control.bytes.phase) {
        case 0:
            g_discScreenRestoreState.message.windowIndex =
                OpenMessageBox(-1, g_systemMessages, MESSAGE_SYSTEM_WRONG_DISC);
            if (g_discScreenRestoreState.message.windowIndex >= 0) {
                g_discScreenRestoreState.message.control.bytes.phase = 1;
            }
            break;
        case 1:
            if (state->discReady != 0) {
                message->control.word = 2;
            }
            break;
    }
}

/* 0x8001D10C */
void RestoreScreenAfterDiscTask(DiscReadState *state)
{
    if (g_drawBufferIndex == 0) {
        ScreenRect *first;
        ScreenRect *second;

        ResetMessageBox((signed char)g_discScreenRestoreState.message.windowIndex, 0);
        g_mainTaskModes = g_savedMainTaskModes;
        g_screenWipeActive = g_discScreenRestoreState.screenWipeActive;
        g_unusedStartupByte = g_discScreenRestoreState.startupByte;
        g_drawClearBackground = g_discScreenRestoreState.clearBackground;
        g_primPacketBank = g_discScreenRestoreState.packetBank;
        SetScreenMode(g_discSavedScreenMode);
        WaitTaskFrames(1);
        if (g_screenWipeActive != 0) {
            first = &g_discScreenDrawAreas[g_screenMode][0].rectangle;
            second = &g_discScreenDrawAreas[g_screenMode][1].rectangle;
            if (g_screenMode == 0) {
                ClearImage(first, 0, 0, 0);
                ClearImage(second, 0, 0, 0);
            } else {
                ClearImage2(first, 0, 0, 0);
                ClearImage2(second, 0, 0, 0);
            }
            WaitTaskFrames(1);
        }
        state->discReady = 0;
        ResumeTask(0);
        ResumeTask(1);
        ResumeTask(2);
        EndCurrentTask();
    }
}

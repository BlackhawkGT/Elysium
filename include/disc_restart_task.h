#ifndef MML2_DISC_RESTART_TASK_H
#define MML2_DISC_RESTART_TASK_H

#include "ps1_libgpu.h"
#include "main_disc_state_dispatch.h"
#include "main_thread_shutdown.h"
#include "main_draw_commands.h"
#include "main_flow_boot.h"
#include "runtime_startup.h"
#include "message_data.h"
#include "screen_fade_state.h"

typedef struct MainDiscMessageState {
    union {
        uint16_t word;
        struct {
            uint8_t state;
            uint8_t phase;
        } bytes;
    } control;
    int16_t windowIndex;
} MainDiscMessageState;

typedef struct MainTaskModeBlock {
    uint8_t modes[20];
} MainTaskModeBlock;

typedef struct DiscScreenRestoreState {
    MainDiscMessageState message;
    uint8_t screenWipeActive;
    uint8_t startupByte;
    uint8_t clearBackground;
    uint8_t packetBank;
} DiscScreenRestoreState;

typedef char DiscScreenRestoreStateSizeCheck[sizeof(DiscScreenRestoreState) == 8 ? 1 : -1];
typedef char MainTaskModeBlockSizeCheck[sizeof(MainTaskModeBlock) == 20 ? 1 : -1];

extern DiscScreenRestoreState g_discScreenRestoreState;
extern MainTaskModeBlock g_savedMainTaskModes;
#define g_mainTaskModes (*(MainTaskModeBlock *)&g_screenFadeState)
extern const MainDiscStateCallback g_discRestartSteps[3];
extern DrawArea g_discScreenDrawAreas[3][2];
extern uint8_t g_discSavedScreenMode;

#endif

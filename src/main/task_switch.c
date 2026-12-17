#include "ps1_libetc.h"
#include "ps1_libapi.h"
#include "main_thread_scheduler.h"
#include "main_task_switch.h"
#include "main_display_state.h"

uintptr_t g_taskRestartEntry;
uint32_t g_taskRestartPending;

/* 0x800128D0 */
int RestartCurrentTask(void (*entry)(void))
{
    g_taskRestartEntry = (uintptr_t)entry;
    g_taskRestartPending = 1;
    return ChangeTh(MAIN_THREAD_HANDLE);
}

/* 0x800125FC */
void RunCooperativeTasks(void)
{
    int16_t delay;

    g_currentTask = g_cooperativeTasks;
    do {
        switch (g_currentTask->flags) {
            case 1:
                delay = g_currentTask->waitFrames - 1;
                g_currentTask->waitFrames = delay;
                if (delay != 0)
                    break;
            case 2:
            case 4:
            case 0x7F:
                if (g_currentTask->stopCallbacks != 0)
                    StopCallback();
                g_currentTask->flags = 0x7F;
                ChangeTh(g_currentTask->threadHandle);
                if (g_currentTask->stopCallbacks != 0) {
                    ResetCallback();
                    VSyncCallback(IncrementVSyncCounter);
                    g_currentTask->stopCallbacks = 0;
                }
                if (g_taskRestartPending != 0) {
                    g_taskRestartPending = 0;
                    EnterCriticalSection();
                    CloseTh(g_currentTask->threadHandle);
                    g_currentTask->threadHandle = OpenTh((long (*)())g_taskRestartEntry, g_currentTask->stackPointer,
                                                         g_currentTask->image.saved.globalPointer);
                    ExitCriticalSection();
                }
                break;
        }
        g_currentTask++;
    } while (g_currentTask < g_cooperativeTasks + 4);
}

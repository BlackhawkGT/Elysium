#include "ps1_libapi.h"
#include "main_task_dispatch.h"
#include "render_data.h"

/* 0x80012804 */
void WaitTaskFrames(int frames)
{
    CooperativeTask *task = g_currentTask;

    task->waitFrames = frames;
    task->flags = 1;
    ChangeTh(MAIN_THREAD_HANDLE);
}

/* 0x80013BFC */
void RunScreenFadeTask(void)
{
    int kind = g_screenFadeKind;

    g_screenFadeTasks[kind]();
}

/* 0x80013D88 */
void RunScreenWipeStyle1(void)
{
    for (;;) {
        g_screenWipeStyle1Steps[g_screenFadePhase]();
        WaitTaskFrames(1);
    }
}

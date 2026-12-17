#include "disc_restart_task.h"

DiscScreenRestoreState g_discScreenRestoreState;
MainTaskModeBlock g_savedMainTaskModes;

/* 0x8001CF30 */
void RunDiscRestartTask(void)
{
    DiscReadState *state = &g_discReadState;
    const MainDiscStateCallback *steps = g_discRestartSteps;

    g_discScreenRestoreState.message.control.word = 0;
    while (1) {
        steps[g_discScreenRestoreState.message.control.bytes.state](state);
        WaitTaskFrames(1);
    }
}

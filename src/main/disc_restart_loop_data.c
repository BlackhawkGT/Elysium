#include "disc_restart_task.h"

void SaveScreenForDiscTask(DiscReadState *state);
void ShowDiscTaskMessage(DiscReadState *state);
void RestoreScreenAfterDiscTask(DiscReadState *state);

/* 0x8006947C */
const MainDiscStateCallback g_discRestartSteps[] = {
    SaveScreenForDiscTask,
    ShowDiscTaskMessage,
    RestoreScreenAfterDiscTask,
};

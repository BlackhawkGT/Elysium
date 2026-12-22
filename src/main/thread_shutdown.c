#include "main_thread_shutdown.h"
#include "ps1_libapi.h"

/* 0x80012838 */
void EndCurrentTask(void)
{
    g_currentTask->flags = 0;
    EnterCriticalSection();
    CloseTh(g_currentTask->threadHandle);
    ExitCriticalSection();
    ChangeTh(MAIN_THREAD_HANDLE);
}

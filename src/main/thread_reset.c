#include "main_thread_reset.h"
#include "scalar_types.h"

/* 0x80012AF4 */
void ClearCurrentTaskFields(void)
{
    int i;

    for (i = 7; i >= 0; i--) {
        g_currentTask->resetWords[i] = 0;
    }
    /* Clears 16 bytes, so the last one is the first byte past the end of the struct. */
    for (i = 0; i < 16; i++) {
        g_currentTask->resetBytes[i] = 0;
    }
}

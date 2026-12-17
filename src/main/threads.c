#include "ps1_libapi.h"
#include "main_threads.h"

/* 0x800127A4 */
void CreateCooperativeTask(uint32_t index, MainTaskFunction function)
{
    EnterCriticalSection();
    g_cooperativeTasks[index].threadHandle = OpenTh((long (*)())function, g_cooperativeTasks[index].stackPointer,
                                                    g_cooperativeTasks[index].image.saved.globalPointer);
    ExitCriticalSection();
    g_cooperativeTasks[index].flags = 2;
}

/* 0x80012888 */
void RemoveTask(uint32_t index)
{
    g_cooperativeTasks[index].flags = 0;
    EnterCriticalSection();
    CloseTh(g_cooperativeTasks[index].threadHandle);
    ExitCriticalSection();
}

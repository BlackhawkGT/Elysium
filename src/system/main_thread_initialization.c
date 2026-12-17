#include "main_thread_initialization.h"

/* 0x80012580 */
void InitializeTaskStackArena(void)
{
    struct ToT *tables = MAIN_BIOS_TABLES;
    int i;
    uint32_t globalPointer = ((struct TCB *)MAIN_BIOS_THREAD_TABLE.head)->reg[R_GP];
    for (i = 0; i < MAIN_THREAD_COUNT; i++) {
        struct TCB *context;
        g_cooperativeTasks[i].flags = 0;
        context = (struct TCB *)tables[2].head + (i + 1);
        g_cooperativeTasks[i].stackPointer = MAIN_THREAD_STACK_BASE + i * MAIN_THREAD_STACK_SIZE;
        g_cooperativeTasks[i].image.saved.globalPointer = globalPointer;
        g_cooperativeTasks[i].context = context;
        context->reg[R_SR] = MAIN_THREAD_INITIAL_STATUS;
        g_cooperativeTasks[i].stopCallbacks = 0;
    }
    g_currentTask = g_cooperativeTasks;
}

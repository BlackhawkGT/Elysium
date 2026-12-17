#ifndef MML2_MAIN_TASK_SWITCH_H
#define MML2_MAIN_TASK_SWITCH_H

#include "main_task_dispatch.h"

extern uintptr_t g_taskRestartEntry;
extern uint32_t g_taskRestartPending;

int RestartCurrentTask(void (*entry)(void));

#endif

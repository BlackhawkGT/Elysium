#ifndef MML2_MAIN_THREADS_H
#define MML2_MAIN_THREADS_H

#include "ps1_libapi.h"
#include "main_records.h"
#include "main_task_dispatch.h"

extern CooperativeTask g_cooperativeTasks[4];

void CreateCooperativeTask(uint32_t index, MainTaskFunction function);
void RemoveTask(uint32_t index);

#endif

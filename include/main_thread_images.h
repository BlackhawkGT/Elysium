#ifndef MML2_MAIN_THREAD_IMAGES_H
#define MML2_MAIN_THREAD_IMAGES_H

#include "ps1_libsn.h"
#include "ps1_libapi.h"
#include "main_threads.h"
#include "main_task_switch.h"

void LoadTaskExecutable(uint32_t index, char *filename);
void LoadCurrentTaskExecutable(char *filename);

#endif

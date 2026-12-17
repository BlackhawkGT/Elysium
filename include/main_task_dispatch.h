#ifndef MML2_MAIN_TASK_DISPATCH_H
#define MML2_MAIN_TASK_DISPATCH_H

#include "ps1_libapi.h"
#include "main_records.h"
#include "screen_fade_state.h"

#define MAIN_THREAD_HANDLE 0xFF000000u

extern CooperativeTask *g_currentTask;
#define g_screenFadeKind (*(signed char *)&g_screenFadeState.kind)
extern MainTaskFunction g_screenFadeTasks[];
extern MainTaskFunction g_screenWipeStyle1Steps[];

void WaitTaskFrames(int frames);
void RunScreenFadeTask(void);
void RunScreenWipeStyle1(void);

#endif

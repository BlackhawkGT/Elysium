#ifndef MML2_SCENE_EVENT_RUNNERS_H
#define MML2_SCENE_EVENT_RUNNERS_H

#include "scalar_types.h"
#include "scene_map_setup.h"
#include "state_tables.h"

extern void (*g_stageUpdaters[])(void);
extern EventSceneStepFunc g_eventScenes[];
extern EventSceneStepFunc g_stageEventScene08;

#define EVENT_RUNNING 1

#endif

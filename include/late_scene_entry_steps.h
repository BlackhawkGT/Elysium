#ifndef MML2_LATE_SCENE_ENTRY_STEPS_H
#define MML2_LATE_SCENE_ENTRY_STEPS_H
#include "scene_script.h"
#include "event_timeline.h"
#include "entity_spawn.h"
#include "event_scene.h"
extern SceneWord g_mandaEvent56CameraScript[];
extern EventStep g_mandaEvent56Timeline[2];
extern SceneWord g_calbaniaEvent57CameraScript[];
extern EventStep g_calbaniaEvent57Timeline[2];
extern SceneWord g_elysiumEventCameraScript[];
extern EventStep g_elysiumEventTimeline[7];
extern SceneWord g_stage39Event68CameraScript[];
extern EventStep g_stage39Event68Timeline[2];
extern SceneWord g_calbaniaEvent69CameraScript[];
extern EventStep g_calbaniaEvent69Timeline[7];
extern EntitySpawn g_elysiumEventEntity[1];

void CalbaniaEvent69_TurnPlayerAround(EventScene *scene);

#endif

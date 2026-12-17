#include "scene_event_steps.h"
#include "state_tables.h"
#include "weapon_development_scene.h"

void RunSkippableEventTimeline(EventScene *scene);

/* 0x800F3B30 */
EventSceneStepFunc g_flutterWeaponDevelopmentEventSteps[] = {
    StartFlutterWeaponDevelopmentEvent,
    RunSkippableEventTimeline,
    FinishFlutterWeaponDevelopmentEvent,
};

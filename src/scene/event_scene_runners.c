#include "area_transition.h"
#include "scene_event_runners.h"
#include "event_scene_views.h"
#include "flutter_stages.h"
#include "game_globals.h"
#include "gameplay_state.h"

/* 0x800C03B0 */
void RunEventScene(void)
{
    if (g_eventScene.flags & EVENT_RUNNING)
        g_eventScenes[g_eventScene.event](&g_eventScene);
}

/* 0x800C0400 */
void PlayStageEventScene(EventScene *scene)
{
    g_stageEventScenes[g_areaTransition.eventSceneIndex](scene);
}

/* 0x800C0440 (US 0x800C0508) */
void PlayStageEventScene08(EventScene *scene)
{
    g_stageEventScene08(scene);
}

/* 0x800C0468 */
void PlayStageEventScene30(EventScene *scene)
{
    g_stageEventScene30(scene);
}

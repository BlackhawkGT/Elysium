#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "scene_functions.h"
#include "state_tables.h"

void FlutterEvent4C_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);

/* 0x800F0124 */
EventSceneStepFunc g_flutterEvent4CSteps[] = {
    FlutterEvent4C_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    FlutterEvent4C_ChangeAreaAndFinish,
};

/* 0x800EFFF4 */
EntitySpawn g_flutterEvent4CSpawn1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x60, 1, 1, 0, { 0, 0, 0, 0 }, 176, -1, 32, 2048 },
};

/* 0x800F0008 */
EntitySpawn g_flutterEvent4CSpawn2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, 0x08, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 701, -40, 39, 3072 },
};

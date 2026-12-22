#include "entity_spawn.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "player.h"
#include "scene_event_steps.h"
#include "scene_functions.h"
#include "state_tables.h"

void CalbaniaEvent11_Part0Cue0(EventScene *scene);
void CalbaniaEvent11_Part0Cue1(EventScene *scene);
void CalbaniaEvent11_Part0Cue2(EventScene *scene);
void CalbaniaEvent11_Part0Cue3(EventScene *scene);
void CalbaniaEvent11_Part0Cue4(EventScene *scene);

/* 0x800F1FF8 */
EventStep g_calbaniaEvent11Timeline[6] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue0),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue1),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue2),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue3),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, CalbaniaEvent11_Part0Cue4),
    EVENT_END,
};

void CalbaniaEvent11_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);

/* 0x800F2070 */
EventSceneStepFunc g_calbaniaEvent11Steps[] = {
    CalbaniaEvent11_StartAndPlacePlayer,
    RunEventTimelineAndTurnPlayerHead,
    CalbaniaEvent11_GivePiggyAndFinish,
};

/* 0x800F1ED0 */
EntitySpawn g_calbaniaEvent11Slot2Spawn[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 2, 18, 0, { 0, 0, 0, 0 }, -1280, -640, 1600, 1536 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0A, 0, 2, 0, { 0, 0, 0, 0 }, -1088, -640, 1408, 1664 },
};

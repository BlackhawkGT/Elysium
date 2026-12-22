#include "entity_spawn.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "message_ids.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent4D_WarnJoeNotToDig(EventScene *scene);
void CalincaEvent4D_JoeSaysGoodbye(EventScene *scene);
void CalincaEvent4D_JoeLeavesThroughDoor(EventScene *scene);
void CalincaEvent4D_RollRecognizesJoe(EventScene *scene);
void CalincaEvent4D_WalkPlayerToShopkeeper(EventScene *scene);
void CalincaEvent4D_AskForMachineParts(EventScene *scene);
void CalincaEvent4D_LearnJoeKnowsRollsFather(EventScene *scene);
void CalincaEvent4D_RollRunsOutAndFinish(EventScene *scene);

/* 0x800EF9E4 */
EventStep g_calincaEvent4DTimeline[9] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalincaEvent4D_WarnJoeNotToDig),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalincaEvent4D_JoeSaysGoodbye),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalincaEvent4D_JoeLeavesThroughDoor),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalincaEvent4D_RollRecognizesJoe),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, CalincaEvent4D_WalkPlayerToShopkeeper),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, CalincaEvent4D_AskForMachineParts),
    EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, CalincaEvent4D_LearnJoeKnowsRollsFather),
    EVENT_STEP(0, 7, EVENT_UNTIL_TOLD, CalincaEvent4D_RollRunsOutAndFinish),
    EVENT_END,
};

/* clang-format off */
/* 0x800EF878 */
EntitySpawn g_calincaEvent4DEntity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x00, 0, 3, 0, { 0, 128, 0, MESSAGE_YOSYONKE_B_ABOUT_JOE }, -200, 0, -256, 3072 },
};
/* clang-format on */

void CalincaEvent4D_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);
void CalincaEvent4D_SpawnEntityAndFinish(EventScene *scene);

/* 0x800EFA74 */
EventSceneStepFunc g_calincaEvent4DSteps[] = {
    CalincaEvent4D_StartAndPlacePlayer,
    RunEventTimelineAndTurnPlayerHead,
    CalincaEvent4D_SpawnEntityAndFinish,
};

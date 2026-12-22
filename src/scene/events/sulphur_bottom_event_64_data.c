#include "entity_spawn.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void SulphurBottomEvent64_WalkInAndGreet(EventScene *scene);
void SulphurBottomEvent64_SizeUpPlayer(EventScene *scene);
void SulphurBottomEvent64_UrgeTheRequest(EventScene *scene);
void SulphurBottomEvent64_MakeRequest(EventScene *scene);
void SulphurBottomEvent64_ApologizeForRequest(EventScene *scene);
void SulphurBottomEvent64_AskForHelp(EventScene *scene);
void SulphurBottomEvent64_SendPlayerToPokte(EventScene *scene);
void SulphurBottomEvent64_AskToBringKeyBackAndFade(EventScene *scene);

/* 0x800EDBF0 */
EventStep g_sulphurBottomEvent64Timeline[9] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomEvent64_WalkInAndGreet),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SulphurBottomEvent64_SizeUpPlayer),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, SulphurBottomEvent64_UrgeTheRequest),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SulphurBottomEvent64_MakeRequest),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, SulphurBottomEvent64_ApologizeForRequest),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, SulphurBottomEvent64_AskForHelp),
    EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, SulphurBottomEvent64_SendPlayerToPokte),
    EVENT_STEP(0, 7, EVENT_UNTIL_TOLD, SulphurBottomEvent64_AskToBringKeyBackAndFade),
    EVENT_END,
};

void SulphurBottomEvent64_StartFirstOrRepeatTimeline(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void SulphurBottomEvent64_ChangeAreaOrOpenDoorAndFinish(EventScene *scene);

/* 0x800EDCC0 */
EventSceneStepFunc g_sulphurBottomEvent64Steps[] = {
    SulphurBottomEvent64_StartFirstOrRepeatTimeline,
    RunEventTimelineDimOnSkip,
    SulphurBottomEvent64_ChangeAreaOrOpenDoorAndFinish,
};

/* 0x800EDA54 */
EntitySpawn g_sulphurBottomEvent64Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 0, 0, { 4, 0, 0, 255 }, -104, 0, 128, 65408 },
};

/* 0x800EDA68 */
EntitySpawn g_sulphurBottomEvent64Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x00, 1, 1, 0, { 4, 0, 0, 255 }, 104, 0, 96, 128 },
};

/* 0x800EDA7C */
EntitySpawn g_sulphurBottomEvent64Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x00, 1, 3, 0, { 4, 0, 0, 127 }, 392, 0, 400, 0 },
};

/* 0x800EDC38 */
EntitySpawn g_sulphurBottomEvent64RepeatSlot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 2, 0, { 4, 0, 0, 255 }, 0, 0, 768, 2048 },
};

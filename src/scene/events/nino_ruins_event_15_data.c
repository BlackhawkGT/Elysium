#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent15_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent15_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA6E8 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent15Steps[] = {
    NinoRuinsEvent15_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent15_PlacePlayerAndFinish,
};

/* 0x800FA594 */
EntitySpawn g_ninoRuinsEvent15Klaymoor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 1, 0, 0, { 0, 0, 0, 0 }, 0, 0, -1664, 2048 },
};

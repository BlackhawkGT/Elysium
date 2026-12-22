#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent16_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent16_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA7F0 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent16Steps[] = {
    NinoRuinsEvent16_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent16_PlacePlayerAndFinish,
};

/* 0x800FA6F4 */
EntitySpawn g_ninoRuinsEvent16Klaymoor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 2, 0, 0, { 0, 0, 0, 0 }, 0, 0, -1664, 2048 },
};

#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent19_StartTimeline(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent19_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FAB08 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent19Steps[] = {
    NinoRuinsEvent19_StartTimeline,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent19_PlacePlayerAndFinish,
};

/* 0x800FA954 */
EntitySpawn g_ninoRuinsEvent19Klaymoor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 4, 0, 0, { 0, 0, 0, 0 }, 0, 0, -2048, 2048 },
};

/* 0x800FA968 */
EntitySpawn g_ninoRuinsEvent19Bola[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x24, 1, 0, 0, { 0, 0, 0, 0 }, 144, -192, -1984, 1792 },
};

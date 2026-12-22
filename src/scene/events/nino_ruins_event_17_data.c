#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void NinoRuinsEvent17_StartAndHoldPlayer(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoRuinsEvent17_PlacePlayerAndFinish(EventScene *scene);

/* 0x800FA948 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsEvent17Steps[] = {
    NinoRuinsEvent17_StartAndHoldPlayer,
    RunEventTimelineAndAnimatePlayerFace,
    NinoRuinsEvent17_PlacePlayerAndFinish,
};

/* 0x800FA7FC */
EntitySpawn g_ninoRuinsEvent17Klaymoor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 3, 0, 0, { 0, 0, 0, 0 }, 0, -768, 0, 2048 },
};

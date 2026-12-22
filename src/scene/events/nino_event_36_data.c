#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"

void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent36_StartAndPlayVoice(EventScene *scene);
void NinoEvent36_ChangeStageAndFinish(EventScene *scene);

/* 0x80107D40 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EventSceneStepFunc g_ninoEvent36Steps[3] = {
    NinoEvent36_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent36_ChangeStageAndFinish,
};

/* JP 0x80107D4C; US 0x80107D70 in DAT/ST1703T.BIN */
EntitySpawn g_ninoEvent39Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -14336, 8192, 0 },
};

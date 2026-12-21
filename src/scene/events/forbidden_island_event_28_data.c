#include "entity_spawn.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "player.h"
#include "scene_event_steps.h"

void ForbiddenIslandEvent28_StartAndFadeOutAudio(EventScene *scene);
void ForbiddenIslandEvent28_RunSkippableTimeline(EventScene *scene);
void ForbiddenIslandEvent28_ChangeAreaAndFinish(EventScene *scene);

/* 0x800FD168 in DAT/ST1D01T.BIN */
EventSceneStepFunc g_forbiddenIslandEvent28Steps[3] = {
    ForbiddenIslandEvent28_StartAndFadeOutAudio,
    ForbiddenIslandEvent28_RunSkippableTimeline,
    ForbiddenIslandEvent28_ChangeAreaAndFinish,
};

/* JP 0x800FD174; US 0x800FD198 in DAT/ST1D01T.BIN */
/* The same record as g_forbiddenIslandEvent28Part0Slot0Spawn. */
EntitySpawn g_unusedForbiddenIslandEvent28Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1616, 4608, 0 },
};

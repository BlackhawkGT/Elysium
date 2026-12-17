#ifndef MML2_STAGE_EVENT_RESET_H
#define MML2_STAGE_EVENT_RESET_H

#include "entity_spawn.h"
#include "event_scene.h"
#include "stage_event_state.h"

typedef struct StageEventEntityTable {
    StageEventState event;
    uint32_t used;
} StageEventEntityTable;

typedef union EventSceneResetWords {
    EventScene object;
    struct {
        uint32_t flags;
        uint32_t step;
        uint32_t control;
    } reset;
} EventSceneResetWords;

extern StageEventEntityTable g_stageEventEntityTable;

void ClearGameFlagGroup(uint32_t firstFlag);
void *SpawnEntity(const EntitySpawn *source);
void RemoveStageEntities(void);
void RemoveStageEntity(unsigned index);

#endif

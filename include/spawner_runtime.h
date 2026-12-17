#ifndef MML2_SPAWNER_RUNTIME_H
#define MML2_SPAWNER_RUNTIME_H

#include "scalar_types.h"
#include "spawners.h"
#include "state_tables.h"

typedef struct SceneHistoryRecord {
    short id;
    short pad;
    unsigned bits;
} SceneHistoryRecord;

extern void (*g_spawnerKinds[])(Spawner *record);
extern uint32_t g_spawnerFlags;

void UpdateSpawners(void);
void UpdateEntityCellMarks(void);

#define SPAWNER_ENTITY_CELL_MARKS 0x10
#define SPAWNER_TRIGGERS_OFF 0x100

#endif

#ifndef MML2_LISTED_ACTOR_SPAWNS_H
#define MML2_LISTED_ACTOR_SPAWNS_H

#include "entity_spawn.h"
#include "stage_spawner_data.h"

typedef union ListedActorSpawnTable {
    EntitySpawn records[2];
    uint32_t words[10];
} ListedActorSpawnTable;

extern EntitySpawn g_calbaniaBaseFrontTwoActorSpawns[2];

#define LISTED_ACTOR_TYPE_WORD(table, index) ((((ListedActorSpawnTable *)(table))->words + (index) * 5)[1])
#define LISTED_ACTOR_SETTINGS_WORD(table, index) ((((ListedActorSpawnTable *)(table))->words + 2)[(index) * 5])

typedef union ListedCountedActorSpawnTable {
    CountedSpawn records[6];
    uint32_t words[36];
} ListedCountedActorSpawnTable;

#define LISTED_COUNTED_ACTOR_TYPE_WORD(table, index) \
    ((((ListedCountedActorSpawnTable *)(table))->words + (index) * 6)[1])
#define LISTED_COUNTED_ACTOR_SETTINGS_WORD(table, index) \
    ((((ListedCountedActorSpawnTable *)(table))->words + 2)[(index) * 6])

#endif

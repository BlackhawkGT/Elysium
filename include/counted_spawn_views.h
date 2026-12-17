#ifndef MML2_COUNTED_SPAWN_VIEWS_H
#define MML2_COUNTED_SPAWN_VIEWS_H

#include "stage_spawner_data.h"

typedef union CalbaniaBaseFrontSpawnTable {
    CountedSpawn records[9];
    uint32_t words[54];
} CalbaniaBaseFrontSpawnTable;

#define COUNTED_SPAWN_TYPE_WORD(table, index) ((((CalbaniaBaseFrontSpawnTable *)(table))->words + (index) * 6)[1])
#define COUNTED_SPAWN_SETTINGS_WORD(table, index) ((((CalbaniaBaseFrontSpawnTable *)(table))->words + 2)[(index) * 6])

#endif

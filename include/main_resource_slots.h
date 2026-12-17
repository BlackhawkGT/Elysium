#ifndef MML2_MAIN_RESOURCE_SLOTS_H
#define MML2_MAIN_RESOURCE_SLOTS_H

#include "main_resource_table_flags.h"
#include "spawner_operations.h"
#include "game_globals.h"

#define g_triggerSpawner (((uint8_t *)&g_spawnerByKind)[0])

void SetSpawnerKindsEnabled(uint32_t flags, int clear);

#endif

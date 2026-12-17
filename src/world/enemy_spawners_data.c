#include "spawner_runtime.h"
#include "trigger_spawner.h"
#include "state_tables.h"

void UpdateEncounterSpawner(Spawner *encounter);

/* 0x800DD6F4 - update function of each spawner kind */
void (*g_spawnerKinds[])(Spawner *record) = {
    UpdateTriggerSpawner,
    UpdateEncounterSpawner,
    UpdateCountingSpawner,
};

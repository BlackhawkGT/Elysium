#include "spawn_track.h"
#include "spawner_runtime.h"
#include "state_tables.h"
#include "trigger_spawner.h"

void UpdateEncounterSpawner(Spawner *encounter);

/* 0x800DD6F4 - update function of each spawner kind */
void (*g_spawnerKinds[])(Spawner *record) = {
    UpdateTriggerSpawner,
    UpdateEncounterSpawner,
    UpdateCountingSpawner,
};

/* 0x800E0DD0 */
int32_t g_usedSpawnTracks[2] = { 0, 0 };

/* 0x800E0DD8 */
SpawnTrack g_spawnTracks[64] = {
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
    { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } }, { 0, 0, { 0 } },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_enemy_spawners_data[] = {
    {"COMMON/GAME.BIN", &g_spawnTracks, sizeof(g_spawnTracks)},
    {"COMMON/GAME.BIN", &g_usedSpawnTracks, sizeof(g_usedSpawnTracks)},
    {0},
};

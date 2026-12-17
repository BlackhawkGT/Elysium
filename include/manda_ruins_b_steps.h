#ifndef MML2_MANDA_RUINS_B_STEPS_H
#define MML2_MANDA_RUINS_B_STEPS_H

#include "entity.h"
#include "scalar_types.h"

extern int16_t g_mandaRuinsBSpawnDistances[16];

struct SmallSpawnerData;

void *SpawnFrongel(int spawnX, int spawnZ, int spawnSetting, int spawnSetting2);
void SpawnFrongelGroup(struct SmallSpawnerData *group, int spawnSetting);
void SpawnMissingFrongelGroup(struct SmallSpawnerData *group, int spawnSetting);
void MandaRuinsBSpawner_SpawnFrongelsAroundPlayer(SmallEntity *self);

#endif

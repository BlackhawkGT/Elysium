#ifndef MML2_TRIGGER_SPAWNER_H
#define MML2_TRIGGER_SPAWNER_H

#include "spawners.h"

extern void (*g_triggerSpawnerStates[4])(Spawner *);

void UpdateTriggerSpawner(Spawner *record);
void SelectSpawnTriggers(unsigned mode);
void SpawnChosenGroup(Spawner *record);
void RearmSpawner(Spawner *record);
void UpdateCountingSpawner(Spawner *record);
int CountLiveSpawns(Spawner *spawner);

#endif

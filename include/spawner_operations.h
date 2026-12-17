#ifndef MML2_SPAWNER_OPERATIONS_H
#define MML2_SPAWNER_OPERATIONS_H

#include "spawners.h"

int StopSpawnerGroup(Spawner *spawner);
int StopTriggerGroup(void);
int StopCountingGroup(void);
int RestartSpawnerGroup(Spawner *spawner, int group);
int RestartCountingGroup(int group);
uint32_t RestartTriggerGroup(int group);
int GetCountingGroup(void);
void ForgetReleasedSpawns(Spawner *spawner);
void ForgetAllReleasedSpawns(void);

#endif

#ifndef MML2_ENCOUNTER_STEPS_H
#define MML2_ENCOUNTER_STEPS_H

#include "spawners.h"

extern void (*g_encounterSteps[])(Spawner *);

#define AUDIO_CHANNEL_BATTLE_MUSIC 2

extern void (*g_encounterSpawnerStates[])(Spawner *);

void RunEncounter(Spawner *encounter);
void UpdateEncounterSpawner(Spawner *encounter);

#endif

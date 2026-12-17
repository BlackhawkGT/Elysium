#include "encounter_steps.h"
#include "scalar_types.h"

void ResetEncounterSpawner(Spawner *encounter);
void StartEncounterSteps(Spawner *encounter);
void CountEncounterSteps(Spawner *encounter);
void FinishEncounter(Spawner *encounter);
void StartEncounter(Spawner *encounter);
void SpawnFormation(struct Spawner *spawner);
void WaitForNextFormation(struct Spawner *encounter);

/* 0x800DD710 */
void (*g_encounterSpawnerStates[])(Spawner *) = {
    ResetEncounterSpawner, StartEncounterSteps, CountEncounterSteps, RunEncounter, FinishEncounter,
};

/* 0x800DD724 */
void (*g_encounterSteps[])(Spawner *) = {
    StartEncounter,
    SpawnFormation,
    WaitForNextFormation,
};

/* 0x800DD730 */
uint8_t g_encounterStepThresholds[8] = {
    8, 12, 16, 20, 24, 28, 32, 36,
};

/* 0x800DD738 */
uint32_t g_encounterChances[8] = {
    0, 0x10000, 0x200400, 0x82000021, 0x24444442, 0xACA3A873, 0xFFFFFFFF, 0xFFFFFFFF,
};

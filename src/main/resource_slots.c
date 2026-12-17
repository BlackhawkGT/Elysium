#include "main_resource_slots.h"
#include "spawner_operations.h"
#include "game_functions.h"

/* 0x80046424 */
int StopSpawnerGroup(Spawner *spawner)
{
    if (spawner->flagData.bytes.flags == 0x81) {
        DespawnGroup(spawner);
        spawner->flagData.bytes.flags = 1;
        spawner->flagData.bytes.stateData.stateAndStep = 0;
        return 1;
    }
    return 0;
}

static inline int IsNonzeroSpawnerIndex(unsigned index)
{
    return index != 0;
}

/* 0x800463E0 */
/* Only spawner group 0 is stopped. */
int StopTriggerGroup(void)
{
    uint8_t index = g_triggerSpawner;
    if (IsNonzeroSpawnerIndex(index)) {
        return 0;
    }
    return StopSpawnerGroup(&g_spawners.groups[index]);
}

/* 0x8004646C */
/* Only spawner group 0 is stopped. */
int StopCountingGroup(void)
{
    uint8_t index = g_countingSpawner;
    if (IsNonzeroSpawnerIndex(index)) {
        return 0;
    }
    return StopSpawnerGroup(&g_spawners.groups[index]);
}

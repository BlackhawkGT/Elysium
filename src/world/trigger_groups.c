#include "angles.h"
#include "game_functions.h"
#include "game_globals.h"
#include "main_resource_slots.h"
#include "position_math_functions.h"
#include "spawn_group_queries.h"
#include "spawner_operations.h"
#include "world_functions.h"

/* 0x800460BC */
int GetHeadingToSpawner(Actor *entity, PaddedShortVector *spawnerSpot)
{
    Spawner *spawners = g_spawners.groups;
    uint32_t index = g_spawnerByKind.kind.encounter;
    *spawnerSpot = spawners[index].position;
    return ratan2(entity->position.components.x.parts.units - spawnerSpot->x,
                  entity->position.components.z.parts.units - spawnerSpot->z) &
           ANGLE_MASK;
}

/* 0x80046128 */
uint8_t *TrackSpawnFromActiveSpawner(uint8_t *entity, int stageFlag)
{
    Spawner *spawner;
    uint8_t *result;
    if ((signed char)g_triggerSpawner < 0) {
        return 0;
    }
    result = 0;
    {
        Spawner *spawners = g_spawners.groups;
        spawner = spawners + g_spawnerByKind.kind.trigger;
    }
    if ((spawner->flagData.bytes.flags & SPAWNER_GROUP_OUT) != 0) {
        result = TrackSpawnedEntity(spawner->flagData.bytes.kind, (EntityHeader *)entity, stageFlag);
        if (result != 0) {
            spawner->population.group.liveCount++;
        }
    }
    return result;
}

/* 0x800464B0 */
uint32_t SpawnTriggerGroup(int group)
{
    if ((signed char)g_triggerSpawner < 0) {
        return 0;
    }
    return StartSpawnerGroup(&g_spawners.groups[g_spawnerByKind.kind.trigger], group);
}

/* 0x800465C0 */
uint32_t RestartTriggerGroup(int group)
{
    if ((signed char)g_triggerSpawner < 0) {
        return 0;
    }
    return RestartSpawnerGroup(&g_spawners.groups[g_spawnerByKind.kind.trigger], group);
}

/* 0x800466E8 */
int GetTriggerGroup(void)
{
    Spawner *spawner;
    if ((signed char)g_triggerSpawner >= 0) {
        spawner = g_spawners.groups;
        spawner += g_spawnerByKind.kind.trigger;
        if ((spawner->flagData.bytes.flags & SPAWNER_GROUP_OUT) != 0)
            goto found;
    }
    return -1;
found:
    return spawner->population.group.group;
}

/* 0x80046738 */
int GetCountingGroup(void)
{
    Spawner *spawner;
    if (g_countingSpawner >= 0) {
        spawner = g_spawners.groups;
        spawner += g_spawnerByKind.kind.counting;
        if ((spawner->flagData.bytes.flags & SPAWNER_GROUP_OUT) != 0)
            goto found;
    }
    return -1;
found:
    return spawner->population.group.group;
}

/* 0x80046788 */
int GetTriggerGroupAlive(void)
{
    Spawner *spawner;
    if ((signed char)g_triggerSpawner < 0)
        return -1;
    spawner = g_spawners.groups;
    spawner += g_spawnerByKind.kind.trigger;
    if ((spawner->flagData.bytes.flags & SPAWNER_GROUP_OUT) != 0)
        return spawner->population.group.liveCount;
    return 0;
}

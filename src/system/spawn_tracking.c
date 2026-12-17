#include "game_functions.h"
#include "world_functions.h"
#include "formation_state.h"
#include "encounters.h"
#include "main_resource_table_flags.h"
#include "spawn_track.h"
#include "spawner_operations.h"
#include "entity_lifetime_functions.h"
#include "game_globals.h"
#include "spawners.h"
#include "player_struct.h"

/* 0x800461B8 */
uint8_t *TrackCountingSpawn(void *entity, int stageFlag)
{
    Spawner *spawner;
    uint8_t *tracked;
    if (g_countingSpawner < 0) {
        return 0;
    }
    spawner = &g_spawners.groups[g_spawnerByKind.kind.counting];
    tracked = TrackSpawnedEntity(spawner->flagData.bytes.kind, entity, stageFlag);
    if (tracked != 0) {
        spawner->population.group.liveCount++;
    }
    return tracked;
}

/* 0x800467D8 */
unsigned int GetCountingGroupAlive(void)
{
    Spawner *spawner;
    if (g_countingSpawner < 0)
        return -1;
    spawner = &g_spawners.groups[g_spawnerByKind.kind.counting];
    return spawner->population.group.liveCount;
}

/* 0x80046814 */
int PlaceEncounterSpawnerAtPlayer(void)
{
    Player *player;
    Spawner *spawner;

    if ((signed char)g_spawnerByKind.kind.encounter < 0) {
        return 0;
    }
    spawner = &g_spawners.groups[g_spawnerByKind.kind.encounter];
    player = &g_player;
    if (spawner->flagData.bytes.flags == 1) {
        if (spawner->flagData.bytes.stateData.bytes.state == 2) {
            spawner->position.x = player->position.components.x.parts.units;
            spawner->position.y = player->position.components.y.parts.units;
            spawner->position.z = player->position.components.z.parts.units;
            spawner->heading = player->rotation.heading;
            spawner->spawnHeading = player->rotationOffset.heading;
            spawner->flagData.bytes.stateData.stateAndStep = 3;
            return 1;
        }
    }
    return 0;
}

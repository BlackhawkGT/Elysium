#include "game_functions.h"
#include "game_globals.h"
#include "main_resource_table_flags.h"
#include "scalar_types.h"
#include "spawners.h"
#include "spawn_track.h"
#include "entity_lifetime_functions.h"
#include "spawn_tracking.h"
#include "spawner_operations.h"

/* 0x80046610 */
int RestartSpawnerGroup(Spawner *spawner, int group)
{
    uint8_t flags = spawner->flagData.bytes.flags;
    if ((flags & 1) != 0) {
        if ((flags & SPAWNER_GROUP_OUT) != 0)
            DespawnGroup(spawner);
        spawner->population.group.group = (uint8_t)group;
        spawner->population.group.liveCount = 0;
        spawner->population.group.lostOne = 0;
        SpawnGroup(spawner, 0, group);
        spawner->flagData.bytes.flags = 0x81;
        spawner->flagData.bytes.stateData.stateAndStep = 2;
        return 1;
    }
    return 0;
}

/* 0x80046500 */
int StartSpawnerGroup(Spawner *spawner, int group)
{
    if (spawner->flagData.bytes.flags == 1) {
        spawner->population.group.group = (uint8_t)group;
        spawner->population.group.liveCount = 0;
        spawner->population.group.lostOne = 0;
        SpawnGroup(spawner, 0, group);
        spawner->flagData.bytes.flags = 0x81;
        spawner->flagData.bytes.stateData.stateAndStep = 2;
        return 1;
    }
    return 0;
}

/* 0x80046698 */
int RestartCountingGroup(int group)
{
    Spawner *spawner;
    if (g_countingSpawner < 0)
        return 0;
    spawner = &g_spawners.groups[g_spawnerByKind.kind.counting];
    return RestartSpawnerGroup(spawner, group);
}

/* 0x80046564 */
int SpawnCountingGroup(int group)
{
    Spawner *spawner;
    if ((signed char)g_spawnerByKind.kind.counting < 0)
        return 0;
    spawner = &g_spawners.groups[g_spawnerByKind.kind.counting];
    spawner->population.group.group = (uint8_t)group;
    spawner->population.group.lostOne = 0;
    SpawnGroup(spawner, 0, group);
    return 1;
}

/* 0x80046900 */
void RestartSpawners(void)
{
    Spawner *spawner;
    int i;

    for (i = 1; i >= 0; i--) {
        g_usedSpawnTracks[i] = 0;
    }
    if ((signed char)g_spawnerByKind.kind.trigger >= 0) {
        spawner = &g_spawners.groups[g_spawnerByKind.kind.trigger];
        spawner->population.group.liveCount = 0;
        spawner->flagData.bytes.flags = 1;
        spawner->flagData.bytes.stateData.stateAndStep = 0;
    }
    if ((signed char)g_spawnerByKind.kind.counting >= 0) {
        spawner = &g_spawners.groups[g_spawnerByKind.kind.counting];
        spawner->population.group.liveCount = 0;
        spawner->flagData.bytes.flags = 1;
        spawner->flagData.bytes.stateData.stateAndStep = 0;
    }
    if ((signed char)g_spawnerByKind.kind.encounter >= 0) {
        spawner = &g_spawners.groups[g_spawnerByKind.kind.encounter];
        spawner->population.group.liveCount = 0;
        spawner->flagData.bytes.flags = 1;
        spawner->flagData.bytes.stateData.stateAndStep = 1;
        g_nextEncounterMusicMode = 1;
    }
}

/* 0x80046A7C */
void ForgetReleasedSpawns(Spawner *spawner)
{
    uint32_t i;
    uint32_t remaining;
    uint32_t bit;
    SpawnTrack *track;
    uint32_t trackByte;
    uint32_t *const *masks;
    int *usedMasks;
    usedMasks = g_usedSpawnTracks;
    for (i = 0; i < 2; i++, usedMasks++) {
        track = SPAWN_TRACK_GROUPS[i];
        remaining = *usedMasks;
        bit = 0x80000000;
        while (remaining != 0) {
            if ((int)remaining < 0) {
                trackByte = track->poolAndKind;
                if ((trackByte & 3) == spawner->flagData.bytes.kind) {
                    switch (track->poolAndKind & 0xf0) {
                        case 0x20:
                            trackByte = track->slot;
                            if ((int)(g_actorReleaseMask << trackByte) < 0) {
                                *usedMasks ^= bit;
                                spawner->population.group.liveCount--;
                            }
                            break;
                        case 0x60:
                            masks = g_modelReleaseMasks;
                            trackByte = track->slot;
                            if ((int)(*masks[trackByte >> 5] << trackByte) < 0) {
                                *usedMasks ^= bit;
                                spawner->population.group.liveCount--;
                            }
                            break;
                        case 0xa0:
                            masks = g_unitReleaseMasks;
                            trackByte = track->slot;
                            if ((int)(*masks[trackByte >> 5] << trackByte) < 0) {
                                *usedMasks ^= bit;
                                spawner->population.group.liveCount--;
                            }
                            break;
                        case 0xe0:
                            trackByte = track->slot;
                            if ((int)(g_smallEntityReleaseMask << trackByte) < 0) {
                                *usedMasks ^= bit;
                                spawner->population.group.liveCount--;
                            }
                            break;
                    }
                }
            }
            remaining <<= 1;
            bit >>= 1;
            track++;
        }
    }
}

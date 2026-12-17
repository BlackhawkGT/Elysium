#include "scalar_types.h"
#include "gameplay_state.h"
#include "spawners.h"
#include "spawn_track.h"
#include "spawn_tracking.h"
#include "trigger_spawner.h"
#include "main_resource_bits.h"

extern uint32_t g_spawnerFlags;
extern uint32_t g_usedEntityCellMarks;

static inline int HasMoreChecks(int count)
{
    return count != 0;
}

/* 0x800D9584 */
void ResetSpawners(uint32_t settings)
{
    int kind;
    int spawnerCount;
    unsigned k;
    uint32_t kindsLeft;
    Spawner *spawner;
    spawner = g_spawners.groups;
    k = 2;
    do {
        spawner->flagData.bytes.flags = 0;
        ++spawner;
    } while (HasMoreChecks(k--));
    g_spawnerByKind.all = 0xffffffff;
    spawnerCount = 0;
    kindsLeft = settings & 0xf;
    kind = 0;
    if (kindsLeft != 0) {
        do {
            if ((kindsLeft & 1) != 0) {
                spawner = &g_spawners.groups[spawnerCount];
                spawner->flagData.bytes.flags = 1;
                spawner->flagData.bytes.kind = kind;
                spawner->flagData.bytes.stateData.stateAndStep = 0;
                spawner->population.counters = 0;
                g_spawnerByKind.index[kind] = spawnerCount;
                spawnerCount++;
            }
            kind++;
            kindsLeft >>= 1;
        } while (kindsLeft != 0);
    }
    for (k = 0; k < 4; k++) {
        g_gameplayState.stageFlags[k] = 0;
    }
    g_gameplayState.attackClaimFlags.word = 0;
    for (k = 0; k < 2; k++) {
        g_usedSpawnTracks[k] = 0;
    }
    g_spawnerFlags = settings;
    g_usedEntityCellMarks = 0;
}

/* 0x800D9C14 */
int CountLiveSpawns(Spawner *spawner)
{
    uint32_t i;
    uint32_t bit;
    uint32_t inUse;
    SpawnTrack *track;
    int *usedMasks;
    uint32_t index;
    usedMasks = g_usedSpawnTracks;
    for (i = 0; i < 2; i++, usedMasks++) {
        track = SPAWN_TRACK_GROUPS[i];
        inUse = *usedMasks;
        bit = 0x80000000;
        while (inUse != 0) {
            if ((int)inUse < 0 && (track->poolAndKind & 3) == spawner->flagData.bytes.kind) {
                switch (track->poolAndKind & 0xf0) {
                    case 0x20:
                        if ((int)(g_actorLiveMask << track->slot) >= 0) {
                            SetStageFlag(track->stageFlagData.stageFlag);
                            *usedMasks ^= bit;
                            spawner->population.group.lostOne = 1;
                            spawner->population.group.liveCount--;
                        }
                        break;
                    case 0x60:
                        index = track->slot;
                        if ((g_modelLiveMasks[index >> 5] << index) >= 0) {
                            SetStageFlag(track->stageFlagData.stageFlag);
                            *usedMasks ^= bit;
                            spawner->population.group.lostOne = 1;
                            spawner->population.group.liveCount--;
                        }
                        break;
                    case 0xa0:
                        index = track->slot;
                        if ((int)(g_unitLiveMask[index >> 5] << index) >= 0) {
                            SetStageFlag(track->stageFlagData.stageFlag);
                            *usedMasks ^= bit;
                            spawner->population.group.lostOne = 1;
                            spawner->population.group.liveCount--;
                        }
                        break;
                    case 0xe0:
                        if ((int)(g_smallEntityLiveMask << track->slot) >= 0) {
                            SetStageFlag(track->stageFlagData.stageFlag);
                            *usedMasks ^= bit;
                            spawner->population.group.lostOne = 1;
                            spawner->population.group.liveCount--;
                        }
                        break;
                }
            }
            inUse <<= 1;
            bit >>= 1;
            track++;
        }
    }
    return spawner->population.group.liveCount;
}

/* 0x800D9DCC */
void DespawnGroup(Spawner *spawner)
{
    uint32_t i;
    uint32_t bit;
    uint32_t inUse;
    SpawnTrack *track;
    uint32_t index;
    int *usedMasks;
    usedMasks = g_usedSpawnTracks;
    for (i = 0; i < 2; i++, usedMasks++) {
        track = SPAWN_TRACK_GROUPS[i];
        inUse = *usedMasks;
        bit = 0x80000000;
        while (inUse != 0) {
            if ((int)inUse < 0 && (track->poolAndKind & 0xf) == spawner->flagData.bytes.kind) {
                switch (track->poolAndKind & 0xf0) {
                    case 0x20:
                        index = track->slot;
                        if ((int)(g_actorLiveMask << index) < 0) {
                            RemoveActor(&g_actors[index]);
                        } else {
                            SetStageFlag(track->stageFlagData.stageFlag);
                        }
                        *usedMasks ^= bit;
                        break;
                    case 0x60:
                        index = track->slot;
                        if ((g_modelLiveMasks[index >> 5] << index) < 0) {
                            RemoveModel(&g_models[index]);
                        } else {
                            SetStageFlag(track->stageFlagData.stageFlag);
                        }
                        *usedMasks ^= bit;
                        break;
                    case 0xa0:
                        index = track->slot;
                        if ((int)(g_unitLiveMask[index >> 5] << index) < 0) {
                            RemoveUnit(&g_units[index]);
                        } else {
                            SetStageFlag(track->stageFlagData.stageFlag);
                        }
                        *usedMasks ^= bit;
                        break;
                    case 0xe0:
                        index = track->slot;
                        if ((int)(g_smallEntityLiveMask << index) < 0) {
                            RemoveSmallEntity(&g_smallEntities[index]);
                        } else {
                            SetStageFlag(track->stageFlagData.stageFlag);
                        }
                        *usedMasks ^= bit;
                        break;
                }
            }
            inUse <<= 1;
            bit >>= 1;
            track++;
        }
    }
}

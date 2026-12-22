#include "angles.h"
#include "area_transition.h"
#include "callbacks_entity.h"
#include "dialogue_event.h"
#include "encounters.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_cell_marks.h"
#include "entity_spawn.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "main_resource_bits.h"
#include "scalar_types.h"
#include "spawn_track.h"
#include "spawn_tracking.h"
#include "spawner_operations.h"
#include "spawner_runtime.h"
#include "spawners.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "world_functions.h"

/* 0x800DD700 */
void (*g_triggerSpawnerStates[4])(Spawner *) = {
    WaitForSpawnTrigger,
    SpawnChosenGroup,
    WatchSpawnedGroup,
    RearmSpawner,
};

/* 0x800D97EC */
void WaitForSpawnTrigger(Spawner *record)
{
    unsigned char *player = (uint8_t *)&g_player;
    SpawnTrigger *trigger = g_stageSpawnTriggers[record->population.group.triggerList];
    if (!(g_spawnerFlags & SPAWNER_TRIGGERS_OFF) && !g_areaTransition.state) {
        while ((signed char)trigger->end != -1) {
            if (IsInTriggerArea(player, trigger, 0)) {
                record->population.group.group = trigger->group;
                record->population.group.liveCount = 0;
                record->population.group.lostOne = 0;
                SpawnGroup(record, (signed char)trigger->flags & SPAWN_TRIGGER_MIRROR, trigger->group);
                record->flagData.bytes.flags = 0x81;
                record->flagData.bytes.stateData.stateAndStep = 2;
                WatchSpawnedGroup(record);
                return;
            }
            trigger++;
        }
    }
}

/* 0x800D9B00 */
void SpawnChosenGroup(Spawner *record)
{
    record->population.group.liveCount = 0;
    record->population.group.lostOne = 0;
    SpawnGroup(record, 0, record->population.group.group);
    record->flagData.bytes.flags = 0x81;
    record->flagData.bytes.stateData.stateAndStep = 2;
    WatchSpawnedGroup(record);
}

/* 0x800DA018 */
void RearmSpawner(Spawner *record)
{
    DespawnGroup(record);
    record->flagData.bytes.stateData.stateAndStep = 0;
}

/* 0x800DA040 */
void UpdateCountingSpawner(Spawner *record)
{
    record->flagData.bytes.flags = 0x81;
    if (record->population.group.liveCount)
        CountLiveSpawns(record);
}

/* 0x800D97B0 */
void UpdateTriggerSpawner(Spawner *record)
{
    g_triggerSpawnerStates[record->flagData.bytes.stateData.bytes.state](record);
}

/* 0x800D9664 */
void SelectSpawnTriggers(unsigned mode)
{
    Spawner *record = g_spawners.groups;
    unsigned count = 2;
    do {
        if (record->flagData.bytes.flags)
            record->population.group.triggerList = mode;
        ++record;
    } while (count-- > 0);
    g_attackClaimFlagsWord = 0;
}

/* 0x800D9B4C */
void WatchSpawnedGroup(Spawner *record)
{
    SpawnTrigger *trigger;
    unsigned char *player;
    CountLiveSpawns(record);
    if (!record->population.group.liveCount) {
        record->flagData.bytes.flags = 1;
        record->flagData.bytes.stateData.stateAndStep = 3;
        return;
    }
    trigger = g_stageSpawnTriggers[record->population.group.triggerList];
    player = (uint8_t *)&g_player;
    while ((signed char)trigger->end != -1) {
        if (trigger->group == record->population.group.group && IsInTriggerArea(player, trigger, 1)) {
            record->flagData.bytes.flags = 1;
            record->flagData.bytes.stateData.stateAndStep = 3;
            return;
        }
        trigger++;
    }
}

/* 0x800DA070 */
void UpdateEntityCellMarks(void)
{
    uint32_t entityId;
    uint32_t markValue;
    EntityPosition *entityPosition;
    uint32_t markBit;
    uint32_t *mark;
    uint32_t usedMarks;
    mark = g_entityCellMarks;
    markBit = 0x80000000;
    usedMarks = g_usedEntityCellMarks;
    while (usedMarks != 0) {
        if ((int)usedMarks < 0) {
            markValue = *mark;
            entityId = markValue >> 24;
            switch (entityId & 0xe0) {
                case 0x20:
                    entityId -= ACTOR_FIRST_INDEX;
                    if ((int32_t)(g_actorLiveMask << entityId) >= 0) {
                        g_usedEntityCellMarks ^= markBit;
                    }
                    entityPosition = &g_actors[entityId].position.coordinates;
                    break;
                case 0x60:
                case 0x80:
                    entityId -= MODEL_FIRST_INDEX;
                    if ((int32_t)((uint32_t)g_modelLiveMasks[entityId >> 5] << (entityId & 0x1f)) >= 0) {
                        g_usedEntityCellMarks ^= markBit;
                    }
                    entityPosition = &g_models[entityId].position.coordinates;
                    break;
                default:
                    entityPosition = (EntityPosition *)0;
                    break;
            }
            markValue = (markValue & 0xffff0000) | (entityPosition->x.parts.units & 0xff00) |
                        ((uint16_t)entityPosition->z.parts.units >> 8);
            *mark = markValue;
        }
        mark++;
        usedMarks <<= 1;
        markBit >>= 1;
    }
}

/* 0x800DA2DC */
uint8_t *TrackSpawnedEntity(int trackType, EntityHeader *entity, int stageFlag)
{
    uint32_t usage;
    uint32_t entityPool;
    uint32_t encodedKind;
    int word;
    unsigned bit;
    SpawnTrack *track = g_spawnTracks;
    for (word = 0; word < 2; word++) {
        usage = g_usedSpawnTracks[word];
        bit = 31;
        do {
            if ((int32_t)usage >= 0) {
                entityPool = GetEntityPool(entity->index);
                encodedKind = (entityPool & ~0xf) | trackType;
                track->poolAndKind = encodedKind;
                track->slot = entity->index - entityPool;
                track->stageFlagData.stageFlag = stageFlag;
                g_usedSpawnTracks[word] |= 1u << bit;
                return (uint8_t *)track;
            }
            track++;
            usage <<= 1;
        } while (bit-- > 0);
    }
    return 0;
}

/* 0x800D96A0 */
void UpdateSpawners(void)
{
    SceneHistoryRecord *history;
    /* Dead code - this stack space is never used. */
    int unused[2];
    if (!g_eventSceneFlags && !g_dialogueEvent.active) {
        Spawner *record = g_spawners.groups;
        unsigned count = 2;
        do {
            if (record->flagData.bytes.flags)
                g_spawnerKinds[record->flagData.bytes.kind](record);
            ++record;
        } while (count-- > 0);
    }
    if (g_spawnerFlags & SPAWNER_ENTITY_CELL_MARKS)
        UpdateEntityCellMarks();
    g_attackClaimFlagsWord <<= 16;
    if (g_areaSignals) {
        /* Moves each signal's bits from this frame to last frame. */
        history = (SceneHistoryRecord *)g_areaSignals;
        while (history->id >= 0) {
            history->bits >>= 16;
            ++history;
        }
    }
}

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

/* 0x800D98E8 */
void SpawnGroup(Spawner *spawner, int mirror, int index)
{
    FlaggedEntitySpawn *spawn;
    uint8_t *entity;
    int angle;
    spawn = (FlaggedEntitySpawn *)g_stageSpawnGroups[index];
    if ((signed char)spawn->flags == -1)
        return;
    do {
        if (IsStageFlagSet(spawn->stageFlag) == 0) {
            angle = 0;
            if (mirror != 0 && (spawn->slot & 0x80) != 0) {
                angle = ANGLE_180;
            }
            switch (spawn->pool) {
                case 0x20:
                    entity = CreateActor();
                    if (entity == 0)
                        break;
                    if (TrackSpawnedEntity(spawner->flagData.bytes.kind, (struct EntityHeader *)entity,
                                           spawn->stageFlag) == 0)
                        break;
                    CopySpawnSettings(entity, spawn);
                    PlaceSpawnedEntity(entity, &spawn->x, angle);
                    spawner->population.group.liveCount++;
                    break;
                case 0x60:
                    entity = CreateStageModel();
                    if (entity == 0)
                        break;
                    if (TrackSpawnedEntity(spawner->flagData.bytes.kind, (struct EntityHeader *)entity,
                                           spawn->stageFlag) == 0)
                        break;
                    CopySpawnSettings(entity, spawn);
                    PlaceSpawnedEntity(entity, &spawn->x, angle);
                    spawner->population.group.liveCount++;
                    break;
                case 0xa0:
                    entity = CreateStageUnit();
                    if (entity == 0)
                        break;
                    if (TrackSpawnedEntity(spawner->flagData.bytes.kind, (struct EntityHeader *)entity,
                                           spawn->stageFlag) == 0)
                        break;
                    CopySpawnSettings(entity, spawn);
                    ((Unit *)entity)->position.x = spawn->x;
                    ((Unit *)entity)->position.y = spawn->y;
                    ((Unit *)entity)->position.z = spawn->z;
                    spawner->population.group.liveCount++;
                    break;
                case 0xe0:
                    entity = CreateSmallEntity();
                    if (entity == 0)
                        break;
                    if (TrackSpawnedEntity(spawner->flagData.bytes.kind, (struct EntityHeader *)entity,
                                           spawn->stageFlag) == 0)
                        break;
                    CopySpawnSettings(entity, spawn);
                    ((SmallEntity *)entity)->position.x = spawn->x;
                    ((SmallEntity *)entity)->position.y = spawn->y;
                    ((SmallEntity *)entity)->position.z = spawn->z;
                    spawner->population.group.liveCount++;
                    break;
            }
        }
        spawn++;
    } while ((signed char)spawn->flags != -1);
}

static inline int HasMoreSpawners(int remaining)
{
    return remaining != 0;
}

/* 0x80046A24 */
void ForgetAllReleasedSpawns(void)
{
    Spawner *record = g_spawners.groups;
    int remaining = 2;
    do {
        if (record->flagData.bytes.flags != 0) {
            ForgetReleasedSpawns(record);
        }
        record++;
    } while (HasMoreSpawners(remaining--));
}

#include "area_transition.h"
#include "dialogue_event.h"
#include "trigger_spawner.h"
#include "gameplay_state.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "spawn_track.h"
#include "spawners.h"
#include "world_functions.h"
#include "state_tables.h"
#include "entity_cell_marks.h"
#include "spawner_runtime.h"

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

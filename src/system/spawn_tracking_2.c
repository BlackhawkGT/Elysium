#include "entity.h"
#include "game_globals.h"
#include "world_functions.h"
#include "spawners.h"
#include "formation_state.h"
#include "encounters.h"

/* 0x80046234 */
uint8_t *TrackEncounterSpawn(EntityHeader *entity, int trackType, int stageFlag)
{
    Spawner *spawner;
    uint8_t *tracked;
    EncounterFormation *formation;

    if (g_spawnerByKind.kind.encounter != 0) {
        return 0;
    }
    spawner = &g_spawners.groups[g_spawnerByKind.kind.encounter];
    tracked = 0;
    if (spawner->flagData.bytes.flags & SPAWNER_GROUP_OUT) {
        formation = g_formationState.currentFormation;
        if (trackType < 0) {
            stageFlag = formation->leaveFrames;
            trackType = formation->selection.pick & 0xC;
        }
        tracked = TrackSpawnedEntity(trackType | spawner->flagData.bytes.kind, entity, stageFlag);
        if (tracked != 0) {
            spawner->population.group.liveCount++;
        }
    }
    return tracked;
}

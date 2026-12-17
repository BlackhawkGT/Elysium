#include "defense_platform_ab_loading.h"
#include "message_ids.h"
#include "stage_spawn_spots.h"
#include "zimmerman_spawn_tables.h"
#include "angles.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "main_resource_bits.h"
#include "stage_data.h"
#include "machine_hit_state_callbacks.h"


/* 0x800F9E04 */
void CountLiveModelsAndSpawnWave(SmallEntity *spawner)
{
    uint16_t *modelIndex;
    int liveCount;
    int i;
    int previous;
    int flagSet;
    Actor *actor;
    modelIndex = (uint16_t *)&spawner->position;
    liveCount = 0;
    i = 3;
    do {
        if (*modelIndex != 0) {
            if (((g_models + (*modelIndex - MODEL_FIRST_INDEX))->flags & ENTITY_ACTIVE) == 0) {
                *modelIndex = 0;
            } else {
                liveCount++;
            }
        }
        modelIndex++;
        previous = i;
        i--;
    } while (previous != 0);
    spawner->subPhase = liveCount;
    flagSet = IsGameFlagSet(0x683);
    if (flagSet == 0 && liveCount == 0) {
        SpawnMessageTriggerVariant0(MESSAGE_DEFENSE_PLATFORM_B_CONTAINERS_DESTROYED);
        SetGameFlag(0x683);
    }
    actor = g_actors + (*(signed char *)&spawner->spawn.settings.spawnSetting2 - ACTOR_FIRST_INDEX);
    if (*(signed char *)&spawner->spawn.settings.spawnSetting3 != 0 &&
        *(signed char *)&actor->spawn.settings.spawnSetting == 0) {
        actor->spawn.settings.spawnSetting = 1;
        spawner->spawn.settings.spawnSetting3 = 0;
    }
    spawner->spawn.settings.spawnSetting4 = (liveCount < 4 && *(signed char *)&actor->spawn.settings.spawnSetting == 0);
}

/* 0x800F991C */
void SpawnZimmermanWaveAndSetActorVariant(SmallEntity *spawner, void *data)
{
    SmallSpawnerData *spotIndices = (SmallSpawnerData *)&spawner->data;
    int spawned;
    int result;
    int flagSet;
    spawned = 0;
    if (spawner->phase == 0) {
        SetListedActorVariantUnlessFlag((uint8_t *)spotIndices, g_zimmermanFirstSpawn, 2);
        ENTITY_START_PHASE(spawner, 1);
    }
    if (SpawnZimmermanFromStageFlag(spawner, &g_zimmermanSpawnPlaces[spotIndices->extra.actors.actorA],
                                    &g_zimmermanTargets[spotIndices->extra.actors.actorB],
                                    g_zimmermanWaveFirstSpawn) != 0) {
        PickNextSpawnSpots(spotIndices);
        spotIndices->timer2Data.group.groupStatus = 1;
        spawned = 1;
    }
    flagSet = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_1_FREE);
    if (flagSet != 0 && (flagSet = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_2_FREE), flagSet != 0) &&
        spawned == 0) {
        result = SpawnZimmermanFromStageFlag(spawner, &g_zimmermanSpawnPlaces[spotIndices->extra.actors.actorA],
                                             &g_zimmermanTargets[spotIndices->extra.actors.actorB],
                                             g_zimmermanWaveSecondSpawn);
        if (result == 0) {
            return;
        }
        PickNextSpawnSpots(spotIndices);
        return;
    }
    result = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_3_FREE);
    if (result != 0 && (result = IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_4_FREE), result != 0) &&
        (result =
             SpawnZimmermanFromStageFlag(spawner, &g_zimmermanSpawnPlaces[spotIndices->extra.actors.actorA],
                                         &g_zimmermanTargets[spotIndices->extra.actors.actorB], g_zimmermanNextSpawn),
         result != 0)) {
        PickNextSpawnSpots(spotIndices);
    }
}

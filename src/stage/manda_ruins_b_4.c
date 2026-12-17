#include "gameplay_state.h"
#include "manda_ruins_b_spawns.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "stage_spawner_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "player.h"
#include "entity_allocators.h"
int MandaRuinsBSpawner_SpawnFrongelPair();


/* 0x800FE4F0 */
void MandaRuinsBSpawner_Init(SmallEntity *self)
{
    SmallSpawnerData *spawnerData;
    SmallSpawnerData *signalData;
    Unit *unit;
    FrongelPairSpawn *pairs;
    int pairCount;
    int i;
    ZeroWordRange(&self->data, &self->data.words[1]);
    switch (self->variant) {
        case 0:
            signalData = SMALL_SPAWNER_DATA(self);
            signalData->timer2Data.signals.waitSignal = FindAreaSignal(0x20, 0x24, 0);
            signalData->timer2Data.signals.signal = 0;
            break;
        case 1:
            spawnerData = SMALL_SPAWNER_DATA(self);
            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) == 0) {
                pairCount = 2;
                pairs = g_mandaRuinsBFrongelPairs;
            } else {
                pairCount = 3;
                pairs = g_mandaRuinsBFrongelPairsLater;
            }
            for (i = 0; i < pairCount; i++) {
                spawnerData->extra.actorIndices[i] = MandaRuinsBSpawner_SpawnFrongelPair(pairs);
                pairs++;
            }
            break;
        case 3:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) != 0) {
                SpawnTriggerGroup(0);
            }
            RemoveSmallEntity(self);
            break;
        case 4:
            /* The US version limits this electric-floor switch to the first five story sections. */
            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) != 0
#if !MML2_REGION_JP
                && g_gameplayState.storyProgress < 5
#endif
            ) {
                SpawnTriggerGroup(7);
                ClearGameFlag(FLAG_ELECTRIC_FLOORS_OFF);
                unit = CreateCommonUnit();
                if (unit != 0) {
                    unit->flags = 1;
                    unit->type = 2;
                    unit->spawnFlags |= 2;
                    unit->variant = 0;
                    unit->spawn.settings.spawnSetting = 4;
                }
            } else {
                SpawnTriggerGroup(6);
                SetGameFlag(FLAG_ELECTRIC_FLOORS_OFF);
            }
            RemoveSmallEntity(self);
            break;
        case 5:
            if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) != 0) {
                SpawnTriggerGroup(1);
            } else {
                SpawnTriggerGroup(9);
            }
            RemoveSmallEntity(self);
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800FEADC */
void MandaRuinsBSpawner_Variant1(SmallEntity *self)
{
    uint32_t count;
    FrongelPairSpawn *table;
    Actor *frongel;
    uint32_t index;
    uint8_t *spawned = self->data.bytes;
    if (IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED) == 0) {
        count = 2;
        table = g_mandaRuinsBFrongelPairs;
    } else {
        count = 3;
        table = g_mandaRuinsBFrongelPairsLater;
    }
    while (count-- > 0) {
        index = spawned[count];
        if (index != 0) {
            frongel = &g_actors[index - ACTOR_FIRST_INDEX];
            if ((frongel->flags & ENTITY_ACTIVE) != 0 && frongel->type == 0x31) {
                TrackCountingSpawn(&g_actors[(signed char)frongel->spawn.settings.spawnSetting4],
                                   table[count].secondFlag);
            }
        }
    }
    RemoveSmallEntity(self);
}

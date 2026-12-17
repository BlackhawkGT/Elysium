#include "dialogue_event.h"
#include "manda_ruins_stage.h"
#include "game_functions.h"
#include "game_macros.h"
#include "effects_small.h"
#include "entity.h"
#include "game_globals.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "random.h"
#include "scalar_types.h"
#include "spawn_group_queries.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "flag_names.h"
#include "main_resource_bits.h"

/* 0x800FF850 */
void MandaRuinsASpawner_Init(SmallEntity *self)
{
    ZeroWordRange(&self->data, &self->data.words[1]);
    ENTITY_START_STATE(self, 1);
    MandaRuinsASpawner_RunVariant(self);
}

/* 0x800FF9C8 */
void MandaRuinsASpawner_WaitForFirstWaveDefeated(SmallEntity *self)
{
    if (GetTriggerGroupAlive() == 0) {
        SetGameFlag(FLAG_MANDA_RUINS_A_FIRST_WAVE_DEFEATED);
        RemoveSmallEntity(self);
    }
}

/* 0x800FFA04 */
void SpawnJakkoKind2AtRandomSpots(SmallEntity *self)
{
    int flagSet;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    if (g_eventSceneFlags != 0) {
        return;
    }
    if (g_dialogueEvent.active != 0) {
        return;
    }
    flagSet = IsStageFlagSet(STAGE_FLAG_MANDA_RUINS_A_JAKKO_1_DEFEATED);
    if (flagSet != 0) {
        g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
        SpawnCountedJakkoKind2(&g_jakkoKind2SpawnSpots[g_randomSeed & 3], STAGE_FLAG_MANDA_RUINS_A_JAKKO_1_DEFEATED);
        if (--data->extra.actors.waveRow == 0) {
            RemoveSmallEntity(self);
            return;
        }
    }
    flagSet = IsStageFlagSet(STAGE_FLAG_MANDA_RUINS_A_JAKKO_2_DEFEATED);
    if (flagSet != 0) {
        g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
        SpawnCountedJakkoKind2(&g_jakkoKind2SpawnSpots[g_randomSeed & 3], STAGE_FLAG_MANDA_RUINS_A_JAKKO_2_DEFEATED);
        if (--data->extra.actors.waveRow == 0) {
            RemoveSmallEntity(self);
            return;
        }
    }
    flagSet = IsStageFlagSet(STAGE_FLAG_MANDA_RUINS_A_JAKKO_3_DEFEATED);
    if (flagSet == 0) {
        return;
    }
    g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
    SpawnCountedJakkoKind2(&g_jakkoKind2SpawnSpots[g_randomSeed & 3], STAGE_FLAG_MANDA_RUINS_A_JAKKO_3_DEFEATED);
    if (--data->extra.actors.waveRow != 0) {
        return;
    }
    RemoveSmallEntity(self);
}

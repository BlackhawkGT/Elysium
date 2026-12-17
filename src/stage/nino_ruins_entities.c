#include "animation_pose_build.h"
#include "carryable_actor_data.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "world_functions.h"

/* 0x800F86A4 */
void SpawnNinoRuinsDEntities(SmallEntity *spawner)
{
    EntityHeader *second;
    EntityHeader *first;
    ZeroWordRange(&spawner->data.words[0], &spawner->data.words[1]);
    switch (g_currentArea) {
        case 2:
            first = SpawnStageEntity(&g_ninoRuinsDArea2Entity);
            if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED))
                first->spawn.settings.spawnSetting3 = 1;
            break;
        case 7:
            first = SpawnStageEntity(&g_ninoRuinsDArea7Crates[0]);
            second = SpawnStageEntity(&g_ninoRuinsDArea7Crates[1]);
            if (IsGameFlagSet(FLAG_NINO_RUINS_D_DRAINED)) {
                first->spawn.settings.spawnSetting3 = 1;
                second->spawn.settings.spawnSetting3 = 1;
            }
            break;
    }
    ENTITY_START_STATE(spawner, 1);
}

/* 0x800F6830 */
void SpawnNinoRuinsBEntities(SmallEntity *spawner)
{
    EntityHeader *second;
    EntityHeader *first;
    ZeroWordRange(&spawner->data.words[0], &spawner->data.words[1]);
    switch (g_currentArea) {
        case 3:
            first = SpawnStageEntity(&g_ninoRuinsBArea3Entity);
            if (!IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED))
                first->spawn.settings.spawnSetting3 = 1;
            break;
        case 4:
            first = SpawnStageEntity(&g_ninoRuinsBArea4Crates[0]);
            second = SpawnStageEntity(&g_ninoRuinsBArea4Crates[1]);
            if (!IsGameFlagSet(FLAG_NINO_RUINS_B_FLOODED)) {
                first->spawn.settings.spawnSetting3 = 1;
                second->spawn.settings.spawnSetting3 = 1;
            }
            break;
        case 5:
            SpawnStageEntity(&g_ninoRuinsBArea5Models[0]);
            SpawnStageEntity(&g_ninoRuinsBArea5Models[1]);
            SpawnStageEntity(&g_ninoRuinsBArea5Models[2]);
            break;
    }
    ENTITY_START_STATE(spawner, 1);
}

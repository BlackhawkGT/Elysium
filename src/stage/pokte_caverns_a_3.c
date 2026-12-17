#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_functions.h"
#include "main_resource_bits.h"

/* 0x800FCD54 */
void PokteCavernsA_SpawnGroup4AndMirumijeeAmbushSpawner(SmallEntity *spawner)
{
    SmallEntity *ambush;
    if (spawner->step == 0) {
        SpawnTriggerGroup(4);
        if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_1) != 0) {
            if (g_playerPosZHigh16 < -3840) {
                ambush = CreateSmallEntity();
                if (ambush != 0) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->position.x = 512;
                    ambush->position.y = -512;
                    ambush->position.z = -3840;
                    ambush->spawn.settings.spawnSetting = 0;
                    ambush->spawn.settings.spawnSetting2 = 8;
                }
            } else {
                ambush = CreateSmallEntity();
                if (ambush != 0) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->position.x = 512;
                    ambush->position.y = -512;
                    ambush->position.z = -1024;
                    *(signed char *)&ambush->spawn.settings.spawnSetting = -0x80;
                    ambush->spawn.settings.spawnSetting2 = 8;
                }
            }
        } else if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_2) != 0) {
            if (g_playerPosZHigh16 < -3840) {
                ambush = CreateSmallEntity();
                if (ambush != 0) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->position.x = 512;
                    ambush->position.y = -512;
                    ambush->position.z = -3840;
                    ambush->spawn.settings.spawnSetting = 0;
                    ambush->spawn.settings.spawnSetting2 = 4;
                }
            } else {
                ambush = CreateSmallEntity();
                if (ambush != 0) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->position.x = 512;
                    ambush->position.y = -512;
                    ambush->position.z = -1024;
                    *(signed char *)&ambush->spawn.settings.spawnSetting = -0x80;
                    ambush->spawn.settings.spawnSetting2 = 4;
                }
            }
        } else if (IsGameFlagSet(FLAG_POKTE_CAVERNS_MIRUMIJEE_AMBUSH_DONE) == 0) {
            SpawnPlacedActor(&g_pokteCavernsAGroup4Spawn, 1);
        }
        spawner->step = 1;
    } else if (spawner->step == 1 && IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_3) != 0 &&
               IsGameFlagSet(FLAG_POKTE_CAVERNS_MIRUMIJEE_AMBUSH_DONE) == 0 &&
               IsStageFlagSet(STAGE_FLAG_POKTE_CAVERNS_A_MIROC_DEFEATED) != 0) {
        spawner->step = 2;
        SetGameFlag(FLAG_POKTE_CAVERNS_MIRUMIJEE_AMBUSH_DONE);
    }
}

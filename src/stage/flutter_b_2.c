#include "callbacks.h"
#include "entity.h"
#include "entity_spawn.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "flutter_room_models.h"


/* 0x800E7420 */
void UpdateFlutterB_RollsRoom(void)
{
    int flagSet;
    Actor *actor;
    RoomEntitySpawn *placement;
    if (g_stageEventSubstep == 0) {
        placement = &g_flutterRollsRoomSpawns.props[0].entity;
        flagSet = IsGameFlagSet(FLAG_ROLLS_ROOM_PROP_1_SHOWN);
        if (flagSet != 0) {
            SpawnFlutterRoomModel((EntitySpawn *)((uint8_t *)placement + 0 * sizeof(RoomPropSpawn)));
        }
        flagSet = IsGameFlagSet(FLAG_ROLLS_ROOM_PROP_2_SHOWN);
        if (flagSet != 0) {
            SpawnFlutterRoomModel((EntitySpawn *)((uint8_t *)placement + 1 * sizeof(RoomPropSpawn)));
        }
        flagSet = IsGameFlagSet(FLAG_ROLLS_ROOM_PROP_3_SHOWN);
        if (flagSet != 0) {
            SpawnFlutterRoomModel((EntitySpawn *)((uint8_t *)placement + 2 * sizeof(RoomPropSpawn)));
        }
        flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_HOUSEPLANT);
        if (flagSet != 0) {
            SpawnFlutterRoomModel((EntitySpawn *)((uint8_t *)placement + 3 * sizeof(RoomPropSpawn)));
        }
        flagSet = IsGameFlagSet(FLAG_ROLL_BEHAVIOR_TALK_DONE);
        if (flagSet == 0) {
            flagSet = IsGameFlagSet(FLAG_ROLL_STAYS_IN_HER_ROOM);
            if (flagSet != 0) {
                placement = &g_flutterRollsRoomSpawns.roll;
                actor = CreateActor();
                if (actor != 0) {
                    actor->flags = placement->spawn.flags;
                    *(uint32_t *)&actor->type = placement->words.type;
                    actor->spawn.spawnSettings = placement->words.settings;
                    actor->position.components.x.value = (int)placement->words.x * 65536;
                    actor->position.components.y.value = (int)placement->words.y * 65536;
                    actor->position.components.z.value = (int)placement->words.z * 65536;
                    actor->rotation.heading = placement->words.heading;
                    actor->rotation.roll = 0;
                    actor->rotation.pitch = 0;
                }
            }
        }
    }
}

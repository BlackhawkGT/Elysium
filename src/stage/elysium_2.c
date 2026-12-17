#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"

/* 0x800E7CCC */
void UpdateElysium_CenterArea(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_elysiumCenterUnit1Es, 4);
            SpawnStageEntities(g_elysiumCenterMessageTriggers, 2);
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_GIANT_REFRACTOR) != 0 ||
                IsGameFlagSet(FLAG_GIANT_REFRACTOR_CHEST_OPENED) == 0) {
                FadeAudioChannelsToLevel(4, 273, 0, 0);
            }
            state->step++;
        case 1:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_GIANT_REFRACTOR) == 0 &&
                IsGameFlagSet(FLAG_GIANT_REFRACTOR_CHEST_OPENED) != 0) {
                SpawnStageEntities(g_elysiumCenterReaverbots, 11);
                RestoreAudioChannelLevels(4, 546, 0);
                state->step++;
            }
        case 2:
            break;
    }
}

/* clang-format off */
/* 0x800F9808 */
EntitySpawn g_elysiumCenterMessageTriggers[2] = {
    { ENTITY_ACTIVE, 22, SPAWN_SMALL, 0x00, 0x1B, 0,  0, 0, { MESSAGE_ELYSIUM_MASTERS_BUILDING, 0, 18, 0 },   -1, -1, -1, 0x152 },
    { ENTITY_ACTIVE, 23, SPAWN_SMALL, 0x00, 0x1B, 0, 13, 0, { MESSAGE_ELYSIUM_ELEVATOR_NEEDS_REFRACTOR, 0, 18, 1 }, 1678, -1, -1, 0x158 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9880 */
EntitySpawn g_elysiumCenterReaverbots[11] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  4, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },     0, -769,  7936, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  5, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },     0, -769,  2304, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  6, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -1280, -769,  8960, 2560 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  7, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  1280, -769,  8960, 1536 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  8, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -2304, -769,  5888, 2304 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,  9, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  2304, -769,  5888, 1792 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -2304, -769, -2304, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  2304, -769, -2304, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x02, 0x06, 0, 0, 1, { 0, 0, 0, 0 },     0, -769, -5120, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 13, SPAWN_ACTOR, 0x02, 0x06, 0, 0, 1, { 0, 0, 0, 0 }, -5120, -769,     0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 14, SPAWN_ACTOR, 0x02, 0x06, 0, 0, 1, { 0, 0, 0, 0 },  5120, -769,     0,    0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9830 */
EntitySpawn g_elysiumCenterUnit1Es[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_UNIT, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x1E, 0, 0, 0, { 0, 1, 0, 0 },     0, -768, -3856, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_UNIT, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x1E, 0, 0, 0, { 1, 1, 0, 0 }, -3856, -768,     0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_UNIT, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x1E, 0, 0, 0, { 2, 1, 0, 0 },     0, -768,  3856,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_UNIT, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x1E, 0, 0, 0, { 3, 0, 0, 0 },  3856, -768,     0, 1024 },
};
/* clang-format on */

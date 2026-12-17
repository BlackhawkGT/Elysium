#include "angles.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_fire.h"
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

/* 0x800E7A8C */
int CheckFlutterIdleTimeout(StageEventState *state)
{
    if (!IsGameFlagSet(0x681) && (g_player.weaponFireFlags & PLAYER_FIRING_SPECIAL) == 0) {
        if (g_flutterFireCounters->idleTimer >= 900) {
            if (g_dialogueEvent.active == 0) {
                g_flutterFireCounters->idleTimer = 0;
                return 1;
            }
        } else {
            ++g_flutterFireCounters->idleTimer;
            return 0;
        }
    } else
        g_flutterFireCounters->idleTimer = 0;
    return 0;
}

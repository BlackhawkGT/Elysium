#include "abandoned_mine_scene_steps.h"
#include "angles.h"
#include "effect_sprite.h"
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

/* 0x800FE280 */
void AbandonedMineEvent51_WalkPlayerForward(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        /* Any number below 20 compiles the same here. */
        case 0:
            break;
        case 20:
            g_sceneHeldButtons = player->forwardButton;
            break;
        case 55:
            g_sceneHeldButtons = 0;
            return;
    }
}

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

/* 0x800F74F4 */
void NinoRuinsEvent17_HidePlayerAndAnimateKlaymoor(EventScene *scene)
{
    Player *player = &g_player;
    EntityHeader *actor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 0:
            player->flags &= ~ENTITY_VISIBLE;
            actor->step = 1;
            break;
        case 315:
            AdvanceEventSceneCue(1);
            break;
    }
}

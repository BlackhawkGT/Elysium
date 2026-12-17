#include "angles.h"
#include "area_transition.h"
#include "callbacks.h"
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
#include "menu_functions.h"
#include "menus.h"
#include "mother_zone_scene_steps.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800F7F78 */
void MotherZoneEvent6D_ShowPlayerAndPlaceYuna(EventScene *scene)
{
    EntityBody *actor;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        g_player.flags |= ENTITY_VISIBLE;
        actor = scene->entitiesData.bodies[1];
        FIObjectPlaced(actor); /* frame interpolation */
        actor->position.components.x.value = 0xffd00000;
        actor->position.components.y.value = 0;
        actor->position.components.z.value = 0xff680000;
        actor->rotation.heading = 3072;
        actor = scene->entitiesData.bodies[2];
        FIObjectPlaced(actor); /* frame interpolation */
        actor->position.components.x.value = 0x200000;
        actor->position.components.y.value = 0;
        actor->position.components.z.value = 0xff700000;
        actor->rotation.heading = 3072;
    }
}

/* 0x800F7F4C */
void MotherZoneEvent6D_HidePlayer(EventScene *scene)
{
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        g_playerFlags &= ~ENTITY_VISIBLE;
    }
}

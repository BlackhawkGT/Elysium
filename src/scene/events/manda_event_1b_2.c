#include "angles.h"
#include "camera.h"
#include "controller.h"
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
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "game_player_animation.h"

/* 0x800F66C4 */
void MandaEvent1B_PlacePlayerAndWalkIn(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-64);
            player->position.components.y.value = WORLD_UNITS(-224);
            player->position.components.z.value = WORLD_UNITS(-1428);
            player->rotation.heading = 2048;
            RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.data.manda1B.playerForwardSpeed = 320;
            break;
        case 16:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 20:
            scene->actorTimeData.data.manda1B.playerForwardSpeed = 80;
            break;
        case 27:
            scene->actorTimeData.data.manda1B.playerForwardSpeed = 0;
            break;
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, -scene->actorTimeData.data.manda1B.playerForwardSpeed);
    if (TestEntityMapCollision((EntityBody *)player) != 0) {
        MoveEntityWithMapCollision((EntityBody *)player);
    }
    player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
}

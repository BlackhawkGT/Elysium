#include "angles.h"
#include "controller.h"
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
#include "menu_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "model_animation.h"
#include "packet_tags.h"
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
#include "sub_screen_state.h"
#include "units.h"
#include "world_units.h"
#include "game_player_animation.h"

/* 0x800F79AC */
void MandaEvent1C_PlayerTurnsAndRunsOff(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        scene->actorTimeData.data.manda1C.playerForwardSpeed = 0;
    }
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime != 51) {
                return;
            }
            RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
            return;
        case 1:
            player->rotation.heading = (uint16_t)player->rotation.heading - 48;
            if (player->rotation.heading >= 1328) {
                player->rotation.heading = 1328;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
            return;
        case 3:
            if (scene->cueTime == 151) {
                RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
                scene->actorTimeData.data.manda1C.playerForwardSpeed = 327;
            }
            MoveEntityLocalWithoutExtraTurn(player, 0, 0, -(int)scene->actorTimeData.data.manda1C.playerForwardSpeed);
    }
}

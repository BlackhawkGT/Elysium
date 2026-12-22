#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "game_player_animation.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "manda_ruins_later_scenes.h"
#include "math_macros.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "runtime_startup.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_departure.h"
#include "world_map_events.h"
#include "world_map_locations.h"
#include "world_map_positions.h"
#include "world_map_selection.h"
#include "world_units.h"

/* 0x800F73C0 */
void NinoRuinsEvent17_PlacePlayerAndStop(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0x5400000;
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 27:
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 32:
            player->velocity.z = 0;
            break;
        case 52:
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 87:
            AdvanceEventSceneCue(1);
    }
    MoveEntityLocalWithoutExtraTurn(player, player->velocity.x, player->velocity.y, player->velocity.z);
}

/* 0x800F72F8 */
void NinoRuinsEvent17_PlayVoiceAndRunIn(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            PlayVoiceClip(7);
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            player->rotation.heading = 0;
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = -384;
            scene->cuePhase++;
            break;
        case 1:
            if (IsCurrentStreamPlaying() != 0) {
                scene->cuePhase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
            }
            break;
    }
    MoveEntityLocalWithoutExtraTurn(player, player->velocity.x, player->velocity.y, player->velocity.z);
}

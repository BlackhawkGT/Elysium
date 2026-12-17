#include "player_struct.h"
#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "effects_small.h"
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
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "game_player_animation.h"

/* 0x800F7AA8 */
void NinoRuinsEvent19_FadeOutKlaymoorAndRunForward(EventScene *scene)
{
    Player *player = &g_player;
    EntityHeader *firstActor;
    EntityHeader *secondActor = scene->entitiesData.headers[1];
    firstActor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 30:
            secondActor->step = 3;
            break;
        case 60:
            secondActor->step = 4;
            break;
        case 90:
            firstActor->step = 5;
            break;
        case 110:
            RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = -320;
            break;
        case 132:
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 0;
            break;
        case 345:
            AdvanceEventSceneCue(1);
            break;
    }
    MoveEntityLocalWithoutExtraTurn(player, player->velocity.x, player->velocity.y, player->velocity.z);
}

/* 0x800F7950 */
void NinoRuinsEvent19_AnimateKlaymoorAndStepBack(EventScene *scene)
{
    Player *player = &g_player;
    EntityHeader *firstActor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 135:
            firstActor->step = 1;
            break;
        case 150:
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 48;
            break;
        case 165:
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 0;
            break;
        case 180:
            firstActor->step = 3;
            break;
        case 510:
            AdvanceEventSceneCue(1);
            break;
    }
    MoveEntityLocalWithoutExtraTurn(player, player->velocity.x, player->velocity.y, player->velocity.z);
}

#include "player_struct.h"
#include "angles.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "townsperson.h"
#include "world_functions.h"
#include "game_player_animation.h"
#include "scene_functions.h"

/* 0x800F9308 */
void CalbaniaEvent24_TurnAroundAndLeaveWithShu(EventScene *scene)
{
    Player *player;
    switch (scene->cueTime) {
        case 0:
            scene->cuePhase = 0;
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 2;
            scene->entitiesData.bodies[2]->rotation.heading = ANGLE_90;
            player = &g_player;
            player->rotation.heading ^= ANGLE_180;
            player->animationStatus = 0;
            break;
        case 15:
            scene->cuePhase = 1;
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 3;
            break;
    }
    switch (scene->cuePhase) {
        case 0:
            break;
        case 1:
            scene->cuePhase++;
            RequestPlayerAnimation(8, 0, PLAYER_ANIMATION_RESTART);
            return;
        case 2:
            if (*(signed char *)&g_playerAnimationStatus < 0) {
                scene->cuePhase++;
                RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            }
        case 3:
            MoveEntityLocal((struct EntityBody *)&g_player, 0, 0, -304);
            return;
    }
}

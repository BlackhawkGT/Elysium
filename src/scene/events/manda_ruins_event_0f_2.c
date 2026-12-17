#include "flag_names.h"
#include "player.h"
#include "manda_ruins_later_scenes.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scene_functions.h"
#include "area_transition.h"
#include "player_struct.h"
#include "player_views.h"
#include "event_scene_views.h"
#include "audio_functions.h"
#include "player_functions.h"
#include "main_disc.h"
#include "screen_fade_state.h"
#include "game_player_animation.h"

/* 0x80104944 */
void MandaRuinsEvent0F_ShowPlayerAndChangeStage(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player;
    if (scene->cueTime == 80) {
        g_areaTransition.state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x12;
        transition->area = 0;
        transition->posX = 0;
        transition->posY = -272;
        transition->posZ = -1952;
        transition->angle = 2048;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        player = &g_player;
        player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
        player->airborne = 0;
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
        AdvanceEventSceneCue(1);
    }
}

#include "player.h"
#include "area_transition.h"
#include "camera.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "nino_zimmerman_scene.h"
#include "player_struct.h"
#include "scene_event_control.h"
#include "event_scene_views.h"
#include "scene_functions.h"

/* 0x800FC8D0 */
void NinoEvent3A_HidePlayerAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            g_player.flags &= ~ENTITY_VISIBLE;
            break;
        case 189:
            transition->state = -1;
            transition->stage = 0x18;
            transition->area = 3;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            break;
    }
}

#include "angles.h"
#include "area_transition.h"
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
#include "main_video_task.h"

/* 0x800ECDD8 */
void Stage53Event61_FadeOutThenChangeToArea1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            scene->phase = 0;
            scene->counter = 0;
            break;
        case 187:
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            scene->phase++;
            break;
    }
    switch (scene->phase) {
        case 0:
            break;
        case 1:
            if (g_screenFadeDirection != 0) {
                return;
            }
            scene->phase++;
        case 2:
            if (scene->counter++ <= 30) {
                return;
            }
            scene->phase++;
        case 3:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x53;
            transition->area = 1;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = ANGLE_270;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            AdvanceEventSceneCue(1);
            scene->phase++;
            break;
    }
}

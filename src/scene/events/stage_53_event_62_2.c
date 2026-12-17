#include "angles.h"
#include "area_transition.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "main_video_task.h"

/* 0x800ED3F0 */
void Stage53Event62_WhiteOutAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            scene->phase = 0;
            scene->counter = 0;
            break;
        case 50:
            break;
        case 203:
            StartScreenFade(FADE_OUT_TO_WHITE, 0);
            scene->phase = 1;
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
            if (scene->counter++ <= 38) {
                return;
            }
            scene->phase++;
        case 3:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x53;
            transition->area = 0;
            transition->posX = 0;
            transition->posY = -1664;
            transition->posZ = 768;
            transition->angle = ANGLE_90;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            StartScreenFade(FADE_IN_FROM_WHITE, 0);
            AdvanceEventSceneCue(1);
            break;
    }
}

#include "area_transition.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "townsperson.h"
#include "world_functions.h"

/* 0x800F4074 */
void NinoEvent32_ChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 74) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->stage = 0x19;
        transition->area = 2;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}

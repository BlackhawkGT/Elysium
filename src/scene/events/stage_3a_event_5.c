#include "area_transition.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "event_scene_views.h"
#include "townsperson.h"
#include "world_functions.h"

/* 0x800F3F04 */
void Stage3AEvent_GoToArea0After440(EventScene *scene)
{
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 440) {
                g_areaTransition.state = -1;
                transition = &g_areaTransition;
                transition->stage = 0x3a;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

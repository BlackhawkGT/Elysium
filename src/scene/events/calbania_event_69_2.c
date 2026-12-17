#include "angles.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"

/* 0x800FF76C */
void CalbaniaEvent69_TurnPlayerAround(EventScene *scene)
{
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        g_playerRotY = ANGLE_180;
    }
}

#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"

/* 0x800E7BC8 */
void SaulKadaEvent5D_PlacePlayer(EventScene *scene)
{
    if (scene->cueTime == 0) {
        g_playerPosZ.parts.units = 1664;
    }
}

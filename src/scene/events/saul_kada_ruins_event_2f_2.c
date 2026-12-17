#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "world_units.h"

/* 0x800F499C */
void SaulKadaRuinsEvent2F_PlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 1) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfc000000;
        player->position.components.y.value = 0;
        player->position.components.z.value = 0xf8000000;
        player->rotation.heading = 2048;
    }
}

#include "angles.h"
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
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "game_player_animation.h"

/* 0x801029F0 */
void SaulKadaRuinsEvent43_PlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->phase == 0) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfc000000;
        player->position.components.y.value = 0x100000;
        player->position.components.z.value = 0x2000000;
        player->rotation.heading = 3072;
        scene->phase++;
    }
    if (scene->cueTime == 5) {
        RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
    }
    if (scene->cueTime == 35) {
        RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
    }
}

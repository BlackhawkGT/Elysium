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
#include "game_player_animation.h"
#include "item_ids.h"
#include "items.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x80102018 */
void SaulKadaRuinsEvent42_HoldPlayerAnimation82(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 120) {
        RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
        player->holdAnimation = 1;
        AdvanceEventSceneCue(1);
    }
}

/* 0x80102068 */
void SaulKadaRuinsEvent42_PlayerSpeaksBriefly(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 120:
            player->holdAnimation = 0;
            return;
        case 128:
            player->holdAnimation = 1;
            return;
        case 138:
            SetEyeAnimation(&scene->playerFace, 1, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
        case 156:
            SetMouthAnimation(&scene->playerFace, 0, 0);
    }
}

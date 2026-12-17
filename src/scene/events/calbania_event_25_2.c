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
#include "player_struct.h"
#include "game_player_animation.h"

/* 0x80100B28 */
void CalbaniaEvent25_WalkInAndSwitchArea(EventScene *scene)
{
    Player *player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            scene->cuePhase = 0;
            PlaySoundAlways(0x29);
            break;
        case 10:
            SpawnEventEntity(&g_calbaniaEvent25GlydeDracheAceDescending);
            break;
        case 20:
            scene->cuePhase = 1;
            RequestPlayerAnimation(0x8f, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 25:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 1;
            break;
        case 75:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x30;
            transition->area = 4;
            player = &g_player;
            transition->posX = player->position.components.x.parts.units;
            transition->posY = player->position.components.y.parts.units;
            transition->posZ = player->position.components.z.parts.units;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
    }
    if (scene->cuePhase == 0) {
        MoveEntityLocal((struct EntityBody *)&g_player, 0, 0, -240);
    }
}

/* 0x80100C64 */
void CalbaniaEvent25_HidePlayerAndSignalBirdbots(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player; /* Dead code - set but never used. */
    switch (scene->cueTime) {
        case 0:
            g_player.flags ^= ENTITY_VISIBLE;
            return;
        case 10:
            scene->entitiesData.headers[4]->spawn.settings.spawnSetting = 1;
            return;
        case 35:
            scene->entitiesData.headers[4]->spawn.settings.spawnSetting = 2;
            return;
        case 60:
            scene->entitiesData.headers[5]->spawn.settings.spawnSetting = 1;
            return;
        case 120:
            transition->state = -1;
            transition->stage = 0x30;
            transition->area = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->posX = g_player.position.components.x.parts.units;
            transition->posY = g_player.position.components.y.parts.units;
            transition->posZ = g_player.position.components.z.parts.units;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
    }
}

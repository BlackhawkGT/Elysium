#include "player_struct.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_turn.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_units.h"
#include "manda_ruins_later_scenes.h"
#include "main_disc.h"
#include "screen_fade_state.h"
#include "runtime_startup.h"
#include "math_macros.h"
#include "world_map_positions.h"
#include "world_map_departure.h"
#include "world_map_events.h"
#include "world_map_locations.h"
#include "world_map_selection.h"
#include "game_player_animation.h"

/* 0x800F6628 */
void MandaEvent1B_PlayerRunsIn(EventScene *scene)
{
    Player *player = &g_player;
    int hitWall;
    if (scene->cueTime == 0) {
        player->flags |= ENTITY_VISIBLE;
        RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
        scene->actorTimeData.data.manda1B.playerForwardSpeed = 320;
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, -scene->actorTimeData.data.manda1B.playerForwardSpeed);
    hitWall = TestEntityMapCollision((EntityBody *)player);
    if (hitWall != 0) {
        MoveEntityWithMapCollision((EntityBody *)player);
    }
    player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
}

/* 0x800F73C0 */
void NinoRuinsEvent17_PlacePlayerAndStop(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0x5400000;
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 27:
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 32:
            player->velocity.z = 0;
            break;
        case 52:
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 87:
            AdvanceEventSceneCue(1);
    }
    MoveEntityLocalWithoutExtraTurn(player, player->velocity.x, player->velocity.y, player->velocity.z);
}

/* 0x801046E8 */
void MandaRuinsEvent0F_ShakeAndWalkPlayerForward(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    uint8_t sceneFlags;
    switch (scene->cueTime) {
        case 0:
            sceneFlags = scene->flags;
            scene->actorTimeData.data.mandaRuins0F.playerSpeed = 0;
            scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
            break;
        case 60:
            StartCameraShake(CAMERA_SHAKE_FORCE, 256, 0);
            StartVibration(0, 0x1000050);
            break;
        case 100:
            RequestPlayerAnimation(3, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.data.mandaRuins0F.playerSpeed = 64;
            break;
        case 104:
        case 118:
        case 132:
            scene->actorTimeData.data.mandaRuins0F.playerSpeed = 80;
            break;
        case 110:
        case 124:
        case 140:
            scene->actorTimeData.data.mandaRuins0F.playerSpeed = 64;
            break;
        case 150:
            g_areaTransition.state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x12;
            transition->area = 6;
            transition->posX = 256;
            transition->posY = -1;
            transition->posZ = -760;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, scene->actorTimeData.data.mandaRuins0F.playerSpeed);
}

/* 0x800F72F8 */
void NinoRuinsEvent17_PlayVoiceAndRunIn(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            PlayVoiceClip(7);
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            player->rotation.heading = 0;
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = -384;
            scene->cuePhase++;
            break;
        case 1:
            if (IsCurrentStreamPlaying() != 0) {
                scene->cuePhase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
            }
            break;
    }
    MoveEntityLocalWithoutExtraTurn(player, player->velocity.x, player->velocity.y, player->velocity.z);
}

/* 0x800E85AC */
int Stage01_FindCursorTarget(EventScene *scene)
{
    WorldMapLocation **locations;
    WorldMapLocation *location;
    int i = 0;
    int dx;
    int dy;
    int locationIndex;
    WorldMapPosition *cursor;
    WorldMapDeparture *departure;
    departure = WORLD_MAP_DEPARTURE(scene);
    cursor = &WORLD_MAP_POSITIONS(scene)->cursor;
    locationIndex = -1;
    locations = g_worldMapLocations[departure->map.locationSet];
    for (; (location = locations[i]) != 0; i++) {
        int cursorY;
        int locationY;
        dx = ABS(cursor->x + cursor->shiftX - location->mapX);
        cursorY = -cursor->z + cursor->shiftY;
        locationY = -location->mapY;
        dy = ABS(cursorY - locationY);
        if (i == 2) {
            if (dx <= 51 && dy <= 27) {
                locationIndex = 2;
                break;
            }
        } else if (dx <= 16 && dy <= 12) {
            locationIndex = i;
            break;
        }
    }
    if (locationIndex == -1) {
        return 0;
    }
    departure->location = locationIndex;
    departure->flags |= 1;
    departure->stage = location->stage;
    departure->area = location->area;
    departure->posX = location->arrivalX;
    departure->posY = location->arrivalY;
    departure->posZ = location->arrivalZ;
    *(uint16_t *)&departure->angle = location->arrivalHeading;
    if ((g_controller0Pressed & (PAD_START | CONFIRM_BUTTON)) != 0 && departure->map.inputReady == 1) {
        g_worldMapDestinationRules[departure->location](scene);
        return 1;
    }
    return 0;
}

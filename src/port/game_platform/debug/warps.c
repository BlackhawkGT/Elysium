/* The game's side of the warp menu (F2) */

#include <stdlib.h>
#include <string.h>

#include "game_globals.h"
#include "game_functions.h"
#include "draw_env.h"
#include "collision_cell_tests.h"
#include "map_cell_list.h"
#include "area_door.h"
#include "callbacks_entity.h"
#include "flag_names.h"
#include "message_window.h"
#include "area_transition.h"
#include "audio_state.h"
#include "background_layers.h"
#include "camera.h"
#include "collision_test.h"
#include "dialogue_event.h"
#include "entity_lifetime_functions.h"
#include "event_scene.h"
#include "game_work_buffers.h"
#include "gameplay_state.h"
#include "map_drawing.h"
#include "player_record.h"
#include "player_struct.h"
#include "scene_functions.h"
#include "stage_tables.h"

#include "game_platform/game_frame.h"
#include "game_platform/objects.h"
#include "game_platform/generated/stage_areas.h"
#include "game_platform/debug/warps.h"
#include "main_video_task.h"

/* The first door of the stage `from` that leads into the area, and with `close_to` within 64 units of x and z */
static const AreaDoor *door_into(int from, int stage, int area, int close_to, int x, int z)
{
    int i, j;
    for (i = 0; i < g_stageAreas[from].door_count; ++i) {
        const AreaDoor *doors = (const AreaDoor *)g_stageAreas[from].doors[i];
        for (j = 0; doors && j < 256 && (uint8_t)doors[j].id != LIST_END; ++j) {
            if (doors[j].stage == stage && doors[j].area == area &&
                (!close_to || (abs(doors[j].destination.x - x) < 64 && abs(doors[j].destination.z - z) < 64))) {
                return &doors[j];
            }
        }
    }
    return 0;
}

int AreaArrival(int stage, int area, AreaDoorSpot *spot, const AreaDoor **door)
{
    const EntitySpawn *spawns;
    int pass, from, i;
    *door = 0;
    if (stage < 0 || stage >= STAGE_COUNT || area < 0 || area >= g_stageAreas[stage].count ||
        !g_stageAreas[stage].areas[area]) {
        return 0;
    }
    for (pass = 0; pass < 2; ++pass) {
        for (from = 0; from < STAGE_COUNT; ++from) {
            if ((pass == 0) != (from == stage)) {
                continue;
            }
            *door = door_into(from, stage, area, 0, 0, 0);
            if (*door) {
                *spot = (*door)->destination;
                return 1;
            }
        }
    }
    spawns = (const EntitySpawn *)g_stageAreas[stage].areas[area];
    for (i = 0; i < 1024 && spawns[i].flags != SPAWN_LIST_END; ++i) {
        if (spawns[i].pool == SPAWN_PLAYER) {
            spot->x = spawns[i].x;
            spot->y = spawns[i].y;
            spot->z = spawns[i].z;
            spot->heading = spawns[i].heading;
            return 1;
        }
    }
    return 0;
}

int AreaEntrance(int stage, int area)
{
    const AreaDoor *door;
    AreaDoorSpot spot;
    return AreaArrival(stage, area, &spot, &door);
}

static int g_warping; /* from a warp until the game loads the area it goes to */
/* The places free when a warp's area loaded and not taken since, a bit for each */
static uint64_t g_leftBeforeWarp[OBJECT_LISTS];
static int g_doorArrival; /* 1 once a warp through a door is asked for, 2 once its area change has begun */
static int16_t g_doorArrivalPlace[3];

/* The kind of the trigger centered on a place, as CheckDoorTriggers switches on it, 0 for none */
static int trigger_kind_at(const int16_t *place)
{
    int16_t at[4] = {place[0], place[1], place[2], 0}, origin[4];
    int zones;
    int cells = ListMapCellsAroundPoint(at);
    while (cells-- > 0) {
        const uint16_t piece = *((uint16_t **)g_collisionCellList)[cells];
        const int16_t *zone;
        if (piece & 0x4000) {
            continue;
        }
        zone = (const int16_t *)GetMapPieceWorldPosition(piece, &zones, origin);
        for (; zones != 0; --zones, zone += 8) {
            if ((uint16_t)zone[6] >= 0x100 && (int16_t)((zone[0] + zone[1]) / 2 + origin[0]) == place[0] &&
                (int16_t)((zone[4] + zone[5]) / 2 + origin[1]) == place[1] &&
                (int16_t)((zone[2] + zone[3]) / 2 + origin[2]) == place[2]) {
                return (uint16_t)zone[6] >> 8;
            }
        }
    }
    return 0;
}

/* A door of kind 8 (door scene 6) leads to the trigger of the door on the other side. FinishDoorScene6 sets
   these flags once the area has loaded. */
void ContinueDoorArrival(void)
{
    if (g_doorArrival == 1 && (g_areaTransition.state != 0 || g_gameplayState.stateData.bytes.state != 3)) {
        g_doorArrival = 2;
    } else if (g_doorArrival == 2 && g_areaTransition.state == 0 && g_gameplayState.stateData.bytes.state == 3) {
        g_doorArrival = 0;
        if (g_gameplayState.location.bytes.stage == g_areaTransition.stage && g_gameplayState.location.bytes.area == g_areaTransition.area &&
            g_gameplayState.location.bytes.stage < STAGE_COUNT && g_stageAreas[g_gameplayState.location.bytes.stage].door_scene &&
            trigger_kind_at(g_doorArrivalPlace) == 8) {
            g_areaTransition.eventSceneIndex = 6;
            SetGameFlag(FLAG_STAGE_SCENE_REQUESTED);
            SetGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
        }
    }
}

static void warp_through_door(const AreaDoor *door)
{
    const AreaDoorSpot *spot = &door->destination;
    WarpTo(door->stage, door->area, spot->x, spot->y, spot->z, spot->heading);
    g_areaTransition.doorId = door->id;
    g_areaTransition.doorParam = door->param;
    g_areaTransition.doorStyle = door->style;
    g_areaTransition.doorX = door->trigger.x;
    g_areaTransition.doorY = door->trigger.y;
    g_areaTransition.doorZ = door->trigger.z;
    g_areaTransition.doorHeading = door->trigger.heading;
    g_doorArrivalPlace[0] = spot->x;
    g_doorArrivalPlace[1] = spot->y;
    g_doorArrivalPlace[2] = spot->z;
    g_doorArrival = 1;
}

void WarpToEntrance(int stage, int area)
{
    const AreaDoor *door;
    AreaDoorSpot spot;
    if (!AreaArrival(stage, area, &spot, &door)) {
        return;
    }
    if (door) {
        warp_through_door(door);
    } else {
        WarpTo(stage, area, spot.x, spot.y, spot.z, spot.heading);
    }
}

/* A place within 64 units of a door's arrival is that door's */
void WarpToSpot(int stage, int area, int x, int y, int z, int angle)
{
    int from;
    for (from = 0; from < STAGE_COUNT; ++from) {
        const AreaDoor *door = door_into(from, stage, area, 1, x, z);
        if (door) {
            warp_through_door(door);
            return;
        }
    }
    WarpTo(stage, area, x, y, z, angle);
}

int CanWarp(void)
{
    return PlayerHasControl() && g_areaTransition.state == 0 && g_screenFadeDirection == 0 && g_player.life >= 0 &&
           g_dialogueEvent.active == 0 && IsGameFlagSet(FLAG_PAUSE_AND_RESET_DISABLED) == 0;
}

void WarpTo(int stage, int area, int x, int y, int z, int angle)
{
    g_warping = 1;
    g_doorArrival = 0;
    /* A door arrival never started in the last area would start in the next one, so it is cleared */
    ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
    ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
    StartScreenFade(2, 0);
    g_areaTransition.state = 2;
    g_areaTransition.placement = 0;
    g_areaTransition.doorId = 0;
    g_areaTransition.doorParam = 0;
    g_areaTransition.stage = (uint8_t)stage;
    g_areaTransition.area = (uint8_t)area;
    g_areaTransition.posX = (int16_t)x;
    g_areaTransition.posY = (int16_t)y;
    g_areaTransition.posZ = (int16_t)z;
    g_areaTransition.angle = (int16_t)angle;
    g_areaTransition.fadeOut = 2;
    g_areaTransition.fadeIn = 0xFF;
}

static int holds_entity(int list, int place)
{
    const uint32_t bit = POOL_SLOT_BIT(place % 32);
    switch (list) {
    case OBJECT_ACTORS:
        return (g_actorLiveMask & bit) != 0;
    case OBJECT_OBJECTS:
        return (g_objectLiveMask & bit) != 0;
    case OBJECT_MODELS:
        return ((uint32_t)g_modelLiveMasks[place / 32] & bit) != 0;
    case OBJECT_UNITS:
        return (g_unitLiveMask[place / 32] & bit) != 0;
    case OBJECT_SMALL_ENTITIES:
        return (g_smallEntityLiveMask & bit) != 0;
    default:
        return (g_effectLiveMask & bit) != 0;
    }
}

void HookPlacesLeftBeforeWarp(void)
{
    int list, place;
    if (!g_warping) {
        return;
    }
    g_warping = 0;
    for (list = 0; list < OBJECT_LISTS; ++list) {
        g_leftBeforeWarp[list] = 0;
        for (place = 0; place < g_objectLists[list].count; ++place) {
            if (!holds_entity(list, place)) {
                g_leftBeforeWarp[list] |= (uint64_t)1 << place;
            }
        }
    }
    for (place = 0; place < BACKGROUND_LAYER_COUNT; ++place) {
        if (!(g_backgroundLayers[place].flags & 3)) {
            memset(&g_backgroundLayers[place], 0, sizeof(g_backgroundLayers[place]));
        }
    }
    ResetCollisionQueues();
}

void ClearPlaceLeftBeforeWarp(void *entity)
{
    EntityHeader *header = entity;
    uint8_t index;
    int place;
    const int list = ObjectListPlace(entity, &place);
    if (list < 0 || !(g_leftBeforeWarp[list] >> place & 1)) {
        return;
    }
    g_leftBeforeWarp[list] &= ~((uint64_t)1 << place);
    index = header->index;
    memset(entity, 0, g_objectLists[list].size);
    header->index = index;
    ForgetStaleValuesOf(entity);
}

#include "area_transition.h"
#include "controller.h"
#include "entity.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_bin_gameplay.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "libgpu.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "math_macros.h"
#include "menu_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "ps1_libgpu.h"
#include "ps1_libgte.h"
#include "state_tables.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_departure.h"
#include "world_map_events.h"
#include "world_map_locations.h"
#include "world_map_marker_data.h"
#include "world_map_positions.h"
#include "world_map_selection.h"
#include "world_map_setup.h"
#include "world_map_views.h"
#include "world_map_work_view.h"

/* 0x800E7AE4 */
void Stage01Event_StartWorldMap(EventScene *scene)
{
    uint8_t chapter;
    uint8_t region;
    int linked;
    WorldMapLocation *location;
    EntityBody *icon;
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    WorldMapPosition *cursorPosition;
    SceneCamera *camera = &g_sceneCamera;

    g_playerFlags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
    BeginEventSceneTimeline(g_worldMapCameraScript, g_worldMapTimeline);
    FICameraCut(); /* frame interpolation */
    camera->pitch = 0x4000000;
    camera->heading = 0;
    camera->distance = 0xc00000;
    chapter = g_gameplayState.storyProgress;
    if (chapter == 7) {
        data->map.locationSet = IsGameFlagSet(0x582) ? 7 : 6;
    } else {
        data->map.locationSet = chapter;
    }
    switch (g_gameplayState.storyProgress) {
        case 1:
            data->map.highlighted = 1;
            break;
        case 2:
            data->map.highlighted = 3;
            break;
        case 3:
            data->map.highlighted = 3;
            break;
        case 4:
            data->map.highlighted = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_KEY) ? 2 : 3;
            break;
        case 5:
            data->map.highlighted = 4;
            break;
        case 7:
            data->map.highlighted = IsGameFlagSet(0x582) ? 5 : 4;
            break;
        case 8:
            data->map.highlighted = 5;
            break;
        case 9:
            data->map.highlighted = 4;
            break;
        case 10:
            data->map.highlighted = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_SECOND_KEY) ? 2 : 4;
            break;
        case 11:
            data->map.highlighted = 6;
            break;
        case 12:
            data->map.highlighted = 6;
            break;
        case 13:
            data->map.highlighted = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_THIRD_KEY) ? 2 : 6;
            break;
        case 14:
        case 15:
            data->map.highlighted = 0;
            break;
        case 16:
            data->map.highlighted = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FOURTH_KEY) ? 2 : 0;
            break;
        case 17:
        case 18:
        case 19:
        case 20:
            data->map.highlighted = 5;
            break;
        default:
            data->map.highlighted = -1;
            break;
    }
    region = g_gameplayState.region;
    data->map.location = region;
    if (region > 6) {
        data->map.location = 0;
    }
    linked = data->map.locationSet == 1 ? 0 : WORLD_MAP_DEPARTURE_LINKED_ICON;
    data->flags = linked;
    location = g_worldMapLocations[data->map.locationSet][data->map.location];
    FIObjectPlaced(data->scroll); /* frame interpolation */
    FIObjectPlaced(scene); /* frame interpolation */
    data->scroll[0] = location->mapX;
    data->scroll[1] = location->mapY;
    *(uint32_t *)&data->map.introDone = 0;
    data->map.inputReady = 0;
    data->map.leaveFade = 2;
    cursorPosition = &data->map.cursorPosition;
    cursorPosition->x = cursorPosition->previousX = data->scroll[0];
    cursorPosition->z = cursorPosition->previousZ = data->scroll[1];
    icon = SpawnEventEntity(g_worldMapCursor);
    icon->position.components.x.parts.units = cursorPosition->x;
    icon->position.components.z.parts.units = cursorPosition->z;
    icon->rotation.heading = icon->spawn.values.spawnValue = location->cursorHeading;
    switch (data->map.location) {
        case 1:
            if (data->map.locationSet == 1) {
                icon->spawn.settings.spawnSetting3 = 1;
            }
            break;
        case 2:
            icon->spawn.settings.spawnSetting3 = 1;
            break;
    }
    if (data->flags & WORLD_MAP_DEPARTURE_LINKED_ICON) {
        icon = SpawnEventEntity(g_worldMapLinkedIcon);
        cursorPosition = &data->map.linkedPosition;
        cursorPosition->x = cursorPosition->previousX = icon->position.components.x.parts.units;
        cursorPosition->z = cursorPosition->previousZ = icon->position.components.z.parts.units;
    }
    MoveCursorWithAnalogStick(scene);
    if (data->flags & WORLD_MAP_DEPARTURE_LINKED_ICON) {
        Stage01_SyncLinkedEntityXZ(scene);
    }
    Stage01_KeepTargetInView(scene);
    if (data->flags & WORLD_MAP_DEPARTURE_LINKED_ICON) {
        Stage01_PushCursorOffLinkedIcon(scene);
    }
    Stage01_KeepTargetInView(scene);
    EVENT_START_STEP(scene, 1);
}

/* 0x800E8788 */
void Stage01Event_PickIcefield(EventScene *scene)
{
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    if (data->map.locationSet == 1) {
        if (IsGameFlagSet(0x5c0) == 0) {
            SetGameFlag(0x5c0);
            data->stage = 0x49;
            data->area = 2;
            data->posX = 0;
            data->posY = -1;
            data->posZ = 0;
            data->angle = 0;
        }
        data->flags |= 2;
    }
}

/* 0x800E8758 */
void Stage01Event_PickYosyonke(EventScene *scene)
{
    if (WORLD_MAP(scene)->locationSet == 14) {
        IncrementSceneCommandCounter();
        return;
    }
}

/* 0x800E8810 */
void Stage01Event_PickSulphurBottomDock(EventScene *scene)
{
    WORLD_MAP_DEPARTURE(scene)->flags |= 2;
}

/* 0x800E8824 */
void Stage01Event_PickPoktePlains(EventScene *scene)
{
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    if (data->map.locationSet == 2) {
        IncrementSceneCommandCounter();
        data->map.leaveFade = 0xff;
    }
}

/* 0x800E8864 */
void Stage01Event_PickNinoShipDock(EventScene *scene)
{
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    if (data->map.locationSet == 5) {
        data->flags |= 2;
        data->stage = 0x46;
        data->posY = -1;
        data->area = 0;
        data->posX = 0;
        data->posZ = 0;
        data->angle = 0;
        data->map.leaveFade = 0xff;
    }
}

/* 0x800E88B8 */
void Stage01Event_PickCalbania(EventScene *scene)
{
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    if (data->map.locationSet == 7) {
        IncrementSceneCommandCounter();
        data->map.leaveFade = 0xff;
        return;
    }
    if (data->map.locationSet == 17) {
        if (IsGameFlagSet(FLAG_STAGE39_SCENE_68_SEEN) == 0) {
            data->stage = 0x39;
            data->area = 1;
            data->posX = 128;
            data->posY = 0;
            data->posZ = 64;
            data->angle = 0;
            data->map.leaveFade = 0xff;
        }
    }
}

/* 0x800E893C */
void Stage01Event_PickSaulKadaOrKimotoma(EventScene *scene)
{
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    if (data->map.locationSet == 11) {
        IncrementSceneCommandCounter();
        data->map.leaveFade = 0xff;
    }
}

/* 0x800E8224 */
void Stage01_SyncLinkedEntityXZ(EventScene *scene)
{
    WorldMapPosition *linkedPosition = &WORLD_MAP_POSITIONS(scene)->linked;
    EntityBody *linkedEntity;
    linkedPosition->previousX = linkedPosition->x;
    linkedPosition->previousZ = linkedPosition->z;
    linkedEntity = WORLD_MAP(scene)->linkedIcon;
    linkedEntity->position.components.x.parts.units = linkedPosition->x;
    linkedEntity->position.components.z.parts.units = linkedPosition->z;
}

void Stage01_UpdateMessageBox(EventScene *scene)
{
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    int showHint;
    if (data->flags & 1) {
        if (GetMessageBoxStatus(0) == 0) {
            OpenMessageBox(0, g_loadedMessages, (uint16_t)data->location);
        }
    } else {
        if (GetMessageBoxStatus(0) != 0) {
            ResetMessageBox(0, 1);
        }
    }
    showHint = 0;
    if (data->map.introDone == 0) {
        showHint = 1;
        if (data->map.introTime < 30) {
            data->map.introTime++;
        } else {
            data->map.introDone = 1;
            data->map.introTime = 0;
            data->map.idleTime = 30;
            data->map.inputReady = 1;
        }
    } else if (data->map.idleTime < 30) {
        data->map.idleTime++;
    } else {
        showHint = 1;
    }
    if (data->map.hintHidden == 0 && showHint) {
        if (GetMessageBoxStatus(1) == 0) {
            OpenMessageBox(1, g_loadedMessages, MESSAGE_STAGE_01_FLUTTER_CLOSED);
            return;
        }
    } else {
        if (GetMessageBoxStatus(1) != 0) {
            ResetMessageBox(1, 1);
        }
    }
}

/* 0x800E8370 */
void Stage01_KeepTargetInView(EventScene *scene)
{
    SceneCamera *camera = &g_sceneCamera;
    WorldMapDeparture *departure = WORLD_MAP_DEPARTURE(scene);
    WorldMapPosition *position = &WORLD_MAP_POSITIONS(scene)->cursor;
    if (position->x - departure->scroll[0] < -112) {
        departure->scroll[0] += position->x - position->previousX;
    }
    if (position->z - departure->scroll[1] < -56) {
        departure->scroll[1] += position->z - position->previousZ;
    }
    if (position->x - departure->scroll[0] > 112) {
        departure->scroll[0] += position->x - position->previousX;
    }
    if (position->z - departure->scroll[1] > 40) {
        departure->scroll[1] += position->z - position->previousZ;
    }
    if (departure->scroll[0] < -96) {
        departure->scroll[0] = -96;
    }
    if (departure->scroll[0] > 96) {
        departure->scroll[0] = 96;
    }
    if (departure->scroll[1] < -144) {
        departure->scroll[1] = -144;
    }
    if (departure->scroll[1] > 144) {
        departure->scroll[1] = 144;
    }
    camera->focus[0] = departure->scroll[0] << 16;
    camera->focus[2] = departure->scroll[1] << 16;
    position->shiftX = (position->x - departure->scroll[0]) / 14;
    position->shiftY = -((position->z - departure->scroll[1]) * 6 / 64);
    if (departure->flags & WORLD_MAP_DEPARTURE_LINKED_ICON) {
        position = &WORLD_MAP_POSITIONS(scene)->linked;
        position->shiftX = (position->x - departure->scroll[0]) / 14;
        position->shiftY = -((position->z - departure->scroll[1]) * 6 / 64);
    }
}

/* 0x800E80B4 */
void MoveCursorWithAnalogStick(EventScene *scene)
{
    short stickShift;
    WorldMapWork *data = WORLD_MAP_WORK(scene);
    WorldMapPosition *position = &WORLD_MAP_POSITIONS(scene)->cursor;
    short dx;
    short dy;
    short heading;
    EntityBody *cursor;
    position->previousX = position->x;
    position->previousZ = position->z;
    stickShift = 5;
    if (g_controller0.held & PAD_SQUARE) {
        stickShift = 4;
    }
    dx = g_controller0.dpadX >> stickShift;
    dy = -(g_controller0.dpadY >> stickShift);
    if (dx != 0 || dy != 0) {
        data->map.idleTime = 0;
    }
    position->x += dx;
    position->z += dy;
    if (position->x < -208) {
        position->x = -208;
    }
    if (position->x > 208) {
        position->x = 208;
    }
    if (position->z < -200) {
        position->z = -200;
    }
    if (position->z > 184) {
        position->z = 184;
    }
    dx = position->previousX - position->x;
    dy = position->previousZ - position->z;
    if (dx != 0 || dy != 0) {
        heading = ratan2(dx, dy) & 0xfff;
    } else {
        heading = -1;
    }
    cursor = WORLD_MAP(scene)->cursor;
    cursor->position.components.x.parts.units = position->x;
    cursor->position.components.z.parts.units = position->z;
    if (heading >= 0) {
        cursor->spawn.values.spawnValue = heading;
    }
}

/* 0x800E8AAC */
void Stage01_DrawMarkers(EventScene *scene)
{
    uint32_t *orderingTable;
    uint32_t *packet;
    WorldMapLocation *location;
    int i;
    int clut;
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    orderingTable = &g_orderingTable[0xff8];
    BeginFIWorldMap(scene, data->scroll[0], data->scroll[1]); /* frame interpolation */
    packet = g_nextPacket;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1e, 0);
    *packet = PACKET_TAG(packet + 3, 2);
    packet += 3;
    g_mapSpriteTexture.components.u = ((g_frameCounter >> 1) % 6) << 4;
    i = 0;
    location = g_worldMapLocations[data->map.locationSet][0];
    if (location != 0) {
        do {
            if (i != 2) {
                g_mapOriginX = location->mapX - data->scroll[0] + 160;
                g_mapOriginY = 120 - (location->mapY - data->scroll[1]);
                clut = 0x7fc00000;
                if (i != data->map.highlighted) {
                    clut = 0x7fc10000;
                }
                g_mapSpritePositionWord = g_mapOriginWord;
                g_mapSpriteX -= 8;
                g_mapSpriteY -= 24;
                g_mapSpriteV = 0;
                packet[1] = 0x64808080;
                packet[2] = g_mapSpritePositionWord;
                packet[3] = clut | *(uint16_t *)&g_mapSpriteTexture.components;
                packet[4] = 0x180010;
                *packet = PACKET_TAG(packet + 5, 4);
                packet += 5;
                g_mapSpritePositionWord = g_mapOriginWord;
                g_mapSpriteX -= 8;
                g_mapSpriteV = 0x18;
                packet[1] = 0x66808080;
                packet[2] = g_mapSpritePositionWord;
                packet[3] = clut | *(uint16_t *)&g_mapSpriteTexture.components;
                packet[4] = 0x100010;
                *packet = PACKET_TAG(packet + 5, 4);
                packet += 5;
            }
            i++;
            location = g_worldMapLocations[data->map.locationSet][i];
        } while (location != 0);
    }
    packet -= 5;
    *packet = PACKET_TAG(PACKET_AT(*orderingTable), 4);
    packet += 5;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    EndFIWorldMap(); /* frame interpolation */
}

/* 0x800E7F80 */
void Stage01Event_ChangeAreaAndFinish(EventScene *scene)
{
    WorldMapDeparture *data = WORLD_MAP_DEPARTURE(scene);
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(0);
            scene->phase++;
        case 1:
            scene->phase = 2;
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = data->stage;
            transition->area = data->area;
            transition->posX = data->posX;
            transition->posY = data->posY;
            transition->posZ = data->posZ;
            transition->angle = data->angle;
            transition->fadeIn = 0xff;
            transition->fadeOut = data->map.leaveFade;
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            g_player.flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            /* -1 clears the pending voice clip seek. */
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
    }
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

/* 0x800E7E28 */
void Stage01Event_PickDestination(EventScene *scene)
{
    EntityBody *cursor;
    uint8_t *mapFlags = scene->actorTimeData.data.bytes;
    WorldMapDeparture *data = (WorldMapDeparture *)mapFlags;
    *mapFlags &= 0xfc;
    switch (scene->phase) {
        case 0:
            MoveCursorWithAnalogStick(scene);
            if (*mapFlags & WORLD_MAP_DEPARTURE_LINKED_ICON) {
                Stage01_SyncLinkedEntityXZ(scene);
            }
            Stage01_KeepTargetInView(scene);
            if (*mapFlags & WORLD_MAP_DEPARTURE_LINKED_ICON) {
                Stage01_PushCursorOffLinkedIcon(scene);
            }
            Stage01_KeepTargetInView(scene);
            if (Stage01_FindCursorTarget(scene) != 0) {
                cursor = WORLD_MAP(scene)->cursor;
                cursor->subPhase = (*mapFlags & 2) != 0 ? 3 : 2;
                data->map.hintHidden = 1;
                scene->phase++;
            }
            break;
        case 1:
            cursor = WORLD_MAP(scene)->cursor;
            if (cursor->subPhase == 3) {
                if (GetMessageBoxStatus(1) == 0 && g_drawBufferIndex != 0) {
                    StartScreenFade(FADE_DIM_TO_BLACK, 0);
                    EVENT_START_STEP(scene, 2);
                }
            }
            break;
    }
    Stage01_UpdateMessageBox(scene);
    Stage01_DrawMarkers(scene);
    Stage01_DrawBackgroundTiles(scene);
    AdvanceEventSceneTimeline();
}

/* 0x800E8254 */
void Stage01_PushCursorOffLinkedIcon(EventScene *scene)
{
    int distance;
    int dx;
    int dy;
    EntityBody *cursor;
    WorldMapPosition *cursorPos = &WORLD_MAP_POSITIONS(scene)->cursor;
    WorldMapPosition *linkedPos = &WORLD_MAP_POSITIONS(scene)->linked;
    /* Pushes the cursor out of the box around the linked icon. */
    distance = cursorPos->x - linkedPos->x;
    if (distance >= 0) {
        dx = 43 - distance;
    } else {
        dx = 43 - (linkedPos->x - cursorPos->x);
    }
    distance = cursorPos->z - linkedPos->z;
    if (distance >= 0) {
        dy = 19 - distance;
    } else {
        dy = 19 - (linkedPos->z - cursorPos->z);
    }
    if (dx < 0 || dy < 0) {
        return;
    }
    if (dx < dy) {
        if (cursorPos->previousX < linkedPos->x) {
            cursorPos->x -= dx;
        } else {
            cursorPos->x += dx;
        }
        cursorPos->previousX = cursorPos->x;
    } else {
        if (cursorPos->previousZ < linkedPos->z) {
            cursorPos->z -= dy;
        } else {
            cursorPos->z += dy;
        }
        cursorPos->previousZ = cursorPos->z;
    }
    cursor = WORLD_MAP(scene)->cursor;
    cursor->position.components.x.parts.units = cursorPos->x;
    cursor->position.components.z.parts.units = cursorPos->z;
}

/* 0x800E8D50 */
void Stage01_DrawBackgroundTiles(EventScene *scene)
{
    uint32_t *orderingTable;
    uint32_t *packet;
    int i;
    int j;
    WorldMapSetupData *setup = WORLD_MAP_SETUP(scene);
    orderingTable = g_orderingTable + SceneDepths() - 1; /* farther view */
    BeginFIWorldMap(&setup->cursor.initialX, setup->cursor.initialX, setup->cursor.initialZ); /* frame interpolation */
    packet = g_nextPacket;
    for (i = 0; i < 4; i++) {
        SetDrawMode((DR_MODE *)packet, 1, 1, (i * 2 + 0x15) | 0x80, 0);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        g_mapOriginX = (!(i & 1) ? -96 : 160) - setup->cursor.initialX;
        g_mapOriginY = setup->cursor.initialZ - (i > 1 ? 0 : 256) + 120;
        g_mapSpriteTexture.components.clut = (i + 0x1f0) << 6;
        for (j = 0; j < 16; j++) {
            g_mapSpriteTexture.components.u = (j & 3) << 6;
            g_mapSpriteV = (j & 0xc) << 4;
            g_mapSpriteX = g_mapOriginX + g_mapSpriteTexture.components.u;
            g_mapSpriteY = g_mapOriginY + g_mapSpriteV;
            GPU_PACKET_FIELD(packet, TileSpritePacket, color) = 0x64808080;
            GPU_PACKET_FIELD(packet, TileSpritePacket, wh) = 0x400040;
            GPU_PACKET_FIELD(packet, TileSpritePacket, uv) = g_mapSpriteTexture.word;
            GPU_PACKET_FIELD(packet, TileSpritePacket, xy) = g_mapSpritePositionWord;
            *packet = PACKET_TAG(packet + 5, 4);
            packet += 5;
        }
    }
    packet -= 5;
    *packet = PACKET_TAG(PACKET_AT(*orderingTable & 0xffffff), 4);
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    packet += 5;
    g_nextPacket = packet;
    EndFIWorldMap(); /* frame interpolation */
}

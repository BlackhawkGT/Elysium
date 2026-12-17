#include "ps1_libgte.h"
#include "area_door.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "map_trigger_search.h"
#include "map_collision_work.h"
#include "angles.h"
#include "area_transition.h"
#include "door_triggers.h"
#include "flag_names.h"
#include "game_dialogue_files.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "scene_data.h"

/* 0x800B88E0 */
uint32_t TryShowDoorMessage(AreaDoor *door)
{
    if (!IsGameFlagSet(FLAG_ALL_DOORS_LOCKED) && !IsGameFlagSet(FLAG_DOOR_LOCKED(door->id & 0x1f))) {
        return 0;
    }
    if (door->lockedMessage >= 0) {
        BeginDialogueAtPosition(&g_touchedTrigger.position.x, 0, 0, 0, door->lockedMessage);
    }
    return 1;
}

/* 0x800B8868 */
/* CheckDoorTriggers passes the trigger's argument, which is never read. */
uint32_t CanPlayerOpenDoor(Player *player, int arg)
{
    int action;
    if (player == 0) {
        return 0;
    }
    action = player->action;
    if (g_areaTransition.state == 0 && ((unsigned int)action < 2 || action == 4) &&
        (player->buttonsHeld & player->actionButton) != 0) {
        if (ClassifyPlayerMotionFlags(player) == 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x800B84B4 */
uint32_t FindTriggerAtEntity(Player *entity, uint16_t *trigger)
{
    SVECTOR ahead, aheadStep;
    TriggerMatrix matrix;
    CollisionShape box;
    SVECTOR origin, pos, shifted;
    unsigned cellCount;
    int zoneCount, range;
    MapPiecePlacement *zone;
    unsigned flags;
    unsigned attr;
    Player *player = &g_player;

    pos.x = shifted.x = entity->position.components.x.parts.units;
    pos.y = shifted.y = entity->position.components.y.parts.units;
    pos.z = shifted.z = entity->position.components.z.parts.units;
    cellCount = ListMapCellsAroundPoint(&pos.x);
    g_collisionShapeXRange = 0x1ffff;
    g_collisionShapeYRange = 0x1ffff;
    g_collisionShapeZRange = 0x1ffff;
    matrix.d[0] = 4096;
    matrix.d[1] = 0;
    matrix.d[2] = 4096;
    matrix.d[3] = 0;
    matrix.d[4] = 4096;
    matrix.d[5] = 0;
    matrix.d[6] = 0;
    matrix.d[7] = 0;
    RotMatrixY(entity->rotation.heading, &matrix.matrix);
    ahead.x = 0;
    ahead.y = 0;
    ahead.z = -64;
    ApplyMatrixSV(&matrix.matrix, &ahead, &aheadStep);
    shifted.x += aheadStep.x;
    shifted.z += aheadStep.z;
    while (cellCount-- > 0) {
        if (((uint16_t)COLLISION_CELL(cellCount)->attribute & 0x4000) == 0) {
            zone = (MapPiecePlacement *)GetMapPieceWorldPosition(COLLISION_CELL(cellCount)->attribute, &zoneCount,
                                                                 &origin.x);
            do {
                flags = (uint16_t)zone->typeAndGroups;
                attr = zone->typeAndGroups >> 16;
                if (flags < 0x100) {
                    zone++;
                    continue;
                }
                if (attr & 0x8000) {
                    g_collisionPaddedPoint = shifted;
                } else {
                    g_collisionPaddedPoint = pos;
                }
                range = zone->xRange.packed;
                box.minX = range + origin.x;
                box.maxX = (range >> 16) + origin.x;
                range = zone->zRange.packed;
                box.minZ = range + origin.z;
                box.maxZ = (range >> 16) + origin.z;
                if (g_cellShapeCollisionTests[(flags & 0xf0) >> 4](&box, flags) == 0) {
                    zone++;
                    continue;
                }
                range = zone->yRange.packed;
                box.minY = origin.y + range;
                box.maxY = (range >> 16) + origin.y;
                TestCollisionShapeType(&box, flags, 0);
                if (g_collisionPoint.y > box.minY && g_collisionPoint.y < box.maxY &&
                    ((flags >> 8) != 0x10 || !(attr & 0x400) ||
                     (((player->rotation.heading + ANGLE_45) & ANGLE_MASK) >> 10) == ((attr & 0x300) >> 8))) {
                    trigger[2] = (zone->xRange.ends.min + zone->xRange.ends.max) / 2 + origin.x;
                    trigger[3] = (zone->yRange.ends.min + zone->yRange.ends.max) / 2 + origin.y;
                    trigger[4] = (zone->zRange.ends.min + zone->zRange.ends.max) / 2 + origin.z;
                    trigger[5] = ANGLE_MASK & entity->rotation.heading;
                    trigger[0] = flags >> 8;
                    trigger[1] = attr;
                    return 1;
                }
                zone++;
            } while (--zoneCount);
        }
    }
    trigger[0] = 0;
    trigger[1] = 0;
    return 0;
}

/* 0x800B7824 */
int CheckDoorTriggers(Player *entity)
{
    Player *player;
    AreaDoor *door;
    int heading;
    int side;
    int x;
    int z;
    int type;
    int arg;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    if (FindTriggerAtEntity(entity, &g_touchedTrigger.type) == 0) {
        return 0;
    }
    if (GetEntityPool(entity->index) == 0) {
        player = entity;
        if (entity->controlLock & PLAYER_CONTROLS_LOCKED) {
            return 0;
        }
    } else {
        player = 0;
    }
    type = g_touchedTrigger.type;
    arg = g_touchedTrigger.arg;
    switch (type) {
        case 1: {
            if (player == 0) {
                break;
            }
            if (IsGameFlagSet(FLAG_WALK_THROUGH_EXITS_OFF)) {
                break;
            }
            door = g_areaDoors;
            while (door->id != -1) {
                if (g_areaTransition.state == 0 && g_touchedTrigger.position.x == door->trigger.x &&
                    g_touchedTrigger.position.y == door->trigger.y && g_touchedTrigger.position.z == door->trigger.z) {
                    g_areaTransition.state = -1;
                    g_areaTransition.placement = 0;
                    g_areaTransition.doorId = door->id;
                    g_areaTransition.doorParam = door->param;
                    g_areaTransition.stage = door->stage;
                    g_areaTransition.area = door->area;
                    g_areaTransition.doorX = door->destination.x - door->trigger.x;
                    g_areaTransition.doorY = 0;
                    g_areaTransition.doorZ = door->destination.z - door->trigger.z;
                    g_areaTransition.posX = player->position.components.x.parts.units + g_areaTransition.doorX;
                    g_areaTransition.posY = player->position.components.y.parts.units;
                    g_areaTransition.posZ = player->position.components.z.parts.units + g_areaTransition.doorZ;
                    g_areaTransition.angle = player->rotation.heading;
                    break;
                }
                door++;
            }
            break;
        }
        case 10: {
            if (player == 0) {
                break;
            }
            door = g_areaDoors;
            while (door->id != -1) {
                if (g_touchedTrigger.position.x == door->trigger.x && g_touchedTrigger.position.y == door->trigger.y &&
                    g_touchedTrigger.position.z == door->trigger.z) {
                    if (g_areaTransition.state == 0) {
                        g_areaTransition.state = IsDoorEnabled(door);
                        g_areaTransition.placement = 0;
                        g_areaTransition.doorId = door->id;
                        g_areaTransition.doorParam = door->param;
                        g_areaTransition.eventSceneIndex = type - 2;
                        g_areaTransition.doorStyle = door->style;
                        g_areaTransition.stage = door->stage;
                        g_areaTransition.area = door->area;
                        *(AreaDoorSpot *)&g_areaTransition.doorX = door->trigger;
                        g_areaTransition.posX = door->destination.x;
                        g_areaTransition.posY = door->destination.y;
                        g_areaTransition.posZ = door->destination.z;
                        g_areaTransition.angle = player->rotation.heading;
                        g_areaTransition.fadeIn = 0x28;
                        g_areaTransition.fadeOut = 2;
                        SetGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                        QueueStageDiscSeek(0);
                        break;
                    } else if (player->position.components.y.parts.units > door->trigger.y) {
                        player->position.components.y.parts.units = door->trigger.y;
                    }
                    break;
                }
                door++;
            }
            break;
        }
        case 2:
        case 3:
        case 8:
        case 9: {
            if (CanPlayerOpenDoor(player, arg) == 0) {
                break;
            }
            door = g_areaDoors;
            while (door->id != -1) {
                if (g_touchedTrigger.position.x == door->trigger.x && g_touchedTrigger.position.y == door->trigger.y &&
                    g_touchedTrigger.position.z == door->trigger.z &&
                    ((g_touchedTrigger.position.heading - door->trigger.heading + ANGLE_45) & ANGLE_MASK) < ANGLE_90) {
                    if (TryShowDoorMessage(door)) {
                        break;
                    }
                    g_areaTransition.state = IsDoorEnabled(door);
                    g_areaTransition.placement = 0;
                    g_areaTransition.doorId = door->id;
                    g_areaTransition.doorParam = door->param;
                    g_areaTransition.eventSceneIndex = type - 2;
                    g_areaTransition.doorStyle = door->style;
                    g_areaTransition.stage = door->stage;
                    g_areaTransition.area = door->area;
                    *(AreaDoorSpot *)&g_areaTransition.doorX = door->trigger;
                    *(AreaDoorSpot *)&g_areaTransition.posX = door->destination;
                    if (g_gameplayState.location.bytes.stage != door->stage) {
                        g_areaTransition.fadeIn = 0x28;
                        g_areaTransition.fadeOut = 2;
                    } else {
                        g_areaTransition.fadeOut = g_areaTransition.fadeIn = 0xff;
                    }
                    SetGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                    QueueStageDiscSeek(0);
                    break;
                }
                door++;
            }
            break;
        }
        case 4:
        case 5:
        case 6:
        case 7:
        case 11: {
            if (CanPlayerOpenDoor(player, arg) == 0) {
                break;
            }
            door = g_areaDoors;
            while (door->id != -1) {
                if ((x = g_touchedTrigger.position.x) == door->trigger.x &&
                    g_touchedTrigger.position.y == door->trigger.y &&
                    (z = g_touchedTrigger.position.z) == door->trigger.z) {
                    heading = g_touchedTrigger.position.heading;
                    if ((((heading - door->trigger.heading + ANGLE_45) & ANGLE_MASK) >> 10) == 0) {
                        side = (uint32_t)((heading + ANGLE_45) & ANGLE_MASK) >> 10;
                        if (side == 0 && entity->position.components.z.parts.units < z) {
                            door++;
                            continue;
                        }
                        if (side == 1 && entity->position.components.x.parts.units < x) {
                            door++;
                            continue;
                        }
                        if (side == 2 && entity->position.components.z.parts.units > z) {
                            door++;
                            continue;
                        }
                        if (side == 3 && entity->position.components.x.parts.units > x) {
                            door++;
                            continue;
                        }
                        if (TryShowDoorMessage(door)) {
                            break;
                        }
                        g_areaTransition.state = IsDoorEnabled(door);
                        g_areaTransition.placement = 0;
                        g_areaTransition.doorId = door->id;
                        g_areaTransition.doorParam = door->param;
                        g_areaTransition.eventSceneIndex = type - 2;
                        g_areaTransition.doorStyle = door->style;
                        g_areaTransition.stage = door->stage;
                        g_areaTransition.area = door->area;
                        *(AreaDoorSpot *)&g_areaTransition.doorX = door->trigger;
                        *(AreaDoorSpot *)&g_areaTransition.posX = door->destination;
                        g_areaTransition.fadeIn = 0x26;
                        g_areaTransition.fadeOut = 2;
                        SetGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                        QueueStageDiscSeek(0);
                        break;
                    }
                }
                door++;
            }
            break;
        }
        case 13: {
            if (CanPlayerOpenDoor(player, arg) == 0) {
                break;
            }
            door = g_areaDoors;
            while (door->id != -1) {
                if (g_touchedTrigger.position.x == door->trigger.x && g_touchedTrigger.position.y == door->trigger.y &&
                    g_touchedTrigger.position.z == door->trigger.z &&
                    ((g_touchedTrigger.position.heading - door->trigger.heading + ANGLE_45) & ANGLE_MASK) < ANGLE_90) {
                    if (TryShowDoorMessage(door)) {
                        break;
                    }
                    g_areaTransition.state = IsDoorEnabled(door);
                    g_areaTransition.placement = 0;
                    g_areaTransition.doorId = door->id;
                    g_areaTransition.doorParam = door->param;
                    g_areaTransition.eventSceneIndex = type - 2;
                    g_areaTransition.doorStyle = door->style;
                    g_areaTransition.stage = door->stage;
                    g_areaTransition.area = door->area;
                    *(AreaDoorSpot *)&g_areaTransition.doorX = door->trigger;
                    *(AreaDoorSpot *)&g_areaTransition.posX = door->destination;
                    g_areaTransition.fadeIn = 0x1a;
                    g_areaTransition.fadeOut = 0xa;
                    SetGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                    QueueStageDiscSeek(0);
                    break;
                }
                door++;
            }
            break;
        }
        case 12: {
            if (CanPlayerOpenDoor(player, arg) == 0) {
                break;
            }
            door = g_areaDoors;
            while (door->id != -1) {
                if (g_touchedTrigger.position.x == door->trigger.x && g_touchedTrigger.position.y == door->trigger.y &&
                    g_touchedTrigger.position.z == door->trigger.z) {
                    if (TryShowDoorMessage(door)) {
                        break;
                    }
                    g_areaTransition.state = IsDoorEnabled(door);
                    g_areaTransition.placement = 0;
                    g_areaTransition.doorId = door->id;
                    g_areaTransition.doorParam = door->param;
                    g_areaTransition.eventSceneIndex = type - 2;
                    g_areaTransition.doorStyle = door->style;
                    g_areaTransition.stage = door->stage;
                    g_areaTransition.area = door->area;
                    *(AreaDoorSpot *)&g_areaTransition.doorX = door->trigger;
                    *(AreaDoorSpot *)&g_areaTransition.posX = door->destination;
                    g_areaTransition.fadeIn = 0x28;
                    g_areaTransition.fadeOut = 2;
                    SetGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                    QueueStageDiscSeek(0);
                    break;
                }
                door++;
            }
            break;
        }
        case 15: {
            if (player == 0) {
                break;
            }
            if (g_areaTransition.state != 0) {
                break;
            }
            door = g_areaDoors;
            while (door->id != -1) {
                if (g_touchedTrigger.position.x == door->trigger.x && g_touchedTrigger.position.y == door->trigger.y &&
                    g_touchedTrigger.position.z == door->trigger.z) {
                    g_areaTransition.state = IsDoorEnabled(door);
                    g_areaTransition.placement = 0;
                    g_areaTransition.doorId = door->id;
                    g_areaTransition.doorParam = door->param;
                    g_areaTransition.eventSceneIndex = type - 2;
                    g_areaTransition.doorStyle = door->style;
                    g_areaTransition.stage = door->stage;
                    g_areaTransition.area = door->area;
                    *(AreaDoorSpot *)&g_areaTransition.doorX = door->trigger;
                    *(AreaDoorSpot *)&g_areaTransition.posX = door->destination;
                    g_areaTransition.fadeIn = 0x28;
                    g_areaTransition.fadeOut = 2;
                    SetGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                    QueueStageDiscSeek(0);
                    break;
                }
                door++;
            }
            break;
        }
        case 16:
            if (CanPlayerOpenDoor(player, arg) == 0) {
                break;
            }
            if ((arg & 0x4000) == 0) {
                break;
            }
            BeginDialogueAtPosition(&g_touchedTrigger.position.x, 0, 0, 0, arg & 0xff);
            break;
        case 17:
            if (player == 0) {
                break;
            }
            if (player->airborne & player->wasAirborne) {
                break;
            }
            if (player->onEntity != 0) {
                break;
            }
            side = arg & 3;
            if (side == 0) {
                if (!IsGameFlagSet(FLAG_FREEZING_FLOORS_OFF)) {
                    player->status |= PLAYER_FREEZING | PLAYER_ON_FREEZING_FLOOR;
                    player->statusTimers[0] = 512;
                }
            }
            if (side == 1) {
                if (!IsGameFlagSet(FLAG_HOT_FLOORS_OFF)) {
                    if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FLAME_BARRIER)) {
                        player->status |= PLAYER_BURNING | PLAYER_ON_HOT_FLOOR;
                        player->statusTimers[1] = 512;
                    } else {
                        player->status |= PLAYER_ON_HOT_FLOOR;
                    }
                    if (player->shoes != 3) {
                        player->maxSinkDepth = 64;
                    }
                }
            }
            if (side == 2) {
                if (!IsGameFlagSet(FLAG_ELECTRIC_FLOORS_OFF) && player->shoes != 5) {
                    if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LIGHT_BARRIER)) {
                        player->status |= PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR;
                        player->statusTimers[2] = 512;
                    } else {
                        player->status |= PLAYER_ON_ELECTRIC_FLOOR;
                    }
                }
            }
            if (side == 3) {
                if (!IsGameFlagSet(FLAG_WEAKENING_FLOORS_OFF)) {
                    player->status |= PLAYER_BUSTER_WEAKENED | PLAYER_ON_WEAKENING_FLOOR;
                    player->statusTimers[3] = 512;
                }
            }
            break;
    }
    return type;
}

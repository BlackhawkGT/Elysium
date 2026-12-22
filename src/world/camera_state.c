#include "angles.h"
#include "animation_playback.h"
#include "area_camera.h"
#include "camera.h"
#include "camera_orbit.h"
#include "camera_snapshot.h"
#include "collision_functions.h"
#include "collision_surface.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "map_sweep_runtime.h"
#include "math_macros.h"
#include "models_props.h"
#include "player_ledge.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_camera_data.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "state_tables.h"
#include "world_functions.h"

/* 0x80016AB8 */
void RestoreCameraAfterDialogue(Camera *camera)
{
    FICameraCut(); /* frame interpolation */
    camera->target = camera->savedTarget;
    camera->view.height = camera->savedView.height;
    camera->view.distance = camera->savedView.distance;
    camera->view.yaw = camera->savedView.yaw;
    camera->view.pitch = camera->savedView.pitch;
    camera->view.roll = camera->savedView.roll;
    camera->blendMode = 0;
    camera->modeData.modeWord = 0;
}

/* 0x80016B18 */
void StartCameraShake(int force, uint32_t strength, uint16_t step)
{
    Camera *camera = &g_cameraState;
    if ((uint32_t)camera->shake <= strength || force != 0) {
        camera->shake = (short)strength;
        camera->shakeStep = step;
    }
}

/* 0x80016954 */
void SetTalkCameraTarget(EntityPosition *target)
{
    Camera *camera = &g_cameraState;
    camera->savedTarget = camera->target;
    camera->savedView.height = camera->blendFromView.height = camera->blendToView.height = camera->view.height;
    camera->savedView.distance = camera->blendFromView.distance = camera->blendToView.distance = camera->view.distance;
    /* The angles are sign-extended from 12 bits. */
    camera->savedView.yaw = camera->blendFromView.yaw = camera->blendToView.yaw =
        (int16_t)((uint16_t)camera->view.yaw << 4) >> 4;
    camera->savedView.pitch = camera->blendFromView.pitch = camera->blendToView.pitch =
        (int16_t)((uint16_t)camera->view.pitch << 4) >> 4;
    camera->savedView.roll = camera->blendFromView.roll = camera->blendToView.roll =
        (int16_t)((uint16_t)camera->view.roll << 4) >> 4;
    if (target != 0) {
        camera->talkPartner = target;
    }
    camera->modeData.modeWord = 2;
}

/* 0x80016B4C */
void StartCameraShakeAt(int strength, int step, int nearRadius, uint32_t farRadius, EntityPosition *position)
{
    int32_t offset[3];
    uint32_t distance;
    int shake;
    Camera *camera;
    ShortVector *cameraPosition = &g_cameraPosition;

    offset[0] = cameraPosition->x - position->x.parts.units;
    offset[1] = cameraPosition->y - position->y.parts.units;
    offset[2] = cameraPosition->z - position->z.parts.units;
    distance = SquareRoot0((uint32_t)offset[0] * offset[0] + (uint32_t)offset[1] * offset[1] +
                           (uint32_t)offset[2] * offset[2]);
    if (distance <= farRadius) {
        /* The clamp writes offset[2] instead of distance, so it changes nothing. */
        if (distance < (uint32_t)nearRadius) {
            offset[2] = nearRadius;
        }
        shake = ((farRadius - distance) * strength) / (farRadius - nearRadius) + 1;
        camera = &g_cameraState;
        if (camera->shake <= shake) {
            camera->shake = (short)shake;
            camera->shakeStep = (short)(((farRadius - distance) * step) / (farRadius - nearRadius)) + 1;
        }
    }
}

/* 0x80015B68 */
void SetOrbitCamera(int *target, int distance, uint32_t yaw, uint32_t pitch, uint32_t roll)
{
    int scaledDistance;
    uint32_t pitchIndex;
    VECTOR toCamera;
    yaw &= ANGLE_MASK;
    g_cameraState.rotation.angles.pitch = -pitch & ANGLE_MASK;
    g_cameraState.rotation.angles.yaw = yaw;
    g_cameraState.rotation.angles.roll = roll & ANGLE_MASK;
    RotMatrixYXZ_gte((SVECTOR *)&g_cameraState.rotation, &g_modelViewMatrix);
    TransposeMatrix(&g_modelViewMatrix, &g_transposedCameraMatrix);
    scaledDistance = distance << g_mapScaleShift;
    pitchIndex = pitch & ANGLE_MASK;
    toCamera.x =
        (-target[0] << g_mapScaleShift) + ((scaledDistance * SIN_AT(yaw * 4) >> 12) * COS_AT(pitchIndex * 4) >> 12);
    toCamera.y = (-target[1] << g_mapScaleShift) + (scaledDistance * SIN_AT(pitchIndex * 4) >> 12);
    toCamera.z =
        (-target[2] << g_mapScaleShift) + ((scaledDistance * COS_AT(yaw * 4) >> 12) * COS_AT(pitchIndex * 4) >> 12);
    ApplyMatrixLV(&g_transposedCameraMatrix, &toCamera, &g_transposedCameraTranslation);
    g_viewMatrix = g_transposedCameraMatrix;
    toCamera.x = ((distance * SIN_AT(yaw * 4) >> 12) * COS_AT(pitchIndex * 4) >> 12) - target[0];
    toCamera.y = (distance * SIN_AT(pitchIndex * 4) >> 12) - target[1];
    toCamera.z = ((distance * COS_AT(yaw * 4) >> 12) * COS_AT(pitchIndex * 4) >> 12) - target[2];
    g_cameraState.previousPosition = g_cameraState.position;
    g_cameraPosition.x = -toCamera.x;
    g_cameraState.position.x = g_cameraPosition.x;
    g_cameraPosition.y = -toCamera.y;
    g_cameraState.position.y = g_cameraPosition.y;
    g_cameraPosition.z = -toCamera.z;
    g_cameraState.position.z = g_cameraPosition.z;
    ApplyMatrixLV(&g_transposedCameraMatrix, &toCamera, &toCamera);
    g_mapViewTranslation->x = toCamera.x;
    g_mapViewTranslation->y = toCamera.y;
    g_mapViewTranslation->z = toCamera.z;
    FIOrbitCamera(target, distance, yaw, pitch, roll); /* frame interpolation */
}

/* 0x800B17A0 */
int TestEntityMapCollision(EntityBody *entity)
{
    uint32_t entityCollisionMask;
    entityCollisionMask = GetEntityCollisionGroup(entity->index);
    return TestLineMapCollision(&entity->position.coordinates, &entity->previousPosition, entity->collisionShape,
                                entityCollisionMask);
}

/* 0x800B280C */
int MeasureWallAhead(Player *entity)
{
    uint32_t entityCollisionMask;
    uint32_t entityPool;
    int turnAngle;
    entityCollisionMask = GetEntityCollisionGroup(entity->index);
    entityPool = GetEntityPool(entity->index);
    if (entityPool != 0) {
        turnAngle = 0;
    } else {
        turnAngle = entity->rotationOffset.heading;
    }
    /* The X distance is in the low half, the Z distance in the high half. */
    return (int)GetDistanceToNearestWall((uint32_t *)&entity->position, (short *)entity->collisionShape,
                                         entity->rotation.heading - turnAngle, entityCollisionMask);
}

/* 0x800B2870 */
uint32_t GetDistanceToNearestWall(int *position, short *bounds, int heading, uint32_t collisionGroups)
{
    CollisionShape box;
    SweepCollisionOffset pieceOrigin;
    int count;
    uint32_t cellCount;
    int bestX;
    int bestZ;
    int wallAngle;
    int facing;
    uint32_t flags;
    uint32_t type;
    int range;
    MapPiecePlacement *shape;
    int inside;
    int px;
    int pz;
    int distanceX;
    int distanceZ;
    bestZ = 32767;
    bestX = 32767;
    g_collisionAgainstEntity = 0;
    g_collisionPushedSides = 0;
    g_collisionPoint.x = ((short *)position)[1];
    g_collisionPoint.y = ((short *)position)[3];
    g_collisionPoint.z = ((short *)position)[5];
    cellCount = ListMapCellsAroundPoint(&g_collisionPoint.x);
    SetCollisionOffset((uint32_t *)bounds);
    while (cellCount-- > 0) {
        if (*(uint16_t *)COLLISION_CELL(cellCount) & 0x4000) {
            continue;
        }
        shape = (MapPiecePlacement *)GetMapPieceWorldPosition(*(uint16_t *)COLLISION_CELL(cellCount), &count,
                                                              (short *)&pieceOrigin);
        do {
            flags = shape->typeAndGroups;
            if ((flags & 0xffff) >= 0x100 || !((flags >> 16) & collisionGroups)) {
                shape++;
                continue;
            }
            range = shape->xRange.packed;
            box.minX = pieceOrigin.x + range;
            box.maxX = pieceOrigin.x + (range >> 16);
            range = shape->zRange.packed;
            box.minZ = pieceOrigin.z + range;
            box.maxZ = pieceOrigin.z + (range >> 16);
            type = (flags & 0xf0) >> 4;
            if (type < 2) {
                facing = (heading + ANGLE_45) >> 10 & 3;
                if ((facing & 1) == 0) {
                    inside = g_collisionPoint.x > box.minX;
                    if (inside) {
                        inside = g_collisionPoint.x < box.maxX;
                    }
                } else {
                    inside = g_collisionPoint.z > box.minZ;
                    if (inside) {
                        inside = g_collisionPoint.z < box.maxZ;
                    }
                }
                if (inside) {
                    g_cellShapeCollisionTests[type](&box, flags);
                    range = shape->yRange.packed;
                    box.minY = pieceOrigin.y + range;
                    box.maxY = pieceOrigin.y + (range >> 16);
                    TestCollisionShapeType(&box, flags, 1);
                    if (g_collisionPoint.y > box.minY && g_collisionPoint.y < box.maxY) {
                        switch (facing) {
                            case 0:
                                pz = box.maxZ - g_collisionPoint.z;
                                if (ABS(bestZ) > ABS(pz) && g_collisionPoint.z > box.minZ) {
                                    bestZ = pz;
                                    g_collisionWallHeading = 0;
                                }
                                break;
                            case 1:
                                px = box.maxX - g_collisionPoint.x;
                                if (ABS(bestX) > ABS(px) && g_collisionPoint.x > box.minX) {
                                    bestX = px;
                                    g_collisionWallHeading = ANGLE_90;
                                }
                                break;
                            case 2:
                                pz = box.minZ - g_collisionPoint.z;
                                if (ABS(bestZ) > ABS(pz) && g_collisionPoint.z < box.maxZ) {
                                    bestZ = pz;
                                    g_collisionWallHeading = ANGLE_180;
                                }
                                break;
                            case 3:
                                px = box.minX - g_collisionPoint.x;
                                if (ABS(bestX) > ABS(px) && g_collisionPoint.x < box.maxX) {
                                    bestX = px;
                                    g_collisionWallHeading = ANGLE_270;
                                }
                                break;
                        }
                    }
                }
            } else if (g_collisionPoint.x > box.minX && g_collisionPoint.x < box.maxX &&
                       g_collisionPoint.z > box.minZ && g_collisionPoint.z < box.maxZ) {
                if (type & 1) {
                    wallAngle = ratan2(box.maxX - box.minX, box.maxZ - box.minZ);
                } else {
                    wallAngle = ratan2(box.minX - box.maxX, box.maxZ - box.minZ) + ANGLE_90;
                }
                if (type == ((heading - wallAngle + ANGLE_225) >> 10 & 3) + 2) {
                    g_cellShapeCollisionTests[type](&box, flags);
                    range = shape->yRange.packed;
                    box.minY = pieceOrigin.y + range;
                    box.maxY = pieceOrigin.y + (range >> 16);
                    TestCollisionShapeType(&box, flags, 1);
                    if (g_collisionPoint.y > box.minY && g_collisionPoint.y < box.maxY) {
                        if (type & 1) {
                            px = box.minX +
                                 (box.maxX - box.minX) * (g_collisionPoint.z - box.minZ) / (box.maxZ - box.minZ);
                            pz = box.minZ +
                                 (box.maxZ - box.minZ) * (g_collisionPoint.x - box.minX) / (box.maxX - box.minX);
                        } else {
                            px = box.minX +
                                 (box.maxX - box.minX) * (g_collisionPoint.z - box.maxZ) / (box.minZ - box.maxZ);
                            pz = box.minZ +
                                 (box.maxZ - box.minZ) * (g_collisionPoint.x - box.maxX) / (box.minX - box.maxX);
                        }
                        distanceX = (px - g_collisionPoint.x) * ABSDIFF(pz, g_collisionPoint.z) /
                                    (ABSDIFF(px, g_collisionPoint.x) + ABSDIFF(pz, g_collisionPoint.z));
                        distanceZ = (pz - g_collisionPoint.z) * ABSDIFF(px, g_collisionPoint.x) /
                                    (ABSDIFF(px, g_collisionPoint.x) + ABSDIFF(pz, g_collisionPoint.z));
                        if (distanceX > 0) {
                            distanceX -= bounds[1];
                            if (distanceX < 0) {
                                distanceX = 0;
                            }
                        } else {
                            distanceX -= bounds[0];
                            if (distanceX > 0) {
                                distanceX = 0;
                            }
                        }
                        if (distanceZ > 0) {
                            distanceZ -= bounds[5];
                            if (distanceZ < 0) {
                                distanceZ = 0;
                            }
                        } else {
                            distanceZ -= bounds[4];
                            if (distanceZ > 0) {
                                distanceZ = 0;
                            }
                        }
                        if (ABS(bestX) > ABS(distanceX)) {
                            bestX = distanceX;
                            g_collisionWallHeading = (wallAngle + type * ANGLE_90) & ANGLE_MASK;
                        }
                        if (ABS(bestZ) > ABS(distanceZ)) {
                            bestZ = distanceZ;
                            g_collisionWallHeading = (wallAngle + type * ANGLE_90) & ANGLE_MASK;
                        }
                    }
                }
            }
            shape++;
        } while (--count != 0);
    }
    return (bestX & 0xffff) | (bestZ << 16);
}

/* 0x800169FC */
void StartTalkCameraBlend(int closedEarly)
{
    Camera *camera = &g_cameraState;
    camera->blendMode = 0xff;
    camera->blendFrom = camera->target;
    {
        uint16_t height, distance, yaw, pitch, roll;
        height = camera->view.height;
        distance = camera->view.distance;
        yaw = camera->view.yaw;
        pitch = camera->view.pitch;
        roll = camera->view.roll;
        camera->blendFromView.height = height;
        camera->blendFromView.distance = distance;
        camera->blendFromView.yaw = yaw;
        camera->blendFromView.pitch = pitch;
        camera->blendFromView.roll = roll;
    }
    camera->blendTo = camera->savedTarget;
    {
        uint16_t height, distance, yaw, pitch, roll;
        height = camera->savedView.height;
        distance = camera->savedView.distance;
        yaw = camera->savedView.yaw;
        pitch = camera->savedView.pitch;
        roll = camera->savedView.roll;
        camera->blendToView.height = height;
        camera->blendToView.distance = distance;
        camera->blendToView.yaw = yaw;
        camera->blendToView.pitch = pitch;
        camera->blendToView.roll = roll;
    }
    if (closedEarly != 0) {
        camera->modeData.modeWord = 0x202;
    } else {
        camera->modeData.modeWord = 0x102;
    }
}

/* 0x8001626C */
void InitializeAreaCamera(AreaCamera *setup)
{
    Camera *camera = &g_cameraState;
    Player *player = &g_player;

    FICameraCut(); /* frame interpolation */
    camera->yawMode = setup->yawMode;
    camera->angleMode = setup->angleMode;
    camera->previousTarget.x = player->position.components.x.parts.units;
    camera->target.x = camera->previousTarget.x;
    camera->previousPosition.x = camera->previousTarget.x;
    camera->position.x = camera->previousTarget.x;
    camera->previousTarget.y = player->position.components.y.parts.units;
    camera->target.y = camera->previousTarget.y;
    camera->previousPosition.y = camera->previousTarget.y;
    camera->position.y = camera->previousTarget.y;
    camera->previousTarget.z = player->position.components.z.parts.units;
    camera->target.z = camera->previousTarget.z;
    camera->previousPosition.z = camera->previousTarget.z;
    camera->position.z = camera->previousTarget.z;
    camera->areaView.height = setup->height;
    camera->areaView.distance = setup->distance;
    camera->areaView.yaw = setup->yaw;
    camera->areaView.pitch = setup->pitch;
    camera->areaView.roll = setup->roll;
    camera->unusedSetting = 0;
    camera->lookPitch = 0;
    camera->rollOffset = 0;
    camera->shake = 0;
    camera->shakeHigh = 0;
    camera->shakeStep = 0;
}

/* 0x8001631C */
void UpdateOrbitCameraByMode(Camera *camera, Player *followed)
{
    short followedHeading;
    short goalHeading;
    short diff;
    short wraps;

    switch (camera->angleMode) {
        case 0:
            camera->view.pitch = camera->lookPitch + camera->areaView.pitch;
            camera->view.distance = camera->lookPitch + (short)(camera->areaView.distance + 512);
            camera->view.height = camera->areaView.height + (-camera->lookPitch >> 4);
            break;
        case 1:
            camera->view.pitch = camera->lookPitch + camera->areaView.pitch;
            camera->view.distance = (camera->lookPitch >> 1) + (short)(camera->areaView.distance + 512);
            camera->view.height = camera->areaView.height + (-camera->lookPitch >> 4);
            break;
        case 2:
            camera->view.pitch = camera->areaView.pitch;
            camera->view.distance = camera->areaView.distance + 512;
            camera->view.height = camera->areaView.height;
            break;
    }
    camera->target.x = followed->position.components.x.parts.units;
    camera->target.y = followed->position.components.y.parts.units - camera->view.height;
    camera->target.z = followed->position.components.z.parts.units;
    followedHeading = followed->rotation.heading;
    goalHeading = followedHeading + camera->areaView.yaw;
    switch (camera->yawMode) {
        case 0:
            camera->view.yaw = goalHeading;
            break;
        case 1:
            diff = ABS(camera->view.yaw - (followedHeading + ANGLE_180)) & ANGLE_MASK;
            wraps = diff > ANGLE_180;
            if (wraps) {
                diff = ANGLE_360 - diff;
            }
            if (diff > 128) {
                if (wraps) {
                    if (camera->view.yaw > goalHeading) {
                        camera->view.yaw += 128;
                    } else {
                        camera->view.yaw -= 128;
                    }
                } else {
                    if (camera->view.yaw > goalHeading) {
                        camera->view.yaw -= 128;
                    } else {
                        camera->view.yaw += 128;
                    }
                }
            } else {
                camera->view.yaw = goalHeading;
                camera->modeData.bytes.blendPhase = 0;
            }
            break;
    }
    camera->view.roll = camera->rollOffset + camera->areaView.roll;
    camera->target.y -= camera->shake >> 8;
    FICameraShake(camera->shake >> 8); /* frame interpolation */
    SetOrbitCamera(&camera->target.x, camera->view.distance, camera->view.yaw, camera->view.pitch, camera->view.roll);
}

/* 0x800B1B84 */
void TestCollisionShapeType(CollisionShape *box, uint16_t type, int mode)
{
    int x0, x1, y0, y1, z0, z1;
    int surfaceY, fromMinZ, fromMaxZ, depth, side, pointX, width, ymin;

    x0 = box->minX;
    y0 = box->minY;
    x1 = box->maxX;
    /* The slope cases lower y0; ymin keeps the starting bottom, which their results never go below. */
    ymin = y0;
    surfaceY = 0;
    z0 = box->minZ;
    z1 = box->maxZ;
    y1 = box->maxY;
    switch (type &= 0xff) {
        case 1:
        case 0x21:
        case 0x31:
        case 0x41:
        case 0x51:
            if (mode != 0) {
                box->minY = y1;
            }
            break;
        case 4:
        case 0x10:
        case 0x25:
        case 0x56:
            y0 -= (y1 - y0) * (g_collisionShape.maxZ - g_collisionShape.minZ) / (z1 - z0);
            surfaceY = y0 + (y1 - y0) * (g_collisionPoint.z - z0) / (z1 - z0);
            if (surfaceY < ymin) {
                surfaceY = ymin;
            }
            break;
        case 5:
        case 0x11:
        case 0x36:
        case 0x45:
            y0 -= (y1 - y0) * (g_collisionShape.maxZ - g_collisionShape.minZ) / (z1 - z0);
            surfaceY = y0 + (y1 - y0) * (z1 - g_collisionPoint.z) / (z1 - z0);
            if (surfaceY < ymin) {
                surfaceY = ymin;
            }
            break;
        case 6:
        case 0x12:
        case 0x26:
        case 0x35:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            surfaceY = y0 + (y1 - y0) * (g_collisionPoint.x - x0) / (x1 - x0);
            if (surfaceY < ymin) {
                surfaceY = ymin;
            }
            break;
        case 7:
        case 0x13:
        case 0x46:
        case 0x55:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            surfaceY = y0 + (y1 - y0) * (x1 - g_collisionPoint.x) / (x1 - x0);
            if (surfaceY < ymin) {
                surfaceY = ymin;
            }
            break;
        case 0x18:
            surfaceY = y0 + (y0 - y1) - (y1 - y0) * (g_collisionShape.maxZ - g_collisionShape.minZ) / (z1 - z0);
            if (g_collisionPoint.z > z0 + (z1 - z0) / 2) {
                box->minY = surfaceY + (y1 - surfaceY) * (g_collisionPoint.z - z0) / (z1 - z0);
                if (box->minY < y0) {
                    box->minY = y0;
                }
            } else {
                box->minY = surfaceY + (y1 - surfaceY) * (z1 - g_collisionPoint.z) / (z1 - z0);
                if (box->minY < y0) {
                    box->minY = y0;
                }
            }
            break;
        case 0x19:
            surfaceY = y0 + (y0 - y1) - (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            pointX = g_collisionPoint.x;
            if (pointX > x0 + (x1 - x0) / 2) {
                box->minY = surfaceY + (y1 - surfaceY) * (pointX - x0) / (x1 - x0);
                if (box->minY < y0) {
                    box->minY = y0;
                }
            } else {
                box->minY = surfaceY + (y1 - surfaceY) * (x1 - pointX) / (x1 - x0);
                if (box->minY < y0) {
                    box->minY = y0;
                }
            }
            break;
        case 0x1a:
            fromMinZ = g_collisionPoint.z - z0;
            surfaceY = y0 + (y0 - y1);
            width = x1 - x0;
            depth = z1 - z0;
            pointX = g_collisionPoint.x;
            side = 0;
            if (pointX < x0 + fromMinZ * width / depth) {
                side = 2;
            }
            fromMaxZ = z1 - g_collisionPoint.z;
            if (pointX < x0 + fromMaxZ * width / depth) {
                side |= 1;
            }
            switch (side) {
                case 0:
                    box->minY = surfaceY + (y1 - surfaceY) * (pointX - x0) / width;
                    break;
                case 1:
                    box->minY = surfaceY + (y1 - surfaceY) * fromMaxZ / depth;
                    break;
                case 2:
                    box->minY = surfaceY + (y1 - surfaceY) * fromMinZ / depth;
                    break;
                case 3:
                    box->minY = surfaceY + (y1 - surfaceY) * (x1 - pointX) / width;
                    break;
            }
            break;
        case 0x23:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y1 - (y1 - y0) * ((x1 - g_collisionPoint.x) + (z1 - g_collisionPoint.z)) / (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x16:
        case 0x24:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y0 + (y1 - y0) *
                                 ((x1 - g_collisionPoint.x) + (z1 - g_collisionPoint.z) + g_collisionShape.minX) /
                                 (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x33:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y1 - (y1 - y0) * ((x1 - g_collisionPoint.x) + (g_collisionPoint.z - z0)) / (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x17:
        case 0x34:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y0 + (y1 - y0) *
                                 ((x1 - g_collisionPoint.x) + (g_collisionPoint.z - z0) + g_collisionShape.minX) /
                                 (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x43:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y1 - (y1 - y0) * ((g_collisionPoint.x - x0) + (g_collisionPoint.z - z0)) / (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x14:
        case 0x44:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y0 + (y1 - y0) *
                                 ((g_collisionPoint.x - x0) + (g_collisionPoint.z - z0) + g_collisionShape.minX) /
                                 (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x53:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y1 - (y1 - y0) * ((g_collisionPoint.x - x0) + (z1 - g_collisionPoint.z)) / (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
        case 0x15:
        case 0x54:
            y0 -= (y1 - y0) * (g_collisionShape.maxX - g_collisionShape.minX) / (x1 - x0);
            box->minY = y0 + (y1 - y0) *
                                 ((g_collisionPoint.x - x0) + (z1 - g_collisionPoint.z) + g_collisionShape.minX) /
                                 (x1 - x0);
            if (box->minY < ymin) {
                box->minY = ymin;
            }
            break;
    }
    if (type >= 4 && type <= 7) {
        box->maxY = surfaceY;
    }
    if (type >= 0x10 && type <= 0x13) {
        box->minY = surfaceY;
    }
    if (type >= 0x20 && (type & 7) >= 5 && (type & 7) <= 6) {
        box->minY = surfaceY;
    }
    box->minY -= g_collisionShape.maxY;
    box->maxY -= g_collisionShape.minY;
}

/* 0x8001655C */
void StepCameraTargetTracking(Camera *camera)
{
    short yawDifference;
    short pitchDifference;
    short rollDifference;
    switch (camera->modeData.bytes.blendPhase) {
        case 0:
            if (camera->blendMode == 0) {
                break;
            }
            camera->blendFrom = camera->target;
            camera->blendTo.x = camera->talkPartner->x.parts.units;
            camera->blendTo.y = camera->talkPartner->y.parts.units - camera->blendToView.height;
            camera->blendTo.z = camera->talkPartner->z.parts.units;
            camera->blendToView.yaw =
                (short)((GetHeadingTo(&g_player.position.coordinates, camera->talkPartner) + camera->blendToView.yaw)
                        << 4) >>
                4;
            camera->modeData.bytes.blendPhase++;
        case 1:
        case 2:
            if (camera->modeData.bytes.blendPhase == 1) {
                camera->blendFramesLeft = 8;
            } else {
                camera->blendFramesLeft = 1;
                FICameraCut(); /* frame interpolation */
            }
            camera->modeData.bytes.blendPhase = 3;
        case 3:
            if (--camera->blendFramesLeft != 0) {
                camera->target.x =
                    camera->blendTo.x - (camera->blendFramesLeft * (camera->blendTo.x - camera->blendFrom.x) >> 3);
                camera->target.y =
                    camera->blendTo.y - (camera->blendFramesLeft * (camera->blendTo.y - camera->blendFrom.y) >> 3);
                camera->target.z =
                    camera->blendTo.z - (camera->blendFramesLeft * (camera->blendTo.z - camera->blendFrom.z) >> 3);
                camera->view.height =
                    camera->blendToView.height -
                    (camera->blendFramesLeft * (camera->blendToView.height - camera->blendFromView.height) >> 3);
                camera->view.distance =
                    camera->blendToView.distance -
                    (camera->blendFramesLeft * (camera->blendToView.distance - camera->blendFromView.distance) >> 3);
                yawDifference = camera->blendToView.yaw - camera->blendFromView.yaw;
                if (yawDifference < 0 ? -yawDifference > ANGLE_180 : yawDifference > ANGLE_180) {
                    if (yawDifference > 0) {
                        yawDifference -= ANGLE_360;
                    } else {
                        yawDifference += ANGLE_360;
                    }
                }
                camera->view.yaw = camera->blendToView.yaw - (camera->blendFramesLeft * yawDifference >> 3);
                pitchDifference = camera->blendToView.pitch - camera->blendFromView.pitch;
                if (pitchDifference < 0 ? -pitchDifference > ANGLE_180 : pitchDifference > ANGLE_180) {
                    if (pitchDifference > 0) {
                        pitchDifference -= ANGLE_360;
                    } else {
                        pitchDifference += ANGLE_360;
                    }
                }
                camera->view.pitch = camera->blendToView.pitch - (camera->blendFramesLeft * pitchDifference >> 3);
                rollDifference = camera->blendToView.roll - camera->blendFromView.roll;
                if (rollDifference < 0 ? -rollDifference > ANGLE_180 : rollDifference > ANGLE_180) {
                    if (rollDifference > 0) {
                        rollDifference -= ANGLE_360;
                    } else {
                        rollDifference += ANGLE_360;
                    }
                }
                camera->view.roll = camera->blendToView.roll - (camera->blendFramesLeft * rollDifference >> 3);
            } else {
                camera->target = camera->blendTo;
                camera->view.height = camera->blendToView.height;
                camera->view.distance = camera->blendToView.distance;
                camera->view.yaw = camera->blendToView.yaw;
                camera->view.pitch = camera->blendToView.pitch;
                camera->view.roll = camera->blendToView.roll;
                if (camera->blendMode == 0xff) {
                    FICameraCut(); /* frame interpolation */
                    camera->modeData.modeWord = 0;
                } else {
                    camera->modeData.bytes.blendPhase = 0;
                }
                camera->blendMode = 0;
            }
            break;
    }
    SetOrbitCamera(&camera->target.x, camera->view.distance, camera->view.yaw, camera->view.pitch, camera->view.roll);
}

/* 0x80015E6C */
void SetCameraLookAt(int *target, int *eye)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[96];
    int squared, distance, yaw, pitch;
    g_cameraState.target = *(CameraPoint *)target;
    squared = (target[0] - eye[0]) * (target[0] - eye[0]) + (target[2] - eye[2]) * (target[2] - eye[2]);
    distance = SquareRoot0(squared);
    if (distance != 0) {
        /* One Newton step refines the root. */
        distance = (squared / distance + distance) >> 1;
    }
    yaw = ratan2(eye[0] - target[0], eye[2] - target[2]) + ANGLE_180;
    pitch = ratan2(eye[1] - target[1], distance);
    SetOrbitCamera(target, distance, yaw, -pitch, 0);
}

/* 0x8001610C */
void SnapshotAndUpdateCameraState(void)
{
    Camera *camera = &g_cameraState;
    Player *player = &g_player;
    int amplitude;

    FICameraUpdate(); /* frame interpolation */
    camera->previousTarget = camera->target;
    camera->previousPosition = camera->position;
    camera->previousRotation.angles = camera->rotation.angles;
    switch (camera->modeData.bytes.mode) {
        case 0:
            UpdateOrbitCameraByMode(camera, player);
            break;
        case 1:
            UpdateSceneCamera();
            break;
        case 2:
            StepCameraTargetTracking(camera);
            break;
    }
    amplitude = camera->shake;
    if (amplitude != 0) {
        amplitude = abs(amplitude);
        if (amplitude > (camera->shakeStep < 0 ? -camera->shakeStep : camera->shakeStep)) {
            camera->shake = -camera->shake + camera->shakeStep;
            camera->shakeStep = -camera->shakeStep;
            return;
        }
        camera->shake = 0;
    }
}

#include "angles.h"
#include "camera.h"
#include "collision_shape.h"
#include "collision_state.h"
#include "dialogue_event.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_sphere_pairs.h"
#include "math_macros.h"
#include "player_data.h"
#include "player_functions.h"
#include "player_pitch.h"
#include "player_struct.h"
#include "player_targeting.h"
#include "player_views.h"
#include "player_weapon_aim_views.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "world_units.h"
#include <INLINE_C.H>

#define NEARBY_HIT_SPHERE_RANGE_SQUARED (3200 * 3200)
/* The projected screen point and the spots this function keeps, in fast memory. */
typedef struct HitScreenPoint {
    int16_t x, y;
} HitScreenPoint;
#define screenPoint (*(HitScreenPoint *)FAST_MEMORY(0x1F800120))
#define targetSpot (*(WeaponAimPoint *)FAST_MEMORY(0x1F800128))
#define nearestOnScreenSpot (*(WeaponAimPoint *)FAST_MEMORY(0x1F800130))
#define nearestInRangeSpot (*(WeaponAimPoint *)FAST_MEMORY(0x1F800138))
#define mostCenteredSpot (*(WeaponAimPoint *)FAST_MEMORY(0x1F800140))

/* 0x800CBFF8 */
int TryTargetWithActionButton(Player *player, int whileHeld)
{
    int motion;
    motion = ClassifyPlayerMotionFlags(player);
    if (motion < 0)
        goto fail;
    player->interactTarget = 0;
    if (motion != 0) {
    fail:
        return 0;
    }
    if (g_dialogueEvent.active != 0) {
        return 0;
    }
    if (whileHeld != 0) {
        if ((player->buttonsHeld & player->actionButton) == 0) {
            return 0;
        }
    } else {
        if ((player->buttonsPressed & player->actionButton) == 0) {
            return 0;
        }
    }
    return FindNearestTargetInFront(player, 0);
}

/* 0x800CBF78 */
uint32_t TryTargetWithSpecialButton(Player *player)
{
    int motion;

    motion = ClassifyPlayerMotionFlags(player);
    if (motion < 0)
        goto fail;
    player->interactTarget = 0;
    if (motion != 0) {
    fail:
        return 0;
    }
    if (g_dialogueEvent.active != 0) {
        return 0;
    }
    if ((player->buttonsHeld & player->specialWeaponButton) == 0 || player->currentSpecialWeapon != 0) {
        return 0;
    }
    return FindNearestTargetInFront(player, 1);
}

/* 0x800CC34C */
int IsTargetInLockOnArc(Player *seeker, EntityBody *target, short angle, int range)
{
    EntityPosition aimPoint;
    CollisionCylinder *targetBox;
    uint16_t heading;
    int heightDifference;
    short turn;
    short angleError;
    int distance;

    aimPoint.x.value = target->position.components.x.value + (target->extraCollisionShapes != 0 ? target->extraCollisionShapes : &g_emptyCollisionCylinder)->x * 65536;
    aimPoint.y.value = target->position.components.y.value + (target->extraCollisionShapes != 0 ? target->extraCollisionShapes : &g_emptyCollisionCylinder)->y * 65536;
    aimPoint.z.value = target->position.components.z.value + (target->extraCollisionShapes != 0 ? target->extraCollisionShapes : &g_emptyCollisionCylinder)->z * 65536;
    heading = GetHeadingTo(&aimPoint, &seeker->position.coordinates);
    if (target->extraCollisionShapeCount & 0x80) {
        turn = (uint32_t)(target->rotation.heading - heading + ANGLE_180) << 4;
        if (ABS(turn >> 4) > 512) {
            return 0;
        }
    }
    turn = (uint32_t)(angle - heading) << 4;
    angleError = ABS(turn >> 4);
    if (angleError >= ANGLE_45) {
        return 0;
    }
    distance = GetDistance3D(&aimPoint, &seeker->position.coordinates);
    heightDifference = aimPoint.y.parts.units - seeker->position.components.y.parts.units;
    targetBox = (target->extraCollisionShapes != 0 ? target->extraCollisionShapes : &g_emptyCollisionCylinder);
    if (distance < range + targetBox->radius && heightDifference > targetBox->minY &&
        heightDifference < targetBox->maxY) {
        return distance + (angleError >> 2);
    }
    return 0;
}

/* 0x800C82D4 */
void TrackPlayerLockOnTarget(Player *player)
{
    EntityPosition eye;
    EntityPosition target;
    /* One local holds the target index, then the turn limit, then the aim flags. */
    int value;
    int angleToTarget;
    int angle;
    int difference;
    int pitch;
    uint16_t screen[2];
    value = player->lockOnIndex;
    switch (GetEntityPool(value)) {
        case 0x20:
            player->lockOnTarget = (uint8_t *)&g_actors[value - ACTOR_FIRST_INDEX];
            break;
        case 0x40:
            player->lockOnTarget = (uint8_t *)&g_objects[value - OBJECT_FIRST_INDEX];
            break;
        case 0x60:
            player->lockOnTarget = (uint8_t *)&g_models[value - MODEL_FIRST_INDEX];
            break;
        case 0xa0:
            player->lockOnTarget = (uint8_t *)&g_units[value - UNIT_FIRST_INDEX];
            break;
        case 0xe0:
            player->lockOnTarget =
                *(uint8_t **)((uint8_t *)g_smallEntities + (value - SMALL_ENTITY_FIRST_INDEX) * sizeof(SmallEntity) +
                              offsetof(SmallEntity, spawn.owner));
            break;
        default:
            PLAYER_DATA(player)->lockOn.indices.word = 0;
            PLAYER_DATA(player)->lockOn.timers.halfword = 0;
            player->nearbyTarget = 0;
            player->lockOnTarget = 0;
            return;
    }
    player->nearbyTargetIndex = 0;
    player->nearbyTarget = 0;
    eye.x.value = player->position.components.x.value;
    eye.y.value = player->position.components.y.value - WORLD_UNITS(128);
    eye.z.value = player->position.components.z.value;
    target.x.value = player->lockOnAimPoint.x << 16;
    target.y.value = player->lockOnAimPoint.y << 16;
    target.z.value = player->lockOnAimPoint.z << 16;
    angleToTarget = (GetPitchTo(&eye, &target) - ANGLE_180) & ANGLE_MASK;
    if (angleToTarget >= ANGLE_180) {
        angleToTarget -= ANGLE_360;
    }
    angle = player->rotation.pitch & ANGLE_MASK;
    if (angle >= ANGLE_180) {
        angle -= ANGLE_360;
    }
    player->rotation.pitch = LimitAngleStepTo512(player, angleToTarget, angle, 64);
    if ((player->aimedAtTarget & PLAYER_PITCH_ON_TARGET) == 0 || (signed char)player->airborne != 0) {
        g_cameraState.lookPitch = LimitAngleStepTo512(player, angleToTarget, g_cameraState.lookPitch, 64);
    } else {
        TransformPlayerRenderVector(&player->lockOnAimPoint.x, screen);
        if (screen[1] < 16 || screen[1] > 192 || (player->buttonsPressed & player->lockOnButton)) {
            player->aimedAtTarget &= ~PLAYER_PITCH_ON_TARGET;
            g_cameraState.lookPitch = LimitAngleStepTo512(player, angleToTarget, g_cameraState.lookPitch, 64);
        }
    }
    pitch = player->rotation.pitch;
    if ((angleToTarget == pitch && angleToTarget == g_cameraState.lookPitch) ||
        ABS(player->rotation.pitch) == ANGLE_45) {
        player->aimedAtTarget |= PLAYER_PITCH_ON_TARGET;
    }
    angleToTarget = (GetHeadingTo(&eye, &target) - ANGLE_180) & ANGLE_MASK;
    if (angleToTarget >= ANGLE_180) {
        angleToTarget -= ANGLE_360;
    }
    angle = player->rotation.heading & ANGLE_MASK;
    if (angle >= ANGLE_180) {
        angle -= ANGLE_360;
    }
    difference = (angleToTarget - angle) & ANGLE_MASK;
    if (difference >= ANGLE_180) {
        difference -= ANGLE_360;
    }
    value = (signed char)player->airborne != 0 ? 64 : 128;
    if (difference != 0) {
        if (difference > 0) {
            if (difference > value) {
                angle += value;
            } else {
                angle = angleToTarget;
            }
        } else if (difference < -value) {
            angle -= value;
        } else {
            angle = angleToTarget;
        }
        player->rotation.heading = angle;
        if (angleToTarget == angle) {
            player->aimedAtTarget |= PLAYER_HEADING_ON_TARGET;
        } else {
            player->aimedAtTarget &= ~PLAYER_HEADING_ON_TARGET;
        }
    } else {
        player->aimedAtTarget |= PLAYER_HEADING_ON_TARGET;
    }
    if ((player->aimedAtTarget & (PLAYER_PITCH_ON_TARGET | PLAYER_HEADING_ON_TARGET)) ==
        (PLAYER_PITCH_ON_TARGET | PLAYER_HEADING_ON_TARGET)) {
        value = player->aimFlags;
        if ((value & 3) != 0 && !(value & PLAYER_AIM_SHOT_SENT)) {
            player->aimFlags |= PLAYER_AIM_SHOT_SENT;
            if (value & 1) {
                if (HasPlayerCounterReachedLimit(player) != 0) {
                    player->weaponFireFlags |= PLAYER_SPECIAL_FIRE_QUEUED;
                }
            } else {
                player->weaponFireFlags |= PLAYER_MAIN_FIRE_QUEUED;
            }
        }
    }
    if (player->lockOnSoundTimer >= 0 && --player->lockOnSoundTimer < 0) {
        PlaySoundAtPlayer(SOUND_LOCK_ON);
    }
}

/* 0x8004356C */
void UpdateLockOnTargets(uint32_t sphereCount, uint32_t mask)
{
    Player *player = &g_player;
    int targetCount;
    int dangerNearby;
    uint32_t nearestDistance;
    uint32_t onScreenDistance;
    uint32_t inRangeDistance;
    uint32_t centerDistance;
    int z;
    HitSphere *nearestOnScreen;
    HitSphere *nearestInRange;
    uint32_t centeredIndex;
    HitSphere *nearest;
    int counted;
    uint32_t previousIndex;
    int playerX;
    int playerZ;
    HitSphere *sphere;
    uint32_t distanceSquared;
    uint32_t sphereFlags;
    int danger;
    uint32_t offCenterSquared;
    int dx;
    int dz;
    int offsetX;
    int offsetY;
    HitRecord *hit;

    playerX = player->position.components.x.parts.units;
    playerZ = player->position.components.z.parts.units;
    sphere = g_hitSpheres;
    nearestDistance = 0xffffffff;
    centerDistance = 0xffffffff;
    inRangeDistance = 0xffffffff;
    onScreenDistance = 0xffffffff;
    centeredIndex = 0;
    dangerNearby = 0;
    nearest = 0;
    nearestInRange = 0;
    nearestOnScreen = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    previousIndex = player->previousLockOnIndex;
    targetCount = 0;
    if (player->lockOnTarget == 0) {
        while (sphereCount-- > 0) {
            danger = 0;
            sphereFlags = sphere->id;
            counted = 0;
            if ((sphere->shape & HIT_CAPSULE) == 0) {
                targetSpot = *(WeaponAimPoint *)sphere;
            } else {
                targetSpot.x = (sphere[0].x + sphere[1].x) >> 1;
                targetSpot.y = (sphere[0].y + sphere[1].y) >> 1;
                targetSpot.z = (sphere[0].z + sphere[1].z) >> 1;
                sphere++;
                sphereCount--;
            }
            if (g_hitClassCollisions[(mask >> 21) & (sphereFlags >> 21)] & 0x40) {
                dx = targetSpot.x - playerX;
                dz = targetSpot.z - playerZ;
                dx *= dx;
                dz *= dz;
                distanceSquared = dx + dz;
                if (distanceSquared < nearestDistance) {
                    nearestDistance = distanceSquared;
                    nearest = sphere;
                }
                if (distanceSquared < NEARBY_HIT_SPHERE_RANGE_SQUARED &&
                    (sphere->attack & HIT_NO_DANGER_WARNING) == 0) {
                    danger = 1;
                }
                if ((sphereFlags & HIT_NO_LOCK_ON) == 0) {
                    if (distanceSquared < 13312 * 13312) {
                        gte_ldv0(&targetSpot);
                        gte_rtps();
                        gte_stsxy(&screenPoint);
                        gte_stflg(&z);
                        if (z >= 0 && (uint16_t)screenPoint.x < 320) {
                            if (distanceSquared < onScreenDistance) {
                                targetCount++;
                                counted = 1;
                                if (previousIndex != sphereFlags >> 24) {
                                    onScreenDistance = distanceSquared;
                                    nearestOnScreen = sphere;
                                    nearestOnScreenSpot = targetSpot;
                                    player->lockOnSoundTimer = 8;
                                }
                            }
                            offsetX = screenPoint.x - 160;
                            offsetY = screenPoint.y - 60;
                            offsetX *= offsetX;
                            offsetY *= offsetY;
                            offCenterSquared = offsetX + offsetY;
                            if (offCenterSquared < centerDistance) {
                                centerDistance = offCenterSquared;
                                centeredIndex = sphereFlags >> 24;
                                mostCenteredSpot = targetSpot;
                            }
                            danger = 0;
                        }
                        if (distanceSquared < NEARBY_HIT_SPHERE_RANGE_SQUARED && distanceSquared < inRangeDistance) {
                            if (counted == 0)
                                targetCount++;
                            if (previousIndex != sphereFlags >> 24) {
                                inRangeDistance = distanceSquared;
                                nearestInRange = sphere;
                                nearestInRangeSpot = targetSpot;
                                player->lockOnSoundTimer = 8;
                            }
                        }
                    }
                } else {
                    gte_ldv0(&targetSpot);
                    gte_rtps();
                    gte_stsxy(&screenPoint);
                    gte_stflg(&z);
                    if (z >= 0 && (uint16_t)screenPoint.x < 320)
                        danger = 0;
                }
            }
            dangerNearby |= danger;
            sphere++;
        }
        if (targetCount < 2)
            player->lastLockOnTarget = 0;
    } else {
        while (sphereCount-- > 0) {
            danger = 0;
            sphereFlags = sphere->id;
            if ((sphere->shape & HIT_CAPSULE) == 0) {
                targetSpot = *(WeaponAimPoint *)sphere;
            } else {
                targetSpot.x = (sphere[0].x + sphere[1].x) >> 1;
                targetSpot.y = (sphere[0].y + sphere[1].y) >> 1;
                targetSpot.z = (sphere[0].z + sphere[1].z) >> 1;
                sphere++;
                sphereCount--;
            }
            if (g_hitClassCollisions[(mask >> 21) & (sphereFlags >> 21)] & 0x40) {
                dx = targetSpot.x - playerX;
                dz = targetSpot.z - playerZ;
                dx *= dx;
                dz *= dz;
                distanceSquared = dx + dz;
                if (distanceSquared < nearestDistance) {
                    nearestDistance = distanceSquared;
                    nearest = sphere;
                }
                if (distanceSquared < NEARBY_HIT_SPHERE_RANGE_SQUARED &&
                    (sphere->attack & HIT_NO_DANGER_WARNING) == 0) {
                    danger = 1;
                }
                if ((sphereFlags & HIT_NO_LOCK_ON) == 0) {
                    gte_ldv0(&targetSpot);
                    gte_rtps();
                    gte_stsxy(&screenPoint);
                    if (sphereFlags >> 24 == player->lockOnIndex) {
                        hit = (HitRecord *)((uintptr_t)HitRecordAt(sphere->id & 0x7ffff));
                        hit->flags |= HIT_LOCKED_ON;
                        if ((uint16_t)screenPoint.x < 320 && (uint16_t)screenPoint.y < 240 &&
                            distanceSquared < onScreenDistance) {
                            onScreenDistance = distanceSquared;
                            nearestOnScreen = sphere;
                            nearestOnScreenSpot = targetSpot;
                        }
                        if (distanceSquared < inRangeDistance) {
                            inRangeDistance = distanceSquared;
                            nearestInRange = sphere;
                            nearestInRangeSpot = targetSpot;
                        }
                    }
                    if ((uint16_t)screenPoint.x < 320 && (uint16_t)screenPoint.y < 240) {
                        offsetX = screenPoint.x - 160;
                        offsetY = screenPoint.y - 60;
                        offsetX *= offsetX;
                        offsetY *= offsetY;
                        offCenterSquared = offsetX + offsetY;
                        if (offCenterSquared < centerDistance) {
                            centeredIndex = sphereFlags >> 24;
                            centerDistance = offCenterSquared;
                            mostCenteredSpot = targetSpot;
                        }
                        danger = 0;
                    }
                } else {
                    gte_ldv0(&targetSpot);
                    gte_rtps();
                    gte_stsxy(&screenPoint);
                    if ((uint16_t)screenPoint.x < 320 && (uint16_t)screenPoint.y < 240)
                        danger = 0;
                }
            }
            dangerNearby |= danger;
            sphere++;
        }
    }
    if (nearestOnScreen != 0) {
        player->lockOnIndex = nearestOnScreen->id >> 24;
        PLAYER_AIM_DATA(player)->targeting.lockOnAimPoint = nearestOnScreenSpot;
    } else if (nearestInRange != 0) {
        player->lockOnIndex = nearestInRange->id >> 24;
        PLAYER_AIM_DATA(player)->targeting.lockOnAimPoint = nearestInRangeSpot;
    } else {
        player->lockOnTarget = 0;
        *(uint32_t *)&player->lockOnIndex = 0;
    }
    if (player->lockOnTarget != 0) {
        player->lastLockOnTarget = player->lockOnTarget;
        *(uint16_t *)&player->previousLockOnIndex = *(uint16_t *)&player->lockOnIndex;
    }
    player->nearbyTargetIndex = centeredIndex;
    PLAYER_AIM_DATA(player)->targeting.nearbyAimPoint = mostCenteredSpot;
    if (nearest != 0) {
        hit = (HitRecord *)((uintptr_t)HitRecordAt(nearest->id & 0x7ffff));
        hit->flags |= HIT_NEAREST_TARGET;
    }
    if (dangerNearby == 0) {
        g_dangerWarning = 0;
    } else if (g_dangerWarning == 0) {
        g_dangerWarning = 1;
    }
}

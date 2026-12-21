#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "dialogue_event.h"
#include "angles.h"
#include "collision_shape.h"
#include "math_macros.h"
#include "player_targeting.h"
#include "camera.h"
#include "entity.h"
#include "flag_names.h"
#include "game_macros.h"
#include "player_data.h"
#include "player_functions.h"
#include "player_pitch.h"
#include "player_views.h"
#include "world_units.h"
#include "sound_names.h"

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

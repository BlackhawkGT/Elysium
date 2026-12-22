#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_functions.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_animation_weapon_tables.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libc.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "yosyonke_gallery.h"

/* 0x800CCF64 */
uint32_t ApplyPlayerPitchSpeed(Player *player, int acceleration, int maxSpeed, int direction)
{
    short pitchSpeed;
    uint32_t pastLimit;
    pastLimit = 0;
    player->levelPitch = 0;
    if (direction > 0) {
        pitchSpeed = player->pitchSpeed;
        if (pitchSpeed < 0) {
            player->pitchSpeed = 0;
        } else {
            player->pitchSpeed = pitchSpeed + acceleration;
            if ((short)(pitchSpeed + acceleration) > maxSpeed) {
                player->pitchSpeed = (short)maxSpeed;
            }
            player->rotation.pitch += player->pitchSpeed;
            if (player->rotation.pitch > ANGLE_45) {
                player->rotation.pitch = ANGLE_45;
            }
            if (player->rotation.pitch > g_playerLookPitch) {
                pastLimit = 1;
            }
        }
    } else {
        pitchSpeed = player->pitchSpeed;
        if (pitchSpeed > 0) {
            player->pitchSpeed = 0;
        } else {
            player->pitchSpeed = pitchSpeed - acceleration;
            if ((short)(pitchSpeed - acceleration) < -maxSpeed) {
                player->pitchSpeed = -(short)maxSpeed;
            }
            player->rotation.pitch += player->pitchSpeed;
            if (player->rotation.pitch < -ANGLE_45) {
                player->rotation.pitch = -ANGLE_45;
            }
            if (player->rotation.pitch < g_playerLookPitch) {
                pastLimit = 1;
            }
        }
    }
    return pastLimit;
}

/* 0x800CD55C */
void EnablePlayerDampening(Player *player)
{
    if (g_eventScene.flags == 0 && player->shoes != 4) {
        player->slipping = 1;
    }
}

/* 0x800CD320 */
void ClampTurnOffsetTo400(Player *player)
{
    short limit;
    short turn;
    if ((signed char)player->turnQuarter == 2) {
        return;
    }
    limit = (short)((uint32_t)player->rotationOffset.heading << 4) >> 4;
    turn = ((short)((uint32_t)player->upperBodyTurnTarget << 4) >> 4) + limit;
    if (turn > 0) {
        if (turn > 1024) {
            turn = 1024;
            player->upperBodyTurnTarget = 0;
        } else if (turn > limit) {
            turn = limit;
        }
    } else {
        if (turn < -1024) {
            turn = -1024;
            player->upperBodyTurnTarget = 0;
        } else if (turn < limit) {
            turn = limit;
        }
    }
    if (player->secondaryAnimationParts != 0) {
        turn = turn >> 1;
    }
    player->upperBodyTurnTarget += turn;
}

/* 0x800CD6D4 */
void DampenPlayerVelocity(Player *player, int amount)
{
    if ((signed char)player->slipping != 0) {
        ReduceTowardZero((short *)&player->velocity, amount);
        ReduceTowardZero(&player->velocity.z, amount);
        ReduceTowardZero((short *)&player->addedVelocity, amount);
        ReduceTowardZero(&player->addedVelocity.z, amount);
    }
}

/* 0x800CD3C0 */
void EasePlayerLeanAndTwist(Player *player)
{
    uint8_t secondaryParts;
    short leanNow;
    short leanTarget;
    short twistTarget;
    short twistNow;
    if (player->noLean != 0) {
        player->upperBodyTurn = 0;
        player->bodyTurn = 0;
        return;
    }
    leanNow = (short)((uint32_t)player->upperBodyTurn << 4) >> 4;
    leanTarget = (short)((uint32_t)player->upperBodyTurnTarget << 4) >> 4;
    secondaryParts = player->secondaryAnimationParts;
    if (secondaryParts == 0 && (signed char)player->airborne != 0) {
        leanTarget = leanTarget * 3 / 4;
    }
    if (leanNow - leanTarget >= 0 ? leanNow - leanTarget < 256 : leanTarget - leanNow < 256) {
        player->upperBodyTurn = leanTarget;
    } else {
        if (leanNow > leanTarget) {
            player->upperBodyTurn -= 256;
        } else {
            player->upperBodyTurn += 256;
        }
    }
    if (player->secondaryAnimationParts != 0 && (signed char)player->turnQuarter != 2) {
        twistTarget = ((short)((uint32_t)player->rotationOffset.heading << 4) >> 4) - player->upperBodyTurn;
    } else {
        twistTarget = 0;
    }
    twistNow = (short)((uint32_t)player->bodyTurn << 4) >> 4;
    if (twistNow - twistTarget >= 0 ? twistNow - twistTarget < 128 : twistTarget - twistNow < 128) {
        player->bodyTurn = twistTarget;
    } else {
        if (twistNow > twistTarget) {
            player->bodyTurn -= 128;
        } else {
            player->bodyTurn += 128;
        }
    }
    player->bodyTurnTarget = twistTarget;
}

/* 0x800CD1AC */
uint32_t AcceleratePlayerTurn(Player *player, int acceleration, int maxSpeed, int direction)
{
    short turnSpeed;
    int motion;
    uint32_t side;
    if (direction > 0) {
        side = 1;
        if (player->turnSpeed < 0) {
            player->turnSpeed = 0;
        } else {
            turnSpeed = player->turnSpeed + acceleration;
            player->turnSpeed = turnSpeed;
            if (turnSpeed > maxSpeed) {
                player->turnSpeed = (short)maxSpeed;
            }
            player->turnAcceleration = acceleration;
        }
    } else {
        side = 2;
        if (player->turnSpeed > 0) {
            player->turnSpeed = 0;
        } else {
            turnSpeed = player->turnSpeed - acceleration;
            player->turnSpeed = turnSpeed;
            if ((int)turnSpeed < -maxSpeed) {
                player->turnSpeed = -(short)maxSpeed;
            }
            player->turnAcceleration = -acceleration;
        }
    }
    player->rotation.heading = player->rotation.heading + player->turnSpeed & ANGLE_MASK;
    motion = ClassifyPlayerMotionFlags(player);
    if (motion != 0) {
        player->upperBodyTurnTarget = 0;
    } else {
        player->upperBodyTurnTarget = player->turnSpeed * 4;
    }
    return side;
}

/* 0x800CCC54 */
void SetEntityAnimation(Player *entity, uint8_t animation, short frame, char restart)
{
    if (restart != 0) {
        entity->previousAnimation = ANIMATION_NONE;
    } else if (animation == entity->previousAnimation) {
        return;
    }
    switch (animation) {
        case 2:
            if (entity->previousAnimation == 1) {
                frame = (short)((uint16_t)entity->animationPose << 8);
                frame = (frame >> 7) + 4;
                if (frame > 31) {
                    frame -= 32;
                }
            }
            break;
        case 1:
            if (entity->previousAnimation == 2) {
                frame = (signed char)entity->animationPose - 4;
                if (frame < 0) {
                    frame += 32;
                }
                frame >>= 1;
            }
            break;
    }
    entity->animation = animation;
    entity->animationPose = (uint8_t)frame;
}

/* 0x800CD290 */
uint32_t LimitAngleStepTo512(Player *player, uint32_t target, uint32_t current, int step)
{
    int32_t targetAngle;
    int32_t currentAngle;
    targetAngle = target & ANGLE_MASK;
    if (targetAngle >= ANGLE_180) {
        targetAngle -= ANGLE_360;
    }
    currentAngle = current & ANGLE_MASK;
    if (currentAngle >= ANGLE_180) {
        currentAngle -= ANGLE_360;
    }
    if (targetAngle > currentAngle) {
        currentAngle += step;
        if (targetAngle > ANGLE_45 && currentAngle > ANGLE_45) {
            targetAngle = ANGLE_45;
        } else if (targetAngle > currentAngle) {
            targetAngle = currentAngle;
        }
    } else {
        currentAngle -= step;
        if (targetAngle < -ANGLE_45 && currentAngle < -ANGLE_45) {
            targetAngle = -ANGLE_45;
        } else if (targetAngle < currentAngle) {
            targetAngle = currentAngle;
        }
    }
    return targetAngle;
}

/* 0x800CCEF0 */
uint32_t PitchPlayerWithStick(Player *player, int acceleration, int maxSpeed)
{
    int stickY;
    stickY = -(int)(signed char)player->stick[1];
    if (stickY < 0 ? -stickY >= 56 : stickY >= 56) {
        if (*(signed char *)&g_invertLookSetting != 0) {
            stickY = -stickY;
        }
        return ApplyPlayerPitchSpeed(player, acceleration, maxSpeed, stickY);
    }
    player->pitchSpeed = 0;
    return 0;
}

/* 0x800CCE7C */
uint32_t TurnPlayerWithStick(Player *player, int fullAcceleration, int maxSpeed, int softness)
{
    int tilt;
    tilt = abs(player->stick[0]);
    if (tilt != 127) {
        tilt -= 56;
        if (tilt >= 0) {
            fullAcceleration = (tilt * tilt >> (softness + 6)) + 1;
            if (fullAcceleration > maxSpeed) {
                fullAcceleration = maxSpeed;
            }
        } else {
            fullAcceleration = 0;
        }
        maxSpeed = fullAcceleration;
    }
    return SteerPlayerWithStick(player, fullAcceleration, maxSpeed);
}

/* 0x800CD858 */
uint32_t CheckPlayerFellBelowHeight(Player *player, int height)
{
    int hasFlameBarrier;

    if ((player->position.components.y.parts.units < GetEntityFloorHeight((EntityBody *)player)
             ? player->position.components.y.parts.units
             : GetEntityFloorHeight((EntityBody *)player)) > height &&
        ((signed char)player->airborne == 0 || (signed char)player->wasAirborne == 0) && g_eventSceneFlags == 0) {
        hasFlameBarrier = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FLAME_BARRIER);
        if (hasFlameBarrier == 0) {
            player->status |= PLAYER_BURNING | PLAYER_ON_HOT_FLOOR;
            player->statusTimers[1] = 512;
        } else {
            player->status |= PLAYER_ON_HOT_FLOOR;
        }
        if (player->shoes != 3) {
            player->maxSinkDepth = 64;
        }
        return 1;
    }
    return 0;
}

/* 0x800CCAA0 */
void AdvancePlayerMotionSequence(Player *player)
{
    FaceSequenceStep *step;
    signed char count;
    uint8_t extraFrames;
    if (g_eventScene.flags == 0) {
        step = player->eyeSequence.current;
        if (step->next != -1) {
            count = player->eyeSequence.timer + 1;
            player->eyeSequence.timer = count;
            if (player->eyeSequence.length < count) {
                if (step->next < 0) {
                    player->eyeSequence.current = player->eyeSequence.start + (step->next & 0x7f);
                } else {
                    player->eyeSequence.current++;
                }
                extraFrames = player->eyeSequence.current->randomFrames & NEXT_RANDOM2();
                player->eyeSequence.length = player->eyeSequence.current->duration + extraFrames;
                player->eyeSequence.timer = 0;
            }
        }
        player->eyeFrame = player->eyeSequence.current->frame;
        step = player->mouthSequence.current;
        if (step->next != -1) {
            count = player->mouthSequence.timer + 1;
            player->mouthSequence.timer = count;
            if (player->mouthSequence.length < count) {
                if (step->next < 0) {
                    player->mouthSequence.current = player->mouthSequence.start + (step->next & 0x7f);
                } else {
                    player->mouthSequence.current++;
                }
                extraFrames = player->mouthSequence.current->randomFrames & NEXT_RANDOM2();
                player->mouthSequence.length = player->mouthSequence.current->duration + extraFrames;
                player->mouthSequence.timer = 0;
            }
        }
        player->mouthFrame = player->mouthSequence.current->frame;
    }
}

/* 0x800CD58C */
void RotatePlayerVelocity(Player *player, int heading, uint8_t withVelocity)
{
    int angle;
    int x;
    int z;
    int angleIndex;
    if ((signed char)player->slipping != 0) {
        angle = heading - player->rotationOffset.heading;
        if ((withVelocity & 1) != 0) {
            x = player->velocity.x;
            z = player->velocity.z;
            angleIndex = angle & ANGLE_MASK;
            player->velocity.x = (x * (rcossin_tbl + 1)[angleIndex * 2] + z * rcossin_tbl[angleIndex * 2]) >> 12;
            player->velocity.z = (x * rcossin_tbl[angleIndex * 2] + z * (rcossin_tbl + 1)[angleIndex * 2]) >> 12;
            player->velocity.y = 0;
        }
        x = player->addedVelocity.x;
        z = player->addedVelocity.z;
        angleIndex = angle & ANGLE_MASK;
        player->addedVelocity.x = (x * (rcossin_tbl + 1)[angleIndex * 2] + z * rcossin_tbl[angleIndex * 2]) >> 12;
        player->addedVelocity.z = (x * rcossin_tbl[angleIndex * 2] + z * (rcossin_tbl + 1)[angleIndex * 2]) >> 12;
        player->addedVelocity.y = 0;
        return;
    }
    if ((withVelocity & 1) != 0) {
        *(uint32_t *)&player->velocity = 0;
        *(uint32_t *)&player->velocity.z = 0;
    }
    *(uint32_t *)&player->addedVelocity = 0;
    *(uint32_t *)&player->addedVelocity.z = 0;
}

/* 0x800CCD18 */
void SetPlayerMotionSequences(Player *player, uint8_t firstSequence, uint8_t secondSequence)
{
    uint8_t extraFrames;
    if (player->eyeSequence.number != firstSequence) {
        player->eyeSequence.number = firstSequence;
        player->eyeSequence.start = player->eyeSequence.current = *(g_playerEyeSequences + firstSequence);
        extraFrames = player->eyeSequence.current->randomFrames & NEXT_RANDOM2();
        player->eyeSequence.length = player->eyeSequence.current->duration + extraFrames;
        player->eyeSequence.timer = 0;
    }
    if (player->mouthSequence.number != secondSequence) {
        player->mouthSequence.number = secondSequence;
        player->mouthSequence.start = player->mouthSequence.current = *(g_playerMouthSequences + secondSequence);
        extraFrames = player->mouthSequence.current->randomFrames & NEXT_RANDOM2();
        player->mouthSequence.length = player->mouthSequence.current->duration + extraFrames;
        player->mouthSequence.timer = 0;
    }
}

/* 0x800CD78C */
uint32_t CheckPlayerFellBelowHeightAndFreeze(Player *self, int height)
{
    if (((self->position.components.y.parts.units < GetEntityFloorHeight((EntityBody *)self))
             ? self->position.components.y.parts.units
             : GetEntityFloorHeight((EntityBody *)self)) > height &&
        (((signed char)self->airborne == 0 || (signed char)self->wasAirborne == 0) && g_eventSceneFlags == 0)) {
        self->status |= PLAYER_FREEZING | PLAYER_ON_FREEZING_FLOOR;
        self->statusTimers[0] = 512;
        return 1;
    }
    return 0;
}

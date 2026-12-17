#include "frame_counter.h"
#include "ps1_libgte.h"
#include "angles.h"
#include "audio_functions.h"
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
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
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
#include "sound_names.h"
#include "player_turn.h"

/* 0x800C6F64 */
void GetPlayerActionButtons(Player *player, int mode)
{
    switch (mode) {
        case 0:
            mode = 48;
            break;
        case 1:
            mode = 576;
            break;
        case 2:
            if ((player->liftJumpBoost & 1) != 0 && (player->carryFlags & 3) != 0 &&
                (player->buttonsHeld & player->jumpButton) != 0) {
                mode = 3;
                break;
            }
            mode = 48;
            break;
        default:
            mode = 0;
    }
    if ((signed char)player->underwater != 0) {
        mode >>= 1;
    }
    if (player->drag != 0) {
        mode = mode * (player->drag + 16) >> 4;
    }
    player->velocity.y += (short)mode;
}

/* 0x800C5BB4 */
void PlayerAction03(Player *player)
{
    int result;
    switch (player->actionStep) {
        case 0:
            player->skating = 1;
            player->skateButtonFrames++;
            player->weaponFireFlags |= PLAYER_FIRE_UPPER_BODY_ONLY;
            player->unusedSkateByte = 0;
            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
            player->lockOnBlocked = 1;
            SetEntityAnimation(player, 0x30, 0, 0);
            player->actionStep++;
            return;
        case 1:
            if ((signed char)player->animationPose == 12) {
                player->actionStep++;
                return;
            }
            break;
        case 2:
            player->velocity.z = -640;
            if (player->drag > 0) {
                player->velocity.z -= (short)(player->velocity.z * (int)player->drag >> 6);
            }
            if ((signed char)player->animationStatus == -1) {
                SetEntityAnimation(player, 0x31, 0, 0);
                result = StartLoopingSoundAtPlayer(SOUND_JET_SKATES, 0);
                player->skateSound = (char)result;
                player->actionStep += 2;
                return;
            }
            break;
        case 3:
            result = StartLoopingSoundAtPlayer(SOUND_JET_SKATES, 0);
            player->skateSound = (char)result;
            player->actionStep++;
        case 4:
            result = AdjustPlayerRunSpeedByPad(player);
            switch (result) {
                case 0:
                    if ((signed char)player->animationStatus == -1) {
                        SetEntityAnimation(player, 0x31, 0, 0);
                    }
                    break;
                case 1:
                    SetEntityAnimation(player, 0x35, 0, 0);
                    player->actionStep++;
                    break;
                case 2:
                    SetEntityAnimation(player, 0x37, 0, 0);
                    player->actionStep += 2;
                    break;
            }
            MoveLoopingSoundToPlayer(player->skateSound, -player->velocity.z - 640 >> 4);
            if ((g_frameCounter & 1) == 0 && (signed char)player->underwater != 0) {
                SpawnTwoUnderwaterBubbles(player);
                return;
            }
            break;
        case 5:
            result = AdjustPlayerRunSpeedByPad(player);
            switch (result) {
                case 0:
                    SetEntityAnimation(player, 0x36, 0, 0);
                    player->actionStep--;
                    break;
                case 1:
                    if ((signed char)player->animationStatus == -1) {
                        SetEntityAnimation(player, 0x33, 0, 0);
                    }
                    break;
                case 2:
                    SetEntityAnimation(player, 0x39, 0, 0);
                    player->actionStep++;
                    break;
            }
            PlaySoundAtPlayer(SOUND_JET_SKATES_TURN);
            MoveLoopingSoundToPlayer(player->skateSound, -player->velocity.z - 640 >> 4);
            if ((g_frameCounter & 1) == 0 && (signed char)player->underwater != 0) {
                SpawnTwoUnderwaterBubbles(player);
                return;
            }
            break;
        case 6:
            result = AdjustPlayerRunSpeedByPad(player);
            switch (result) {
                case 0:
                    SetEntityAnimation(player, 0x38, 0, 0);
                    player->actionStep -= 2;
                    break;
                case 1:
                    SetEntityAnimation(player, 0x3a, 0, 0);
                    player->actionStep--;
                    break;
                case 2:
                    if ((signed char)player->animationStatus == -1) {
                        SetEntityAnimation(player, 0x34, 0, 0);
                    }
                    break;
            }
            PlaySoundAtPlayer(SOUND_JET_SKATES_TURN);
            MoveLoopingSoundToPlayer(player->skateSound, -player->velocity.z - 640 >> 4);
            if ((g_frameCounter & 1) == 0 && (signed char)player->underwater != 0) {
                SpawnTwoUnderwaterBubbles(player);
                return;
            }
            break;
        case 7:
            SetEntityAnimation(player, 0x32, 0, 0);
            TurnPlayerWithStick(player, 32, 32, 1);
            StopSoundVoiceRange(player->skateSound);
            PlaySoundAtPlayer(SOUND_JET_SKATES_STOP);
            player->actionStep++;
            return;
        case 8: {
            short deceleration;
            if ((signed char)player->slipping != 0)
                deceleration = 8;
            else
                deceleration = 40;
            player->velocity.z += deceleration;
        }
            if (player->velocity.z > 0) {
                player->velocity.z = 0;
            }
            TurnPlayerWithStick(player, 32, 32, 1);
            if ((signed char)player->underwater == 0) {
                SpawnPlayerFootDust(player);
            } else if (player->velocity.z < -320) {
                SpawnTwoUnderwaterBubbles(player);
            }
            if ((signed char)player->animationStatus == -1) {
                RotatePlayerVelocity(player, 0, 1);
                player->lockOnBlocked = 0;
                PLAYER_DATA(player)->skating.state.halfword = 0;
                player->action = 0;
                PLAYER_START_ACTION_STEP(player, 0);
            }
    }
}

/* 0x800C58F4 */
void TurnPlayerTowardStickDirection(Player *player)
{
    short turnAngle;
    short stickAngle;
    short current;
    short difference;
    int wraps;
    short turnNow;
    short bodyTwist;
    stickAngle = ratan2(-(signed char)player->stick[2], -(signed char)player->stick[3]) & ANGLE_MASK;
    turnAngle = player->rotationOffset.heading;
    current = turnAngle & ANGLE_MASK;
    difference = (current - stickAngle < 0 ? stickAngle - current : current - stickAngle) & ANGLE_MASK;
    wraps = difference > ANGLE_180;
    if (wraps) {
        difference = ANGLE_360 - difference;
    }
    if (difference > 256) {
        if (wraps) {
            if (stickAngle > current) {
                player->rotationOffset.heading -= 256;
            } else {
                player->rotationOffset.heading += 256;
            }
        } else {
            if (stickAngle < current) {
                player->rotationOffset.heading -= 256;
            } else {
                player->rotationOffset.heading += 256;
            }
        }
    } else {
        player->rotationOffset.heading = stickAngle;
    }
    bodyTwist = (uint16_t)player->upperBodyTurn + (uint16_t)player->bodyTurn;
    turnNow = (short)((uint16_t)player->rotationOffset.heading * 16) >> 4;
    bodyTwist = (short)((uint16_t)bodyTwist * 16) >> 4;
    if ((signed char)player->turnQuarter == 2 ||
        ((turnNow - bodyTwist < 0 ? bodyTwist - turnNow : turnNow - bodyTwist) & ANGLE_MASK) > 512) {
        ClearPlayerActionFlags(player);
    } else if ((player->weaponFireFlags & PLAYER_CAN_FIRE) == 0) {
        UpdateWeaponEnergyFlags(player);
    }
}

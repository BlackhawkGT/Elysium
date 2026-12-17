#include "ps1_libc.h"
#include "player_pitch.h"
#include "camera.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"

/* 0x800C8074 */
void PlayerAction13(Player *player)
{
    int stickY;
    int stickX;
    int turnSpeed;
    if ((player->buttonsHeld & player->lockOnButton) != 0 && player->lockOnTarget != 0) {
        if ((player->weaponFireFlags &
             (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) == 0 &&
            (player->carryFlags & PLAYER_THROWING) == 0) {
            SetEntityAnimation(player, 0, 0, 0);
            player->upperBodyTurnTarget = 0;
        }
        return;
    }
    stickY = abs(player->stick[1]);
    stickX = abs(player->stick[0]);
    if ((stickY != 0 && stickY != 127) || (stickX != 0 && stickX != 127)) {
        stickY -= 56;
        stickY = (stickY * stickY >> 7) + 1;
        if (stickY > 64) {
            stickY = 64;
        }
        if (PitchPlayerWithStick(player, stickY, stickY) != 0) {
            Camera *camera = &g_cameraState;
            camera->lookPitch = LimitAngleStepTo512(player, player->rotation.pitch, camera->lookPitch, stickY);
        }
        stickX -= 56;
        turnSpeed = (stickX * stickX >> 6) + 1;
        if (turnSpeed > 96)
            turnSpeed = 96;
        stickY = turnSpeed;
    } else {
        if (PitchPlayerWithStick(player, 4, 64) != 0) {
            Camera *camera = &g_cameraState;
            camera->lookPitch = LimitAngleStepTo512(player, player->rotation.pitch, camera->lookPitch, 64);
        }
        turnSpeed = 4;
        stickY = 96;
    }
    if ((player->weaponFireFlags &
         (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) != 0 ||
        (player->carryFlags & PLAYER_THROWING) != 0) {
        if (ShouldStopTurningWhileFiring(player) == 0) {
            SteerPlayerWithStickAndAnimate(player, turnSpeed, stickY, 0);
        } else {
            player->turnSpeed = 0;
        }
    } else {
        SteerPlayerWithStickAndAnimate(player, turnSpeed, stickY, 1);
    }
    if ((player->weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_SPECIAL_REFIRE)) == 0) {
        *(int *)&player->velocity = 0;
        player->velocity.z = 0;
        *(int *)&player->addedVelocity = 0;
        player->addedVelocity.z = 0;
    }
    if ((*(signed char *)&player->animationEvents & PLAYER_CUE_FOOTSTEP) != 0) {
        if (*(signed char *)&player->underwater != 0) {
            SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
        }
        PlaySoundAtPlayer(SOUND_PLAYER_STEP);
    }
}

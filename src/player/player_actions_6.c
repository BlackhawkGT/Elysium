#include "math_macros.h"
#include "angles.h"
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
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "player_data.h"
#include "sound_names.h"
void TurnPlayerTowardStickDirection();
void UpdatePlayerForwardSpeedAndTurn();


/* 0x800C5578 */
void PlayerAction02(Player *player)
{
    switch (player->actionStep) {
        case 0:
            SetEntityAnimation(player,
                               g_playerTurnAnimations[PLAYER_DATA(player)->turn.turnQuarter]
                                                     [PLAYER_DATA(player)->turn.previousTurnQuarter],
                               0, 1);
            UpdatePlayerForwardSpeedAndTurn(player, 1);
            if ((player->slipping | player->underwater) != 0) {
                UpdatePlayerForwardSpeedAndTurn(player, 0);
            }
            if (PLAYER_DATA(player)->turn.turnQuarter != PLAYER_DATA(player)->turn.previousTurnQuarter) {
                ClearPlayerActionFlags(player);
            }
            if (PLAYER_DATA(player)->turn.turnQuarter == 0 &&
                (player->weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN)) != 0) {
                if ((player->weaponFireFlags & PLAYER_FIRING_MAIN) != 0) {
                    SetSecondaryAnimationSequence(player, player->weaponFireFlags & 3, ChoosePlayerMotion112(player),
                                                  (signed char)player->secondaryPose);
                } else {
                    SetSecondaryAnimationSequence(player, player->weaponFireFlags & 3, ChoosePlayerMotion96(player),
                                                  (signed char)player->secondaryPose);
                }
            }
            player->rotationOffset.heading = PLAYER_DATA(player)->turn.turnQuarter * ANGLE_90;
            PLAYER_DATA(player)->turn.previousTurnQuarter = 0;
            player->weaponFireFlags |= PLAYER_FIRE_UPPER_BODY_ONLY;
            player->actionStep += 2;
            break;
        case 1:
            if ((signed char)player->animationPose == 1) {
                player->actionStep++;
            }
            break;
        case 2:
            TurnPlayerTowardStickDirection(player);
        case 3:
            if ((signed char)player->animationStatus == -1) {
                if (PLAYER_DATA(player)->turn.turnQuarter != 1) {
                    SetEntityAnimation(player, 1, 0, 0);
                } else {
                    SetEntityAnimation(player, 1, 9, 0);
                }
                player->lockOnBlocked = 0;
                UpdateWeaponEnergyFlags(player);
                player->actionStep += 2;
            }
            UpdatePlayerForwardSpeedAndTurn(player, 0);
            break;
        case 4:
            if ((signed char)player->animationPose == 5) {
                player->actionStep++;
            }
        case 5:
            TurnPlayerTowardStickDirection(player);
            UpdatePlayerForwardSpeedAndTurn(player, 0);
            if ((*(signed char *)&player->animationEvents & PLAYER_CUE_FOOTSTEP) != 0) {
                if ((signed char)player->underwater != 0) {
                    SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
                }
                PlaySoundAtPlayer(SOUND_PLAYER_RUNNING_STEP);
            }
            break;
        case 6:
            switch (PLAYER_DATA(player)->turn.turnQuarter) {
                case 1:
                    ClearPlayerActionFlags(player);
                    SetEntityAnimation(player, 0xd, 0, 0);
                    break;
                case 2:
                    ClearPlayerActionFlags(player);
                    SetEntityAnimation(player, 0xf, 0, 0);
                    break;
                case 3:
                    ClearPlayerActionFlags(player);
                    SetEntityAnimation(player, 0xb, 0, 0);
                    break;
            }
            if ((signed char)player->slipping == 0) {
                player->velocity.z = 0;
            }
            player->upperBodyTurnTarget = 0;
            player->acceleration.x = 48;
            player->actionStep++;
            if ((player->carryFlags & 3) != 0) {
                player->noLean = 1;
            }
            break;
        case 7:
            if ((signed char)player->animationEvents == 1) {
                player->action = 0;
                PLAYER_START_ACTION_STEP(player, 0);
                UpdatePlayerForwardSpeedAndTurn(player, 1);
                player->rotationOffset.heading = 0;
                PLAYER_DATA(player)->turn.turnQuarter = 0;
                player->upperBodyTurnTarget = 0;
                player->noLean = 0;
                UpdateWeaponEnergyFlags(player);
                SetEntityAnimation(player, 0, 0, 0);
                RotatePlayerVelocity(player, 0, 1);
            }
            break;
    }
}

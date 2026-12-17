#include "player_action_state_helpers.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_pool_allocation_views.h"
#include "entity_spawn.h"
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
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_damage_state.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "player_weapon_energy_stats.h"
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
#include "save_state_views.h"
#include "weapon.h"
#include "world_functions.h"

/* 0x800CA528 */
void PlayerAction13_CheckInput(Player *player)
{
    int buttons;
    int playerState;
    buttons = player->buttonsHeld;
    playerState = SelectPlayerStateFromInputFlags(player, 0);
    if (playerState == 0) {
        TryFirePlayerWeapons(player, 0);
        TryTargetWithSpecialButton(player);
        if ((buttons & player->lookButton) == 0 || player->levelPitch != 0) {
            player->action = 0;
            PLAYER_START_ACTION_STEP(player, 1);
        }
    }
}

/* 0x800CA4BC */
void PlayerAction11_CheckInput(Player *player)
{
    if (player->actionStep > 0 && (signed char)player->airborne == 1) {
        player->interactTarget = 0;
    }
}

/* 0x800CA5A4 */
void PlayerAction14_CheckInput(Player *player)
{
    if (player->actionStep == 2 && (signed char)player->helmet == 2) {
        TryStartPlayerKnockbackRecovery(player);
    }
}

/* 0x800CB1F0 */
uint32_t TryStartPlayerLookAround(Player *player)
{
    uint16_t buttons;
    int inRace;
    buttons = player->buttonsHeld;
    inRace = IsGameFlagSet(FLAG_IN_RACE);
    if (inRace == 0 && (buttons & player->lookButton) != 0 && (buttons & player->lockOnButton) == 0 &&
        player->levelPitch == 0) {
        player->action = 13;
        PLAYER_START_ACTION_STEP(player, 0);
        return 1;
    }
    return 0;
}

/* 0x800C9F74 */
void PlayerAction03_CheckInput(Player *player)
{
    uint8_t step;
    int started;
    step = player->actionStep;
    if (step < 2) {
        if ((player->buttonsHeld & player->skateButton) == 0) {
            *(uint16_t *)&player->skating = 0;
            started = TryStartPlayerStandingJump(player);
            if (started == 0) {
                RotatePlayerVelocity(player, 0, 1);
                player->action = 0;
                PLAYER_START_ACTION_STEP(player, 0);
                return;
            }
        }
    } else {
        if (step > 3 && step < 7 &&
            ((player->buttonsHeld & player->skateButton) == 0 ||
             (player->shoes != 1 && (signed char)player->underwater == 0) ||
             (player->shoes != 2 && (signed char)player->underwater != 0))) {
            player->actionStep = 7;
        }
        if (player->actionStep > 7 && (signed char)player->animationPose > 6) {
            TryStartMoveForward(player, 1);
            *(uint16_t *)&player->skating = 0;
        }
    }
}

/* 0x800CA3E0 */
void PlayerActions07And08_CheckInput(Player *player)
{
    int handled;
    handled = TryGrabLedge(player);
    if (handled == 0) {
        if ((signed char)player->airborne == 0 && player->actionStep == 1 && TryStartPlayerSideHop(player) != 0) {
            return;
        }
        if (player->actionStep >= 6 && (player->buttonsPressed & player->jumpButton) != 0) {
            player->jumpQueued = 1;
        }
        if ((signed char)player->turnQuarter != 2 && SelectPlayerStateFromInputFlags(player, 2) == 0) {
            TryFirePlayerWeapons(player, 2);
        }
    }
}

/* 0x800CA958 */
uint32_t TryStartPlayerSkating(Player *player)
{
    signed char holdCount;
    if ((player->weaponFireFlags & (PLAYER_FIRING_MAIN | PLAYER_FIRING_SPECIAL)) == 0 && player->carryFlags == 0 &&
        (player->buttonsHeld & player->skateButton) != 0 &&
        ((player->shoes == 1 && (signed char)player->underwater == 0) ||
         (player->shoes == 2 && (signed char)player->underwater != 0))) {
        holdCount = ++player->skateButtonFrames;
        if (holdCount <= 8 && IsGameFlagSet(FLAG_IN_RACE) == 0) {
            return 0;
        }
        if (player->skating == 0) {
            player->action = 3;
            PLAYER_START_ACTION_STEP(player, 0);
            return 1;
        }
    } else {
        *(uint16_t *)&player->skating = 0;
    }
    return 0;
}

/* 0x800C955C */
void PlayerAction00_CheckInput(Player *player)
{
    uint16_t buttons;
    uint16_t moveButtons;
    int handled;
    uint32_t result;
    buttons = player->buttonsHeld;
    handled = TryTargetWithActionButton(player, 0);
    if (handled != 0) {
        PLAYER_DATA(player)->skating.state.halfword = 0;
        return;
    }
    handled = SelectPlayerStateFromInputFlags(player, 0);
    if (handled == 0 && TryStartPlayerLookAround(player) == 0) {
        if (player->actionPhase != 0) {
            moveButtons = MOVEMENT_BUTTONS(player) & buttons;
            if (moveButtons != player->previousMoveButtons || moveButtons == 0) {
                player->actionPhase = 0;
            }
        }
        if ((((player->mainWeaponButton | player->specialWeaponButton) & buttons) != 0 ||
             (player->weaponFireFlags & (PLAYER_SPECIAL_FIRE_QUEUED | PLAYER_MAIN_FIRE_QUEUED)) != 0) &&
            ShouldStopFiringOnLanding(player) == 0) {
            TryFirePlayerWeapons(player, 0);
            TryTargetWithSpecialButton(player);
        }
        if (((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) != 0 || player->stick[0] != 0) {
            PLAYER_DATA(player)->skating.state.halfword = 0;
            handled = ShouldStopFiringOnLanding(player);
            if (handled == 0) {
                handled = TryStartPlayerStandingJump(player);
                if (handled != 0) {
                    return;
                }
                result = IsFireButtonHeldForWeapon(player);
                if (result == 0 && HasReachedWeaponFireFrame(player) != 0 && player->actionPhase == 0) {
                    handled = TryStartPlayerQuickTurn(player, MOVEMENT_BUTTONS(player));
                    if (handled != 0) {
                        return;
                    }
                    handled = TryStartMoveForward(player, 0);
                    if (handled != 0) {
                        return;
                    }
                    handled = TryStartTurnAround(player, 0);
                    if (handled != 0) {
                        return;
                    }
                    handled = TryStartTurnLeft(player, 0);
                    if (handled != 0) {
                        return;
                    }
                    handled = TryStartTurnRight(player, 0);
                    if (handled != 0) {
                        return;
                    }
                }
                if ((player->weaponFireFlags &
                     (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) == 0) {
                    handled = TryStartPlayerAction01Forward(player);
                    if (handled != 0) {
                        return;
                    }
                    handled = TryStartPlayerSidestep(player);
                    if (handled != 0) {
                        return;
                    }
                    handled = TryStartPlayerAction01Backward(player);
                    if (handled != 0) {
                        return;
                    }
                }
            }
            handled = ShouldStopTurningWhileFiring(player);
            if (handled == 0) {
                TryStartPlayerTurnInPlace(player);
            }
        }
        TryStartPlayerSkating(player);
    }
}

/* 0x800CABE8 */
uint32_t TryStartPlayerMovingJump(Player *player)
{
    uint16_t buttons;
    buttons = player->buttonsHeld;
    if ((MOVEMENT_BUTTONS(player) & buttons) != 0 &&
        ((player->buttonsPressed & player->jumpButton) != 0 || player->jumpQueued != 0)) {
        if (player->actionStep < 4) {
            player->jumpQueued = 1;
        } else {
            if ((uint16_t)(buttons & player->backButton) != 0 && (signed char)player->turnQuarter != 2) {
                player->jumpQueued = 1;
                return 0;
            }
            player->action = 8;
            PLAYER_START_ACTION_STEP(player, 0);
            return 1;
        }
    }
    return 0;
}

/* 0x800CC4BC */
void MoveDefeatedPlayer(Player *player)
{
    MoveEntityWithMapCollision((struct EntityBody *)player);
    player->previousPosition = player->position.coordinates;
    if (player->action == 0) {
        g_gameplayState.stateData.bytes.state = 8;
        g_gameplayState.stateData.bytes.phase = 0;
        player->action++;
    }
}

/* 0x800CA4E8 */
void PlayerAction12_CheckInput(Player *player)
{
    if (player->actionStep > 0 && (signed char)player->airborne == 1) {
        StartPlayerFalling(player);
    }
}

/* 0x800CA5F4 */
void PlayerAction17_CheckInput(Player *player)
{
    if (player->actionStep < 2) {
        TryStartPlayerStandingJump(player);
    }
}

/* 0x800CA494 */
void PlayerAction09_CheckInput(struct Player *player)
{
    TryGrabLedge(player);
}

/* 0x800CBE30 */
uint32_t SelectPlayerStateFromInputFlags(Player *player, short mode)
{
    uint16_t inputFlags = player->carryFlags;
    if ((player->weaponFireFlags & (PLAYER_CAN_FIRE | PLAYER_SPECIAL_WEAPON_READY | PLAYER_MAIN_WEAPON_READY)) != 0 &&
        (inputFlags & 3) != 0 && (inputFlags & PLAYER_THROWING) == 0) {
        if ((signed char)g_gameplayState.autoLockSettings.values.specialWeaponAutoLockOn != 0 &&
            player->lockOnTarget != 0 &&
            (player->aimedAtTarget & (PLAYER_PITCH_ON_TARGET | PLAYER_HEADING_ON_TARGET)) !=
                (PLAYER_PITCH_ON_TARGET | PLAYER_HEADING_ON_TARGET)) {
            if ((player->buttonsPressed & player->specialWeaponButton) != 0) {
                player->carryFlags = inputFlags | PLAYER_THROW_QUEUED;
            }
            return 0;
        }
        if ((inputFlags & PLAYER_THROW_QUEUED) != 0 || (player->buttonsPressed & player->specialWeaponButton) != 0) {
            switch (mode) {
                case 0:
                    player->carryFlags = 0xc0;
                    PLAYER_DATA(player)->throw.state.halfword = 0;
                    player->action = 0;
                    PLAYER_START_ACTION_STEP(player, 0);
                    break;
                case 1:
                    player->action = 2;
                    player->carryFlags |= PLAYER_THROW_QUEUED;
                    PLAYER_START_ACTION_STEP(player, 6);
                    break;
                case 2:
                    if ((signed char)player->airborne == 0) {
                        return 0;
                    }
                    player->carryFlags = 0xc3;
                    PLAYER_DATA(player)->throw.state.halfword = 0;
                    break;
            }
            return 1;
        }
    }
    return 0;
}

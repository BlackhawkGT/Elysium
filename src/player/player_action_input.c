#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "camera.h"
#include "collision_shape.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_pool_allocation_views.h"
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
#include "main_controller_decode.h"
#include "main_disc.h"
#include "main_functions.h"
#include "map_piece.h"
#include "math_macros.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_action_state_helpers.h"
#include "player_damage_state.h"
#include "player_functions.h"
#include "player_input_state.h"
#include "player_ledge.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_targeting.h"
#include "player_turn.h"
#include "player_views.h"
#include "player_weapon_energy_stats.h"
#include "race_state.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "shop_tables.h"
#include "sine_cosine_table.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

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

/* 0x800C8004 */
void StartPlayerFalling(Player *player)
{
    player->action = 7;
    PLAYER_START_ACTION_STEP(player, 4);
    player->wasAirborne = 1;
    player->airborne = 1;
    player->lockOnBlocked = 0;
    *(uint32_t *)&player->velocity = 0;
    player->velocity.z = 0;
    *(uint32_t *)&player->addedVelocity = 0;
    player->addedVelocity.z = 0;
    UpdateWeaponEnergyFlags(player);
    SetEntityAnimation(player, 0x12, 0, 1);
    SetCameraMode(0);
}

/* 0x800CA288 */
void PlayerAction06_CheckInput(Player *player)
{
    uint16_t buttons;
    uint16_t sideButtons;
    buttons = player->buttonsHeld;
    if (TryTargetWithActionButton(player, 1) != 0) {
        if (((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) == 0) {
            player->action = 0;
            PLAYER_START_ACTION_STEP(player, 0);
        }
        return;
    }
    if (SelectPlayerStateFromInputFlags(player, 0) != 0)
        return;
    if (((player->mainWeaponButton | player->specialWeaponButton) & buttons) != 0 &&
        (TryFirePlayerWeapons(player, 0) != 0 || TryTargetWithSpecialButton(player) != 0)) {
        player->action = 0;
        PLAYER_START_ACTION_STEP(player, 0);
        return;
    }
    if (((player->jumpButton | MOVEMENT_BUTTONS(player)) & buttons) == 0) {
        player->action = 0;
        PLAYER_START_ACTION_STEP(player, 0);
        return;
    }
    if (TryStartPlayerStandingJump(player) != 0)
        return;
    if (TryStartPlayerAction01Forward(player) != 0)
        return;
    if (TryStartPlayerAction01Backward(player) != 0)
        return;
    if (TryStartTurnAround(player, 0) != 0)
        return;
    sideButtons = player->turnLeftButton | player->turnRightButton;
    if ((buttons & sideButtons) != sideButtons && (buttons & player->skateButton) != 0)
        return;
    player->action = 0;
    PLAYER_START_ACTION_STEP(player, 0);
}

/* 0x800CB920 */
uint32_t TryStartPlayerFirePose(Player *player, uint16_t pose, short mode, short weaponSetting)
{
    if ((pose & 2) != 0 && HasPlayerCounterReachedLimit(player) == 0) {
        return 0;
    }
    if (player->lockOnIndex != 0) {
        if ((pose & 2) != 0) {
            if (g_specialWeaponAutoLockOn != 0 &&
                (player->aimedAtTarget & (PLAYER_PITCH_ON_TARGET | PLAYER_HEADING_ON_TARGET)) !=
                    (PLAYER_PITCH_ON_TARGET | PLAYER_HEADING_ON_TARGET)) {
                return 0;
            }
        } else {
            if (g_mainWeaponAutoLockOn != 0 &&
                (player->aimedAtTarget & (PLAYER_PITCH_ON_TARGET | PLAYER_HEADING_ON_TARGET)) !=
                    (PLAYER_PITCH_ON_TARGET | PLAYER_HEADING_ON_TARGET)) {
                return 0;
            }
        }
    }
    switch (mode) {
        case 0:
            pose++;
            SetPlayerFirePose(player, pose);
            break;
        case 1:
            if (weaponSetting == 0) {
                player->action = 0;
                PLAYER_START_ACTION_STEP(player, 0);
                return 0;
            }
            SetPlayerFirePose(player, pose);
            break;
        case 2:
            if (weaponSetting == 0) {
                return 0;
            }
            SetPlayerFirePose(player, pose);
            break;
    }
    return 1;
}

/* 0x800C4688 */
void RunPlayerStateAndAnimate(Player *player)
{
    int floorY;
    int drop;
    int stateRun = player->state; /* original stack */
    g_playerStates[player->state](player);
    if (stateRun == PLAYER_STATE_FREE) { /* original stack */
        ORIGINAL_STACK(0x1F800358) = ORIGINAL_FRAME_POINTER;
        ORIGINAL_STACK(0x1F800378) = ORIGINAL_MAP_COLLISION_RETURN;
    } else if (stateRun == 2) {
        ORIGINAL_STACK(0x1F800358) = ORIGINAL_GAME_LOOP_S2;
    } /* end of original stack */
    if (g_areaTransition.state == 0) {
        AS_ORIGINAL_STACK_WRITER(WRITER_PLAYER_FLOOR, floorY = GetEntityFloorHeight(player)); /* original stack */
        floorY -= player->collisionShape->maxY;
        if ((PLAYER_DATA(player)->movement.state.word & 0x00ff00ff) == 0) {
            drop = floorY - player->position.components.y.parts.units;
            if (drop > 0 && drop <= (int)(((int)player->skating ^ 1U) * 32 + 16)) {
                player->position.components.y.value = floorY * 65536;
            }
        }
    }
    AdvancePlayerMotionSequence(player);
    floorY = ClassifyPlayerMotionFlags(player);
    if (floorY == 0) {
        player->secondaryAnimation = player->animation;
        player->secondaryPose = player->animationPose;
    }
    if (player->secondaryAnimation != player->previousSecondaryAnimation) {
        SetSecondaryAnimationSequence(player, (player->weaponFireFlags | player->carryFlags) & 3,
                                      player->secondaryAnimation, (signed char)player->secondaryPose);
        player->previousSecondaryAnimation = player->secondaryAnimation;
    } else {
        AdvanceSecondaryAnimationSequence(player, (player->weaponFireFlags | player->carryFlags) & 3);
    }
    if (player->animation != player->previousAnimation) {
        SetPrimaryAnimationSequence(player, player->animation, (signed char)player->animationPose);
        return;
    }
    AdvancePrimaryAnimationSequence(player);
}

/* 0x800CA084 */
void PlayerAction04_CheckInput(Player *player)
{
    uint16_t buttons;
    buttons = player->buttonsHeld;
    if (TryTargetWithActionButton(player, 1) != 0) {
        if (((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) == 0 && player->stick[0] == 0) {
            player->action = 0;
            PLAYER_DATA(player)->action.state.halfword = 0;
        }
        return;
    }
    if (SelectPlayerStateFromInputFlags(player, 0) != 0) {
        return;
    }
    if (ShouldStopTurningWhileFiring(player) == 0 && player->lockOnTarget == 0) {
        if (((player->mainWeaponButton | player->specialWeaponButton) & buttons) != 0) {
            if (TryFirePlayerWeapons(player, 0) != 0) {
                return;
            }
            if (TryTargetWithSpecialButton(player) != 0) {
                return;
            }
        }
        if (((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) == 0 && player->stick[0] == 0) {
            player->action = 0;
            PLAYER_DATA(player)->action.state.halfword = 0;
            return;
        }
        if (ShouldStopFiringOnLanding(player) == 0) {
            if (TryStartPlayerStandingJump(player) != 0) {
                return;
            }
            if (IsFireButtonHeldForWeapon(player) == 0) {
                if (TryStartTurnLeft(player, 0) != 0) {
                    return;
                }
                if (TryStartTurnRight(player, 0) != 0) {
                    return;
                }
                if (TryStartMoveForward(player, 0) != 0) {
                    return;
                }
                if ((player->weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN)) == 0 &&
                    TryStartTurnAround(player, 0) != 0) {
                    return;
                }
            }
            if ((player->weaponFireFlags &
                 (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) == 0) {
                if (TryStartPlayerAction01Forward(player) != 0) {
                    return;
                }
                if (TryStartPlayerSidestep(player) != 0) {
                    return;
                }
                if (TryStartPlayerAction01Backward(player) != 0) {
                    return;
                }
            }
        }
        if (player->stick[0] != 0) {
            return;
        }
    }
    player->action = 0;
    PLAYER_DATA(player)->action.state.halfword = 0;
}

/* 0x800C97C8 */
void PlayerAction01_CheckInput(Player *player)
{
    uint16_t buttons = player->buttonsHeld;
    if (TryTargetWithActionButton(player, 1) != 0) {
        if (((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) == 0) {
            RotatePlayerVelocity(player, 0, 1);
            player->action = 0;
            PLAYER_START_ACTION_STEP(player, 0);
        }
        return;
    }
    if ((((player->mainWeaponButton | player->specialWeaponButton) & buttons) == 0 ||
         (TryFirePlayerWeapons(player, 0) == 0 && TryTargetWithSpecialButton(player) == 0)) &&
        ((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) != 0) {
        if (TryStartPlayerStandingJump(player) != 0 || TryStartMoveForward(player, 0) != 0 ||
            TryStartTurnAround(player, 0) != 0) {
            return;
        }
        if (!(player->weaponFireFlags &
              (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE))) {
            if (TryStartPlayerAction01Forward(player) != 0 || TryStartPlayerAction01Backward(player) != 0) {
                return;
            }
            if (player->actionPhase != 0) {
                if (buttons & player->forwardButton) {
                    if (buttons & player->skateButton) {
                        return;
                    }
                    player->action = 2;
                    PLAYER_START_ACTION_STEP(player, 0);
                    player->rotationOffset.heading = 0;
                    player->turnQuarter = 0;
                    return;
                }
            } else if (buttons & player->backButton) {
                if (buttons & player->skateButton) {
                    return;
                }
                player->action = 2;
                PLAYER_START_ACTION_STEP(player, 0);
                player->rotationOffset.heading = ANGLE_180;
                player->turnQuarter = 2;
                return;
            }
        }
    }
    RotatePlayerVelocity(player, 0, 1);
    player->action = 0;
    PLAYER_START_ACTION_STEP(player, 0);
}

/* 0x800C7A94 */
void PlayerAction11(Player *player)
{
    switch (player->actionStep) {
        case 0:
            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
            player->velocity.z = 0;
            PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
            player->addedVelocity.z = 0;
            player->turnSpeed = 0;
            player->upperBodyTurn = 0;
            player->upperBodyTurnTarget = 0;
            player->wasAirborne = 2;
            player->airborne = 2;
            player->onEntity = 0;
            player->lockOnBlocked = 1;
            PLAYER_DATA(player)->skating.state.halfword = 0;
            player->carryFlags = 0;
            ClearPlayerActionFlags(player);
            SetEntityAnimation(player, 0x1d, 0, 0);
            player->actionStep++;
            return;
        case 1:
            if ((signed char)player->animationStatus == -1) {
                SetEntityAnimation(player, 0x1e, 0, 0);
                player->actionStep++;
            }
            ClimbOrLetGoWhileHanging(player);
            return;
        case 2:
            TurnPlayerWithStick(player, 4, 96, 1);
            ClimbOrLetGoWhileHanging(player);
            return;
        case 3:
            TurnPlayerWithStick(player, 4, 96, 1);
            if ((signed char)player->animationStatus == -1) {
                SetEntityAnimation(player, 0x43, 0, 0);
                player->velocity.y = -320;
                player->velocity.z = -640;
                player->wasAirborne = 1;
                player->airborne = 1;
                player->interactTarget = 0;
                player->actionStep++;
                return;
            }
            break;
        case 4:
            TurnPlayerWithStick(player, 4, 96, 1);
            if ((signed char)player->animationStatus == -1) {
                player->action = 8;
                player->actionStep = 4;
                return;
            }
            break;
        case 5:
            GetPlayerActionButtons(player, 0);
            if ((signed char)player->animationPose == 1) {
                player->action = 7;
                PLAYER_START_ACTION_STEP(player, 4);
            }
    }
}

/* 0x800CACA4 */
int TryStartPlayerSideHop(Player *player)
{
    uint16_t buttons;
    if (player->carryFlags == 0) {
        buttons = player->buttonsHeld;
        if ((player->stick[0] < 0 && (buttons & player->turnRightButton) == 0) ||
            (ABS(player->stick[0]) < 56 && (buttons & player->turnLeftButton) != 0)) {
            player->action = 10;
            PLAYER_START_ACTION_STEP(player, 0);
            return 1;
        }
        if ((player->stick[0] > 0 && (buttons & player->turnLeftButton) == 0) ||
            (ABS(player->stick[0]) < 56 && (buttons & player->turnRightButton) != 0)) {
            player->action = 10;
            PLAYER_START_ACTION_STEP(player, 0x100);
            return 1;
        }
    }
    return 0;
}

/* 0x800C4048 */
void ApplyDirectionalInputGate(Player *player, int direction, uint16_t buttonPair, uint16_t negativeButton)
{
    uint16_t pressed;
    pressed = player->buttonsHeld & buttonPair;
    if (pressed != 0 && pressed != buttonPair) {
        if ((pressed & negativeButton) != 0) {
            player->stick[direction] = -127;
            return;
        }
        player->stick[direction] = 127;
    }
}

/* 0x800C86F0 */
void ResolvePlayerTargetEntity(Player *player)
{
    uint32_t targetIndex;
    uint32_t entityPool;
    targetIndex = (uint32_t)player->nearbyTargetIndex;
    entityPool = GetEntityPool(targetIndex);
    switch (entityPool) {
        case 0x20:
            player->nearbyTarget = (uint8_t *)&g_actors[targetIndex - ACTOR_FIRST_INDEX];
            break;
        case 0x40:
            player->nearbyTarget = (uint8_t *)&g_objects[targetIndex - OBJECT_FIRST_INDEX];
            break;
        case 0x60:
            player->nearbyTarget = (uint8_t *)&g_models[targetIndex - MODEL_FIRST_INDEX];
            break;
        case 0xa0:
            player->nearbyTarget = (uint8_t *)&g_units[targetIndex - UNIT_FIRST_INDEX];
            break;
        case 0xe0:
            player->nearbyTarget = *(uint8_t **)((uint8_t *)g_smallEntities +
                                                 (offsetof(SmallEntity, spawn.owner) +
                                                  (targetIndex - SMALL_ENTITY_FIRST_INDEX) * sizeof(SmallEntity)));
            break;
        default:
            PLAYER_DATA(player)->lockOn.indices.word = 0;
            PLAYER_DATA(player)->lockOn.timers.halfword = 0;
            player->nearbyTarget = 0;
            break;
    }
    player->aimFlags &= 8;
    player->lockOnIndex = 0;
    player->lockOnTarget = 0;
}

/* 0x800CD07C */
uint32_t SteerPlayerWithStick(Player *player, int acceleration, int maxSpeed)
{
    int stickX;
    stickX = (signed char)player->stick[0];
    if ((stickX < 0 ? -stickX >= 56 : stickX >= 56) && player->lockOnTarget == 0) {
        return AcceleratePlayerTurn(player, acceleration, maxSpeed, stickX);
    }
    player->turnSpeed = 0;
    player->upperBodyTurnTarget = 0;
    return 0;
}

/* 0x800C922C */
void PlayerAction19_InDialogue(Player *player)
{
    uint8_t timer;
    uint32_t messageBoxStatus;
    switch (player->actionStep) {
        case 0:
            player->rotation.heading -= player->rotationOffset.heading;
            player->rotationOffset.heading = 0;
            player->turnQuarter = 0;
            player->upperBodyTurnTarget = 0;
            player->upperBodyTurn = 0;
            player->turnSpeed = 0;
            *(uint32_t *)&player->velocity = 0;
            player->velocity.z = 0;
            *(uint32_t *)&player->addedVelocity = 0;
            player->addedVelocity.z = 0;
            *(uint32_t *)&player->lockOnIndex = 0;
            *(uint16_t *)&player->lockOnSoundTimer = 0;
            player->lastLockOnTarget = 0;
            player->lockOnTarget = 0;
            player->lockOnBlocked = 1;
            ClearPlayerActionFlags(player);
            SetEntityAnimation(player, 0x54, 0, 0);
            SetCameraMode(1);
            player->actionPhase = 16;
            player->actionStep = (signed char)player->actionStep + 1;
            return;
        case 1:
            timer = (signed char)player->actionPhase - 1;
            player->actionPhase = timer;
            if (timer == 0) {
                SetEntityAnimation(player, 0x55, 0, 0);
                player->actionStep = (signed char)player->actionStep + 1;
                return;
            }
            break;
        case 2:
            if ((signed char)player->animationStatus != -1) {
                return;
            }
            if ((g_dialogueEvent.flags & 2) != 0) {
                messageBoxStatus = GetMessageBoxStatus(g_dialogueEvent.window);
                if ((messageBoxStatus & 1) != 0) {
                    return;
                }
            }
        case 3:
            SetCameraMode(0);
            UpdateWeaponEnergyFlags(player);
            player->lockOnBlocked = 0;
            if ((g_dialogueEvent.flags & 8) == 0) {
                player->controlLock = 0;
            }
            player->invincible = 0;
            player->action = 0;
            PLAYER_START_ACTION_STEP(player, 0);
    }
}

/* 0x800C93C4 */
void PlayerAction20_InDialogue(Player *player)
{
    uint8_t timer;
    uint32_t messageBoxStatus;
    switch (player->actionStep) {
        case 0:
            player->rotation.heading -= player->rotationOffset.heading;
            player->rotationOffset.heading = 0;
            player->turnQuarter = 0;
            player->upperBodyTurnTarget = 0;
            player->upperBodyTurn = 0;
            player->turnSpeed = 0;
            *(uint32_t *)&player->velocity = 0;
            player->velocity.z = 0;
            *(uint32_t *)&player->addedVelocity = 0;
            player->addedVelocity.z = 0;
            *(uint32_t *)&player->lockOnIndex = 0;
            *(uint16_t *)&player->lockOnSoundTimer = 0;
            player->lastLockOnTarget = 0;
            player->lockOnTarget = 0;
            player->lockOnBlocked = 1;
            ClearPlayerActionFlags(player);
            SetEntityAnimation(player, 0x56, 0, 0);
            SetCameraMode(1);
            player->actionPhase = 32;
            player->actionStep = (signed char)player->actionStep + 1;
            return;
        case 1:
            timer = (signed char)player->actionPhase - 1;
            player->actionPhase = timer;
            if (timer == 0) {
                SetEntityAnimation(player, 0x57, 0, 0);
                player->actionStep = (signed char)player->actionStep + 1;
                return;
            }
            break;
        case 2:
            if ((signed char)player->animationStatus != -1) {
                return;
            }
            if ((g_dialogueEvent.flags & 2) != 0) {
                messageBoxStatus = GetMessageBoxStatus(g_dialogueEvent.window);
                if ((messageBoxStatus & 1) != 0) {
                    return;
                }
            }
        case 3:
            SetCameraMode(0);
            UpdateWeaponEnergyFlags(player);
            player->lockOnBlocked = 0;
            if ((g_dialogueEvent.flags & 8) == 0) {
                player->controlLock = 0;
            }
            player->invincible = 0;
            player->action = 0;
            PLAYER_START_ACTION_STEP(player, 0);
    }
}

/* 0x800C6020 */
int AdjustPlayerRunSpeedByPad(Player *player)
{
    uint32_t buttons;
    uint32_t sideButtons;
    uint32_t sidePressed;
    int turned;
    short topSpeed;
    buttons = player->buttonsHeld;
    if ((buttons & (player->forwardButton | player->backButton)) != 0) {
        if ((buttons & player->forwardButton) != 0) {
            turned = TurnPlayerWithStick(player, 16, 16, 1);
            player->rotationOffset.heading = 64;
            topSpeed = -1024;
            if ((signed char)player->drag > 0) {
                topSpeed -= (signed char)player->drag * topSpeed >> 6;
            }
            player->velocity.z -= 8;
            if (player->velocity.z < topSpeed) {
                player->velocity.z = topSpeed;
            }
        } else {
            turned = TurnPlayerWithStick(player, 32, 32, 1);
            player->rotationOffset.heading = 192;
            topSpeed = -640;
            if ((signed char)player->drag > 0) {
                topSpeed -= (signed char)player->drag * topSpeed >> 6;
            }
            player->velocity.z += 16;
            if (player->velocity.z > topSpeed) {
                player->velocity.z = topSpeed;
            }
        }
    } else {
        turned = TurnPlayerWithStick(player, 24, 24, 1);
        player->rotationOffset.heading = 128;
        topSpeed = -832;
        if ((signed char)player->drag > 0) {
            topSpeed -= (signed char)player->drag * topSpeed >> 6;
        }
        if (player->velocity.z > topSpeed) {
            player->velocity.z -= 8;
            if (player->velocity.z < topSpeed) {
                player->velocity.z = topSpeed;
            }
        } else {
            player->velocity.z += 16;
            if (player->velocity.z > topSpeed) {
                player->velocity.z = topSpeed;
            }
        }
    }
    sideButtons = player->turnLeftButton | player->turnRightButton;
    sidePressed = buttons & sideButtons;
    if (sidePressed != 0 && sidePressed != sideButtons) {
        if ((buttons & player->turnRightButton) != 0) {
            if (turned == 0) {
                turned = 1;
            }
            player->rotationOffset.heading = -player->rotationOffset.heading;
        } else if (turned == 0) {
            turned = 2;
        }
    } else {
        player->rotationOffset.heading = 0;
    }
    return turned;
}

/* 0x800CDC18 */
void EasePlayerPitchToZero(Player *player)
{
    short pitch;
    Camera *camera;
    pitch = player->rotation.pitch;
    if (pitch > 0) {
        player->rotation.pitch -= 64;
        if (player->rotation.pitch < 0) {
            player->rotation.pitch = 0;
        }
    } else {
        pitch += 64;
        player->rotation.pitch = pitch;
        if (pitch > 0) {
            player->rotation.pitch = 0;
        }
    }
    camera = &g_cameraState;
    if (camera->lookPitch > 0) {
        camera->lookPitch -= 64;
        if (camera->lookPitch < 0) {
            camera->lookPitch = 0;
        }
    } else {
        camera->lookPitch += 64;
        if (camera->lookPitch > 0) {
            camera->lookPitch = 0;
        }
    }
    if ((player->rotation.pitch | g_playerLookPitch) == 0) {
        player->levelPitch = 0;
    }
}

/* 0x8010A254 */
uint32_t FirePlayerBeamRay(Effect *self, PlayerWeaponData *data)
{
    int mapHit;
    Model *model;
    uint32_t hit;
    Player *player = &g_player;
    LongVector beam;
    PartPosition start;
    short tip[4];
    EntityPosition from;
    EntityPosition middle;
    hit = 0;
    self->rotation.pitch = GetPitchToShort(&player->partPositions[4].x, &player->partPositions[3].x);
    self->rotation.heading = player->rotation.heading + ANGLE_180;
    self->rotation.roll = 0;
    start = player->partPositions[4];
    beam = RotateVectorYXZ(&self->rotation, 0, 0, -2048);
    tip[0] = (beam.x >> 16) + start.x;
    tip[1] = (beam.y >> 16) + start.y;
    tip[2] = (beam.z >> 16) + start.z;
    from.x.value = (uint32_t)(int)start.x << 16;
    from.y.value = (uint32_t)(int)start.y << 16;
    from.z.value = (uint32_t)(int)start.z << 16;
    middle.x.value = (uint32_t)from.x.value + (uint32_t)(beam.x >> 1);
    middle.y.value = (uint32_t)from.y.value + (uint32_t)(beam.y >> 1);
    middle.z.value = (uint32_t)from.z.value + (uint32_t)(beam.z >> 1);
    mapHit = TestLineMapCollision(&middle, &from, self->collisionShape, GetEntityCollisionGroup(self->index));
    if (mapHit < 0) {
        QueueMapPieceHit(mapHit, data->level + 1 | 0x30000);
    }
    if (data->counter != 0) {
        data->counter--;
    } else if (mapHit != 0 || (self->hit.flags & (HIT_ARMOR | HIT_BODY)) != 0) {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 0xd;
            model->variant = 1;
            model->spawnFlags |= 5;
            model->position.coordinates = middle;
            model->spawn.values.spawnValue = 0;
            model->spawn.values.spawnValue2 = self->rotation.heading;
            data->counter = 3;
        }
        hit = 1;
    }
    AddHitCapsule(&start.x, 8, tip, 4, &self->hit, (uint32_t)self->index << 24 | 0x201000,
                  data->attack | (HIT_HEAVY | HIT_FROM_PLAYER));
    self->hit.flags = 0;
    self->hit.x = player->partPositions[3].x;
    self->hit.z = player->partPositions[3].z;
    return hit;
}

/* 0x800C3A4C */
void UpdatePlayerInputState(void)
{
    uint16_t mode;
    Player *player = &g_player;
    MainControllerDecodeData *controller0;
    int axis0;
    int axis1;
    int axis2;
    int axis3;
    int amount0;
    int amount1;
    int amount2;
    int amount3;
    uint16_t turnButton;
    if (((signed char)player->flags & player->engineFlags & ENTITY_ACTIVE) == 0) {
        return;
    }
    int readsController = !(player->controlLock & 0xc0) && g_eventSceneFlags != 0x40; /* original stack */
    if (!(player->controlLock & PLAYER_CONTROLS_LOCKED) && g_eventSceneFlags != 0x40) {
        if (!(player->controlLock & 0x40)) {
            controller0 = (MainControllerDecodeData *)&g_controller0;
            if ((uint8_t)player->controllerType != (uint8_t)controller0->words.modes) {
                LoadControllerButtonConfig(player);
            }
            player->controllerType = controller0->words.modes;
            player->buttonsHeld = controller0->object.held;
            *(uint32_t *)&player->buttonsPressed = controller0->words.pressedAndReleased;
            player->buttonsDoubleTapAndRepeat = controller0->words.doubleTapAndRepeat;
            *(uint32_t *)player->stick = controller0->words.axes.word;
            mode = (uint8_t)player->controllerType;
        } else {
            player->buttonsHeld = g_digitalControllerReading.held;
            *(uint32_t *)&player->buttonsPressed = g_digitalControllerReading.trig;
            player->buttonsDoubleTapAndRepeat = g_digitalControllerReading.doubleTappedAndRepeat;
            *(uint32_t *)player->stick = 0;
            mode = 0;
        }
        if (player->specialWeaponMode == 2 && (signed char)player->specialWeaponAllowed != 0) {
            if (player->buttonsHeld & player->mainWeaponButton) {
                player->buttonsHeld &= ~player->mainWeaponButton;
                player->buttonsHeld |= player->specialWeaponButton;
            }
            if (player->buttonsPressed & player->mainWeaponButton) {
                player->buttonsPressed &= ~player->mainWeaponButton;
                player->buttonsPressed |= player->specialWeaponButton;
            }
        }
        if (mode == 7) {
            axis0 = player->stick[0];
            axis1 = player->stick[1];
            amount0 = abs(axis0);
            amount1 = abs(axis1);
            player->buttonsHeld &= ~2;
            axis3 = player->stick[3];
            axis2 = player->stick[2];
            amount2 = abs(axis2);
            amount3 = abs(axis3);
            if (amount0 < 56 && amount1 < 104) {
                player->stick[0] = 0;
            }
            if (amount1 < 56 && amount0 < 104) {
                player->stick[1] = 0;
            }
            if (amount2 < 56 && amount3 < 104) {
                player->stick[2] = 0;
            }
            if (amount3 < 56 && amount2 < 104) {
                player->stick[3] = 0;
            }
        }
        if ((player->levelPitchButton | player->lockOnButton) & player->buttonsPressed) {
            player->aimFlags &= ~8;
        }
        if (((player->buttonsHeld & player->mainWeaponButton) && g_mainWeaponAutoLockOn != 0) ||
            ((player->buttonsHeld & player->specialWeaponButton) && g_specialWeaponAutoLockOn != 0)) {
            player->buttonsHeld |= player->lockOnButton;
            if (((player->mainWeaponButton | player->specialWeaponButton) & player->buttonsPressed) &&
                (player->aimFlags & 3) == 0) {
                player->buttonsPressed |= player->lockOnButton;
            }
        }
        turnButton = player->turnLeftButton;
        switch (turnButton) {
            case 0x100:
                player->buttonsHeld &= ~(turnButton | player->turnRightButton);
            default:
                if (player->action != 13) {
                    if (player->stick[2] != 0) {
                        player->stick[0] = player->stick[2];
                        player->stick[2] = 0;
                    } else if (ABS(player->stick[0]) < 56) {
                        ApplyDirectionalInputGate(player, 0, 0xa0, 0x80);
                    }
                    ApplyDirectionalInputGate(player, 2, player->turnLeftButton | player->turnRightButton,
                                              player->turnLeftButton);
                }
                break;
            case 0x80:
                if (ABS(player->stick[2]) < 56) {
                    ApplyDirectionalInputGate(player, 2, 0xa0, 0x80);
                }
                break;
        }
        if (ABS(player->stick[3]) < 56) {
            ApplyDirectionalInputGate(player, 3, 0x50, 0x10);
        }
        if (player->action == 13) {
            player->stick[0] = player->stick[2];
            player->stick[1] = player->stick[3];
        } else {
            if (player->turnLeftButton != 0x80 && player->lockOnTarget != 0) {
                if (player->stick[2] == 0) {
                    player->stick[2] = player->stick[0];
                }
                if (player->stick[2] != 0) {
                    if (player->stick[2] < 0) {
                        player->buttonsHeld |= player->turnLeftButton;
                    } else {
                        player->buttonsHeld |= player->turnRightButton;
                    }
                }
                player->stick[0] = 0;
            }
            if (player->turnLeftButton == 0x80) {
                if (ABS(player->stick[0]) < 56) {
                    ApplyDirectionalInputGate(player, 0, player->stepLeftButton | player->stepRightButton,
                                              player->stepLeftButton);
                }
            }
        }
        if (player->buttonsHeld & player->actionButton) {
            player->buttonsHeld |= 2;
        } else {
            amount0 = abs(player->stick[2]) > ABS(player->stick[3]) ? abs(player->stick[2]) : abs(player->stick[3]);
            if (amount0 >= 56 && amount0 < 104) {
                player->buttonsHeld |= 2;
            }
        }
        if (player->buttonsHeld & 0x2000) {
            player->buttonsHeld |= 2;
        }
    } else {
        player->buttonsHeld = 0;
        *(uint32_t *)&player->buttonsPressed = 0;
        player->buttonsDoubleTapAndRepeat = 0;
        *(uint32_t *)player->stick = 0;
    }
    RunPlayerStateAndAnimate(player);
    WriteOriginalStackAfterPlayerInput(readsController); /* original stack */
}

/* 0x800CC088 */
int FindNearestTargetInFront(Player *player, int lockKind)
{
    EntityBody *best;
    short targetKind;
    Actor *actor;
    Effect *effect;
    SceneObject *object;
    Model *model;
    int i;
    int score;
    int bestScore;
    short range;
    short facing;

    best = 0;
    if (lockKind != 0) {
        facing = player->rotation.heading - player->rotationOffset.heading;
        range = 128;
        targetKind = 2;
    } else {
        facing = player->rotation.heading;
        range = 192;
        targetKind = 1;
    }
    bestScore = 32767;
    actor = g_actors;
    for (i = 0; i < 24; i++) {
        if ((actor->flags & (ENTITY_ACTIVE | ENTITY_VISIBLE)) == (ENTITY_ACTIVE | ENTITY_VISIBLE) &&
            (actor->extraCollisionShapeCount & targetKind) != 0) {
            score = IsTargetInLockOnArc(player, (EntityBody *)actor, facing, range);
            if (score != 0 && score < bestScore) {
                bestScore = score;
                best = (EntityBody *)actor;
            }
        }
        actor++;
    }
    effect = g_effects;
    for (i = 0; i < 16; i++) {
        if ((effect->flags & (ENTITY_ACTIVE | ENTITY_VISIBLE)) == (ENTITY_ACTIVE | ENTITY_VISIBLE) &&
            (effect->extraCollisionShapeCount & targetKind) != 0) {
            score = IsTargetInLockOnArc(player, (EntityBody *)effect, facing, range);
            if (score != 0 && score < bestScore) {
                bestScore = score;
                best = (EntityBody *)effect;
            }
        }
        effect++;
    }
    object = g_objects;
    for (i = 0; i < 32; i++) {
        if ((object->flags & (ENTITY_ACTIVE | ENTITY_VISIBLE)) == (ENTITY_ACTIVE | ENTITY_VISIBLE) &&
            (object->extraCollisionShapeCount & targetKind) != 0) {
            score = IsTargetInLockOnArc(player, (EntityBody *)object, facing, range);
            if (score != 0 && score < bestScore) {
                bestScore = score;
                best = (EntityBody *)object;
            }
        }
        object++;
    }
    model = g_models;
    for (i = 0; i < 64; i++) {
        if ((model->flags & (ENTITY_ACTIVE | ENTITY_VISIBLE)) == (ENTITY_ACTIVE | ENTITY_VISIBLE) &&
            (model->extraCollisionShapeCount & targetKind) != 0) {
            score = IsTargetInLockOnArc(player, (EntityBody *)model, facing, range);
            if (score != 0 && score < bestScore) {
                bestScore = score;
                best = (EntityBody *)model;
            }
        }
        model++;
    }
    if (bestScore != 32767) {
        if (targetKind == 2 && (best->extraCollisionShapeCount & 4) != 0) {
            targetKind = 1;
        }
        player->interactTarget = ((uintptr_t)best & INTERACT_ENTITY_MASK) | targetKind << 24;
        return 1;
    }
    player->interactTarget = 0;
    return 0;
}

/* 0x800CAEB4 */
uint32_t TryGrabLedge(Player *player)
{
    int wall;
    int dx;
    int dz;
    int reach;
    int leftAngle;
    int rightAngle;
    int wallDistance;
    int leftHeight;
    int rightHeight;
    EntityPosition leftSpot;
    EntityPosition rightSpot;
    if ((signed char)player->airborne == 0 || player->carryFlags != 0 || player->velocity.y <= 0) {
        return 0;
    }
    if (player->position.components.y.parts.units <=
        GetEntityFloorHeight((EntityBody *)player) + (-64 - player->collisionShape->maxY)) {
        wall = MeasureWallAhead(player);
        dx = (short)wall;
        dz = wall >> 16;
        if (ABS(dx) < ABS(dz))
            wallDistance = abs(dx);
        else
            wallDistance = abs(dz);
        if (wallDistance <= 32) {
            reach = player->collisionShape->minZ * 13 >> 3;
            leftAngle = (g_collisionWallHeading - ANGLE_45) & ANGLE_MASK;
            rightAngle = (g_collisionWallHeading + ANGLE_45) & ANGLE_MASK;
            leftSpot.x.value = player->position.components.x.value + rcossin_tbl[leftAngle * 2] * reach * 16;
            rightSpot.x.value = player->position.components.x.value + rcossin_tbl[rightAngle * 2] * reach * 16;
            if (abs(dx) < 32) {
                leftSpot.x.value += dx << 16;
                rightSpot.x.value += dx << 16;
            }
            leftSpot.z.value = player->position.components.z.value + *(rcossin_tbl + leftAngle * 2 + 1) * reach * 16;
            rightSpot.z.value = player->position.components.z.value + *(rcossin_tbl + rightAngle * 2 + 1) * reach * 16;
            if (abs(dz) < 32) {
                leftSpot.z.value += dz << 16;
                rightSpot.z.value += dz << 16;
            }
            leftSpot.y.value = player->position.components.y.value - WORLD_UNITS(180);
            rightSpot.y.value = player->position.components.y.value - WORLD_UNITS(180);
            leftHeight = FindFloorHeightAt(&leftSpot, 0, 0, 1);
            rightHeight = FindFloorHeightAt(&rightSpot, 0, 0, 1);
            if (leftHeight == rightHeight && leftHeight < player->position.components.y.parts.units - 104 &&
                leftHeight > player->position.components.y.parts.units - 180) {
                SetCameraMode(1);
                player->ledgePosition = leftSpot;
                if (abs(dx) < 32) {
                    player->position.components.x.value += dx << 16;
                }
                if (abs(dz) < 32) {
                    player->position.components.z.value += dz << 16;
                }
                player->position.components.y.value = (leftHeight + 180) << 16;
                player->rotation.heading = g_collisionWallHeading;
                player->rotationOffset.heading = 0;
                player->turnQuarter = 0;
                player->action = 12;
                PLAYER_START_ACTION_STEP(player, 0);
                return 1;
            }
        }
    }
    return 0;
}

/* 0x800CBDFC */
int HasPlayerCounterReachedLimit(Player *player)
{
    if (player->currentSpecialWeapon != 0 && player->specialWeaponEnergy >= player->specialWeaponShotCost)
        return 1;
    return 0;
}

/* 0x800CAA4C */
int TryStartPlayerTurnInPlace(Player *player)
{
    if (player->stick[0] == 0 || player->lockOnTarget != 0) {
        return 0;
    }
    player->action = 4;
    PLAYER_START_ACTION_STEP(player, 0);
    return 1;
}

/* 0x800CA640 */
int TryStartPlayerAction01Forward(Player *player)
{
    uint16_t input = player->buttonsHeld;
    if ((input & player->forwardButton) == 0 || (input & player->skateButton) == 0) {
        return 0;
    }
    player->action = 1;
    PLAYER_START_ACTION_STEP(player, 0);
    return 1;
}

/* 0x800CAB60 */
int TryStartPlayerSidestep(Player *player)
{
    uint16_t input = player->buttonsHeld;
    if ((input & (player->turnLeftButton | player->turnRightButton)) == 0 || (input & player->skateButton) == 0) {
        return 0;
    }
    player->action = 6;
    PLAYER_START_ACTION_STEP(player, 0);
    return 1;
}

/* 0x800CA6CC */
int TryStartMoveForward(Player *player, int continueMotion)
{
    uint16_t input = player->buttonsHeld;
    uint8_t previous;
    if ((input & player->forwardButton) == 0 || (input & player->skateButton) != 0)
        return 0;
    if (continueMotion && player->actionStep < 2)
        return 0;
    player->action = 2;
    if (continueMotion) {
        if (player->animation == 1)
            PLAYER_DATA(player)->action.state.halfword = 5;
        else
            PLAYER_DATA(player)->action.state.halfword = 2;
    } else {
        PLAYER_DATA(player)->action.state.halfword = 0;
    }
    previous = player->turnQuarter;
    player->turnQuarter = 0;
    player->previousTurnQuarter = previous;
    return 1;
}

/* 0x800CA760 */
int TryStartTurnLeft(Player *player, int continueMotion)
{
    uint16_t input = player->buttonsHeld;
    uint16_t left = player->turnLeftButton;
    uint16_t both = left | player->turnRightButton;
    if ((input & both) == both)
        return 0;
    if ((input & left) == 0 || (input & player->skateButton) != 0)
        return 0;
    if (continueMotion && player->actionStep < 2)
        return 0;
    player->action = 2;
    if (continueMotion) {
        if (player->animation == 1)
            PLAYER_DATA(player)->action.state.halfword = 5;
        else
            PLAYER_DATA(player)->action.state.halfword = 2;
    } else {
        PLAYER_DATA(player)->action.state.halfword = 0;
    }
    player->previousTurnQuarter = player->turnQuarter;
    player->turnQuarter = 1;
    return 1;
}

/* 0x800CA808 */
int TryStartTurnRight(Player *player, int continueMotion)
{
    uint16_t input = player->buttonsHeld;
    uint16_t both = player->turnLeftButton;
    uint16_t right = player->turnRightButton;
    signed char previous;
    both |= right;
    if ((input & both) == both)
        return 0;
    if ((input & right) == 0 || (input & player->skateButton) != 0)
        return 0;
    if (continueMotion && player->actionStep < 2)
        return 0;
    player->action = 2;
    if (continueMotion) {
        if (player->animation == 1)
            PLAYER_DATA(player)->action.state.halfword = 5;
        else
            PLAYER_DATA(player)->action.state.halfword = 2;
    } else {
        PLAYER_DATA(player)->action.state.halfword = 0;
    }
    previous = player->turnQuarter;
    player->previousTurnQuarter = previous;
    player->turnQuarter = 3;
    return 1;
}

/* 0x800CA8B0 */
int TryStartTurnAround(Player *player, int continueMotion)
{
    uint16_t input = player->buttonsHeld;
    if ((input & player->backButton) == 0 || (input & player->skateButton) != 0)
        return 0;
    if (continueMotion && player->actionStep < 2)
        return 0;
    player->action = 2;
    if (continueMotion) {
        if (player->animation == 1)
            PLAYER_DATA(player)->action.state.halfword = 5;
        else
            PLAYER_DATA(player)->action.state.halfword = 2;
    } else {
        PLAYER_DATA(player)->action.state.halfword = 0;
    }
    player->weaponFireFlags &= 0x3f38;
    player->previousTurnQuarter = player->turnQuarter;
    player->turnQuarter = 2;
    return 1;
}

/* 0x800CA684 */
int TryStartPlayerAction01Backward(Player *player)
{
    uint16_t input = player->buttonsHeld;
    if ((input & player->backButton) == 0 || (input & player->skateButton) == 0)
        return 0;
    player->action = 1;
    PLAYER_DATA(player)->action.state.halfword = 0x100;
    return 1;
}

/* 0x800CABA8 */
int TryStartPlayerStandingJump(Player *player)
{
    if ((player->buttonsPressed & player->jumpButton) != 0 || player->jumpQueued != 0) {
        player->action = 7;
        PLAYER_DATA(player)->action.state.halfword = 0;
        return 1;
    }
    return 0;
}

/* 0x800CAA84 */
int TryStartPlayerQuickTurn(Player *player, uint16_t mask)
{
    uint16_t input = player->buttonsHeld;
    int angle;
    if ((player->buttonsPressed & player->actionButton) == 0 || (input & mask) == 0 || player->actionStep > 5)
        return 0;
    if (player->action == 0) {
        angle = ratan2(-(int)(signed char)player->stick[2], -(int)(signed char)player->stick[3]) & ANGLE_MASK;
        if (((angle + 768) & ANGLE_MASK) < ANGLE_135)
            return 0;
        player->rotationOffset.heading = (int16_t)angle;
    }
    player->action = 5;
    PLAYER_DATA(player)->action.state.halfword = 0;
    player->previousMoveButtons =
        ((player->forwardButton | player->backButton) | (player->turnLeftButton | player->turnRightButton)) & input;
    ClearPlayerActionFlags(player);
    return 1;
}

/* 0x800CA280 */
void PlayerAction05_CheckInput(Player *player)
{
}

/* 0x800CA4B4 */
void PlayerAction10_CheckInput(Player *player)
{
}

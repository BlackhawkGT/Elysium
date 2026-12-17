#include "ps1_libgte.h"
#include "struct_copies.h"
#include "angles.h"
#include "player_damage_state.h"
#include "weapon.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "camera.h"
#include "collision_shape.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "main_disc.h"
#include "main_functions.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "player_pitch.h"
#include "sound_names.h"
#include "player_turn.h"

/* 0x800C6224 */
void PlayerAction04(Player *player)
{
    uint16_t buttons;
    buttons = player->buttonsHeld;
    if (player->actionStep == 0) {
        if ((signed char)player->slipping == 0) {
            *(int *)&player->velocity = 0;
            player->velocity.z = 0;
            *(int *)&player->addedVelocity = 0;
            player->addedVelocity.z = 0;
        }
        *(short *)&player->skating = 0;
        player->turnAcceleration = 0;
        player->actionStep++;
    }
    if ((player->weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN)) == 0) {
        if ((player->stick[0] < 0 ? -player->stick[0] : player->stick[0]) >= 56) {
            /* Both stick directions pick the same animation. */
            if (player->stick[0] > 0) {
                SetEntityAnimation(player, 3, 0, 0);
            } else {
                SetEntityAnimation(player, 3, 0, 0);
            }
        } else {
            SetEntityAnimation(player, 0, 0, 0);
        }
    } else if ((player->weaponFireFlags & PLAYER_FIRING_MAIN) != 0) {
        SetEntityAnimation(player, ChoosePlayerMotion112(player), 0, 0);
    } else {
        SetEntityAnimation(player, ChoosePlayerMotion96(player), 0, 0);
    }
    if ((buttons & player->skateButton) != 0) {
        TurnPlayerWithStick(player, 2, 32, 0);
    } else {
        TurnPlayerWithStick(player, 4, 96, 0);
    }
    DampenPlayerVelocity(player, 16);
    if (((signed char)player->animationEvents & PLAYER_CUE_FOOTSTEP) != 0) {
        if ((signed char)player->underwater != 0) {
            SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
        }
        PlaySoundAtPlayer(SOUND_PLAYER_STEP);
    }
}

/* 0x800C99B0 */
void PlayerAction02_CheckInput(Player *player)
{
    uint16_t buttons;
    uint16_t pressed;
    uint16_t sideButtons;
    if (player->actionStep > 5)
        return;
    if ((signed char)player->turnQuarter != 0) {
        if (SelectPlayerStateFromInputFlags(player, 1) != 0)
            return;
    } else {
        if (SelectPlayerStateFromInputFlags(player, 0) != 0)
            return;
    }
    buttons = player->buttonsHeld;
    pressed = player->buttonsPressed;
    switch ((signed char)player->turnQuarter) {
        case 0:
            if ((player->mainWeaponButton | player->specialWeaponButton) & buttons) {
                TryFirePlayerWeapons(player, 1);
                TryTargetWithSpecialButton(player);
            }
            if ((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) {
                if (TryStartPlayerMovingJump(player) != 0)
                    return;
                if ((buttons & player->skateButton) == 0) {
                    if (buttons & player->forwardButton)
                        return;
                    if (TryStartTurnAround(player, 0) != 0)
                        return;
                    if (TryStartTurnLeft(player, 1) != 0)
                        return;
                    if (TryStartTurnRight(player, 1) != 0)
                        return;
                } else if (buttons & player->forwardButton) {
                    player->action = 1;
                    PLAYER_START_ACTION_STEP(player, 0);
                    return;
                }
            }
            RotatePlayerVelocity(player, 0, 1);
            player->action = 0;
            PLAYER_START_ACTION_STEP(player, 0);
            player->upperBodyTurn = 0;
            player->upperBodyTurnTarget = 0;
            ClearPlayerActionFlags(player);
            return;
        case 1:
            if (((player->mainWeaponButton | player->specialWeaponButton) & pressed) && player->carryFlags == 0 &&
                IsFireButtonHeldForWeapon(player) != 0) {
                if (pressed & player->mainWeaponButton)
                    player->weaponFireFlags |= PLAYER_MAIN_FIRE_QUEUED;
                else
                    player->weaponFireFlags |= PLAYER_SPECIAL_FIRE_QUEUED;
                break;
            }
            if ((player->mainWeaponButton | player->specialWeaponButton) & buttons) {
                TryFirePlayerWeapons(player, 1);
                TryTargetWithSpecialButton(player);
            }
            if ((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) {
                sideButtons = player->turnLeftButton | player->turnRightButton;
                if ((sideButtons & buttons) != sideButtons) {
                    if (TryStartPlayerMovingJump(player) != 0)
                        return;
                    if (TryStartPlayerQuickTurn(player, player->turnLeftButton) != 0)
                        return;
                    if ((buttons & player->skateButton) == 0) {
                        if (TryStartMoveForward(player, 1) != 0)
                            return;
                        if (TryStartTurnAround(player, 1) != 0)
                            return;
                        if (TryStartTurnRight(player, 0) != 0)
                            return;
                        if (buttons & player->turnLeftButton)
                            return;
                        break;
                    }
                }
            }
            break;
        case 2:
            if ((player->mainWeaponButton | player->specialWeaponButton) & pressed) {
                if (player->carryFlags == 0) {
                    if (pressed & player->mainWeaponButton) {
                        player->weaponFireFlags |= PLAYER_MAIN_FIRE_QUEUED;
                        break;
                    }
                    if (HasPlayerCounterReachedLimit(player) != 0) {
                        player->weaponFireFlags |= PLAYER_SPECIAL_FIRE_QUEUED;
                        if (player->currentSpecialWeapon != WEAPON_SHIELD_ARM)
                            break;
                    }
                } else if (pressed & player->specialWeaponButton) {
                    player->carryFlags |= PLAYER_THROW_QUEUED;
                    break;
                }
            }
            if ((player->mainWeaponButton | player->specialWeaponButton) & buttons)
                TryTargetWithSpecialButton(player);
            if ((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) {
                if (TryStartPlayerMovingJump(player) != 0)
                    return;
                if (TryStartPlayerQuickTurn(player, player->backButton) != 0)
                    return;
                if ((buttons & player->skateButton) == 0) {
                    if (buttons & player->backButton)
                        return;
                    if (player->actionStep >= 6)
                        return;
                    if (TryStartMoveForward(player, 0) != 0)
                        return;
                    if (TryStartTurnLeft(player, 1) != 0)
                        return;
                    if (TryStartTurnRight(player, 1) != 0)
                        return;
                    break;
                }
            }
            break;
        case 3:
            if (((player->mainWeaponButton | player->specialWeaponButton) & pressed) && player->carryFlags == 0 &&
                IsFireButtonHeldForWeapon(player) != 0) {
                if (pressed & player->mainWeaponButton)
                    player->weaponFireFlags |= PLAYER_MAIN_FIRE_QUEUED;
                else
                    player->weaponFireFlags |= PLAYER_SPECIAL_FIRE_QUEUED;
                break;
            }
            if ((player->mainWeaponButton | player->specialWeaponButton) & buttons) {
                TryFirePlayerWeapons(player, 1);
                TryTargetWithSpecialButton(player);
            }
            if ((MOVEMENT_BUTTONS(player) | player->jumpButton) & buttons) {
                sideButtons = player->turnLeftButton | player->turnRightButton;
                if ((sideButtons & buttons) != sideButtons) {
                    if (TryStartPlayerMovingJump(player) != 0)
                        return;
                    if (TryStartPlayerQuickTurn(player, player->turnRightButton) != 0)
                        return;
                    if ((buttons & player->skateButton) == 0) {
                        if (TryStartMoveForward(player, 1) != 0)
                            return;
                        if (TryStartTurnAround(player, 1) != 0)
                            return;
                        if (TryStartTurnLeft(player, 0) != 0)
                            return;
                        if (buttons & player->turnRightButton)
                            return;
                    }
                }
            }
            break;
    }
    player->actionStep = 6;
}

/* 0x800C6910 */
void PlayerAction08(Player *player)
{
    uint16_t buttons;
    int direction;
    buttons = player->buttonsHeld;
    switch (player->actionStep) {
        case 0:
            player->previousAnimation = player->animation;
            player->airborne = 1;
            player->jumpQueued = 0;
            player->rotationOffset.heading =
                ratan2(-(int)(signed char)player->stick[2], -(int)(signed char)player->stick[3]) & ANGLE_MASK;
            player->velocity.x = 0;
            if ((signed char)player->underwater == 0) {
                player->velocity.z = -512;
            } else if (player->velocity.z < -512) {
                player->velocity.z = -512;
            }
            if ((signed char)player->drag != 0) {
                player->velocity.z -= player->velocity.z * (signed char)player->drag >> 6;
            }
            if (player->carryFlags == 0) {
                player->velocity.y = -800;
            } else {
                player->velocity.y = -640;
            }
            player->addedVelocity.y = 0;
            if ((signed char)player->slowdown != 0) {
                if ((signed char)player->maxSinkDepth > 48) {
                    player->velocity.y >>= 1;
                } else {
                    player->velocity.y = player->velocity.y * 3 >> 2;
                }
            }
            if ((signed char)player->underwater != 0) {
                player->velocity.y = player->velocity.y * 5 >> 2;
            }
            if (player->collisionShape->maxY != 0) {
                player->velocity.z = player->velocity.z * ((player->collisionShape->maxY >> 2) + 16) >> 4;
            }
            UpdateWeaponEnergyFlags(player);
            SetEntityAnimation(player, 0x14, 0, 1);
            MovePlayerWithStick(player, 1);
            if ((signed char)player->underwater != 0) {
                SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
            }
            PlaySoundAtPlayer(SOUND_PLAYER_JUMP);
            player->actionStep += 2;
            break;
        case 1:
        case 2:
            if ((buttons & player->jumpButton) != 0) {
                GetPlayerActionButtons(player, 0);
                if (player->velocity.y >= 0) {
                    SetEntityAnimation(player, 0x15, 0, 1);
                    player->actionStep += 3;
                }
            } else {
                player->actionStep++;
            }
            MovePlayerWithStick(player, 1);
            break;
        case 3:
            if (-player->velocity.y > 576) {
                GetPlayerActionButtons(player, 1);
            } else {
                SetEntityAnimation(player, 0x15, 0, 1);
                player->velocity.y = 0;
                player->actionStep += 2;
            }
            MovePlayerWithStick(player, 1);
            break;
        case 4:
            SetEntityAnimation(player, 0x15, 0, 1);
            if (ShouldStopFiringOnLanding(player) != 0) {
                player->weaponFireFlags &= 0xff38;
                if ((player->carryFlags & PLAYER_THROWING) == 0) {
                    SetSecondaryAnimationSequence(player, 0, 0x15, 0);
                }
            }
            player->jumpQueued = 0;
            player->actionStep++;
        case 5:
            GetPlayerActionButtons(player, 2);
            MovePlayerWithStick(player, 1);
            break;
        case 6:
            if (player->animation == 0x13) {
                if ((signed char)player->animationPose == 0) {
                    SpawnGroundImpactRing(player, 0);
                }
            } else if ((signed char)player->animationPose == 2) {
                SpawnGroundImpactRing(player, 0);
            }
            if ((signed char)player->animationStatus == -1) {
                player->lockOnBlocked = 0;
                direction = (player->rotationOffset.heading + ANGLE_45) & ANGLE_MASK;
                if (direction < ANGLE_180) {
                    if (direction > ANGLE_90) {
                        player->turnQuarter = 1;
                    } else {
                        player->turnQuarter = 0;
                    }
                } else if (direction > ANGLE_270) {
                    player->turnQuarter = 3;
                } else {
                    player->turnQuarter = 2;
                }
                switch ((signed char)player->turnQuarter) {
                    case 0:
                        if ((buttons & player->skateButton) == 0 &&
                            ((player->turnLeftButton | player->turnRightButton | player->forwardButton) & buttons) !=
                                0) {
                            goto useDefault;
                        }
                        SetEntityAnimation(player, 0x2a, 0, 0);
                        if ((signed char)player->slipping == 0) {
                            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
                            player->velocity.z = 0;
                            PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
                            player->addedVelocity.z = 0;
                        }
                        player->upperBodyTurnTarget = 0;
                        player->actionStep++;
                        return;
                    case 1:
                        if ((buttons & player->skateButton) == 0 &&
                            ((player->forwardButton | player->backButton | player->turnLeftButton) & buttons) != 0) {
                            goto useDefault;
                        }
                        if ((player->carryFlags & 3) != 0) {
                            player->noLean = 1;
                            goto useDefault;
                        }
                        SetEntityAnimation(player, 0x2b, 0, 0);
                        if ((signed char)player->slipping == 0) {
                            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
                            player->velocity.z = 0;
                            PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
                            player->addedVelocity.z = 0;
                        }
                        player->upperBodyTurnTarget = 0;
                        player->actionStep++;
                        return;
                    case 2:
                        if ((buttons & player->skateButton) == 0 &&
                            ((player->turnLeftButton | player->turnRightButton | player->backButton) & buttons) != 0) {
                            goto useDefault;
                        }
                        SetEntityAnimation(player, 0x2d, 0, 0);
                        if ((signed char)player->slipping == 0) {
                            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
                            player->velocity.z = 0;
                            PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
                            player->addedVelocity.z = 0;
                        }
                        player->actionStep++;
                        return;
                    case 3:
                        if ((buttons & player->skateButton) == 0 &&
                            ((player->forwardButton | player->backButton | player->turnRightButton) & buttons) != 0) {
                            goto useDefault;
                        }
                        if ((player->carryFlags & 3) != 0) {
                            player->noLean = 1;
                            goto useDefault;
                        }
                        SetEntityAnimation(player, 0x2c, 0, 0);
                        if ((signed char)player->slipping == 0) {
                            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
                            player->velocity.z = 0;
                            PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
                            player->addedVelocity.z = 0;
                        }
                        player->upperBodyTurnTarget = 0;
                        player->actionStep++;
                        return;
                    default:
                    useDefault:
                        player->velocity.y = 0;
                        player->action = 2;
                        PLAYER_START_ACTION_STEP(player, 3);
                        SetEntityAnimation(player, 0x17, 0, 0);
                        return;
                }
            } else {
                DampenPlayerVelocity(player, 16);
            }
            break;
        case 7:
            if ((signed char)player->animationStatus == -1 ||
                ((signed char)player->turnQuarter == 2 &&
                 (signed char)player->animationPose > ((player->rotationOffset.heading & ANGLE_MASK) >> 10))) {
                RotatePlayerVelocity(player, 0, 1);
                player->action = 0;
                PLAYER_START_ACTION_STEP(player, 0);
                player->lockOnBlocked = 0;
                player->rotationOffset.heading = 0;
                player->turnQuarter = 0;
                player->turnSpeed = 0;
                player->noLean = 0;
                UpdateWeaponEnergyFlags(player);
                SetEntityAnimation(player, 0, 0, 0);
            }
            break;
    }
}

/* 0x800CBA54 */
void SetPlayerFirePose(Player *player, short pose)
{
    player->weaponFireFlags &= 0xff38;
    switch (pose) {
        case 0:
            player->weaponFireFlags |= 0x86;
            return;
        case 1:
            player->weaponFireFlags |= PLAYER_FIRING_MAIN;
            return;
        case 2:
            player->weaponFireFlags |= 0x45;
            return;
        case 3:
            player->weaponFireFlags |= PLAYER_FIRING_SPECIAL;
            return;
        case 4:
            player->weaponFireFlags |= 0x86;
            player->secondaryAnimation = ChoosePlayerMotion112(player);
            break;
        case 5:
            player->weaponFireFlags |= PLAYER_FIRING_MAIN;
            player->secondaryAnimation = ChoosePlayerMotion112(player);
            break;
        case 6:
            player->weaponFireFlags |= 0x45;
            player->secondaryAnimation = ChoosePlayerMotion96(player);
            break;
        case 7:
            player->weaponFireFlags |= PLAYER_FIRING_SPECIAL;
            player->secondaryAnimation = ChoosePlayerMotion96(player);
            break;
    }
    PLAYER_DATA(player)->fire.state.halfword = 0;
    player->previousSecondaryAnimation = 0;
    player->secondaryPose = 0;
    if ((player->weaponFireFlags & PLAYER_FIRE_UPPER_BODY_ONLY) == 0 &&
        player->animation == player->previousAnimation) {
        SetEntityAnimation(player, player->secondaryAnimation, 0, 1);
    }
}

/* 0x800C4900 */
void UpdatePlayerFreeState(Player *player)
{
    uint16_t buttons;
    short velocity[3];
    int collision;
    int step;
    Model *model;
    int firing;
    buttons = player->buttonsHeld;
    player->previousPosition = player->position.coordinates;
    *(EntityFacing *)&player->previousRotation = *(EntityFacing *)&player->rotation;
    player->previousAnimation = player->animation;
    player->previousSecondaryAnimation = player->secondaryAnimation;
    player->wasAirborne = player->airborne;
    player->wasOnEntity = player->onEntity;
    if ((player->invincible | player->talking) == 0) {
        player->engineFlags |= ENGINE_UPDATE | ENGINE_DRAW;
        ProcessPlayerHitsAndStatus(player);
    } else if ((signed char)player->invincible > 0) {
        if ((signed char)--player->invincibleTimer < 0) {
            player->engineFlags |= ENGINE_UPDATE | ENGINE_DRAW;
            player->invincible = 0;
        } else if ((signed char)player->invincible == 1 && (player->invincibleTimer & 2)) {
            player->engineFlags &= ~ENGINE_DRAW;
        } else {
            player->engineFlags |= ENGINE_UPDATE | ENGINE_DRAW;
        }
    } else {
        player->engineFlags |= ENGINE_UPDATE | ENGINE_DRAW;
    }
    if (((buttons & player->specialWeaponButton) && g_specialWeaponAutoLockOn != 0) ||
        ((buttons & player->mainWeaponButton) && g_mainWeaponAutoLockOn != 0)) {
        if (buttons & player->specialWeaponButton) {
            if (!(player->weaponFireFlags & PLAYER_FIRING_SPECIAL)) {
                player->aimFlags = 9;
            }
        } else if (!(player->weaponFireFlags & PLAYER_FIRING_MAIN) && player->carryFlags == 0) {
            player->aimFlags = 10;
        }
        player->aimHoldTimer = 8;
    } else if ((player->aimFlags & 3) && !(player->carryFlags & PLAYER_THROWING)) {
        if (--player->aimHoldTimer < 0) {
            player->aimHoldTimer = 0;
            player->levelPitch = 1;
            if (player->aimFlags & 4) {
                player->aimFlags = 0;
            }
        }
    }
    if (player->buttonsReleased & player->lockOnButton) {
        player->levelPitch = 1;
    }
    if ((buttons & player->lockOnButton) != 0 || (player->aimFlags & 3) != 0) {
        if (player->lockOnIndex != 0 && player->lockOnBlocked == 0) {
            if (player->lockOnIndex == player->previousLockOnIndex) {
                if ((signed char)player->lockOnFrames < 64) {
                    player->lockOnFrames++;
                }
            } else {
                player->lockOnFrames = 0;
            }
            player->levelPitch = 0;
            TrackPlayerLockOnTarget(player);
        } else {
            player->lockOnFrames = 0;
            if (player->levelPitch != 0) {
                EasePlayerPitchToZero(player);
            }
            ResolvePlayerTargetEntity(player);
        }
        player->lockOnHoldTimer = 12;
    } else {
        if (player->levelPitch != 0) {
            EasePlayerPitchToZero(player);
        } else {
            player->rotation.pitch =
                (short)LimitAngleStepTo512(player, g_cameraState.lookPitch, player->rotation.pitch, 32);
        }
        ResolvePlayerTargetEntity(player);
        if (player->lockOnHoldTimer != 0 && --player->lockOnHoldTimer == 0) {
            player->previousLockOnIndex = 0;
            player->lastLockOnTarget = 0;
        }
        player->lockOnFrames = 0;
    }
    if ((player->buttonsHeld & player->levelPitchButton) != 0 ||
        ((player->buttonsHeld & player->lockOnButton) != 0 && player->lockOnTarget == 0)) {
        if ((player->aimFlags & 8) == 0) {
            player->levelPitch = 1;
        }
    } else {
        if ((*(uint8_t *)&player->controllerType) == 7 && IsGameFlagSet(FLAG_IN_RACE) == 0 &&
            player->lockOnTarget == 0 && !(player->buttonsHeld & player->lookButton)) {
            step = (player->stick[1] < 0 ? -player->stick[1] : player->stick[1]) - 56;
            if (step >= 0) {
                step = (step * step >> 7) + 1;
                player->levelPitch = 0;
                if (step > 64) {
                    step = 64;
                }
                if (PitchPlayerWithStick(player, step, step) != 0) {
                    Camera *camera = &g_cameraState;
                    camera->lookPitch = LimitAngleStepTo512(player, player->rotation.pitch, camera->lookPitch, step);
                }
            }
        }
    }
    player->specialWeaponFiring = 0;
    firing = player->weaponFireFlags & (PLAYER_FIRING_MAIN | PLAYER_FIRING_SPECIAL);
    player->specialWeaponInUse = 0;
    if (firing) {
        if (firing & PLAYER_FIRING_MAIN) {
            FireMainWeapon(player);
        } else {
            FireSpecialWeapon(player);
        }
    }
    UpdateSpecialWeaponEnergy(player);
    if (player->carryFlags & PLAYER_THROWING) {
        RunPlayerMotion49Sequence(player);
    }
    g_playerActionInputChecks[player->action](player);
    g_playerActions[player->action](player);
    if (!(player->weaponFireFlags &
          (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) &&
        HasPlayerCounterReachedLimit(player) != 0 && player->currentSpecialWeapon == WEAPON_SHIELD_ARM &&
        (buttons & player->specialWeaponButton) && player->life >= 0 && player->action != 15) {
        if (player->specialWeaponActive == 0 && (model = CreateCommonModel()) != 0) {
            model->flags = 1;
            model->type = 0xe;
            model->spawnFlags |= 5;
            model->variant = 0;
            player->specialWeaponActive = 1;
        } else {
            player->specialWeaponActive &= 0xef;
        }
    } else {
        if ((player->buttonsReleased & player->specialWeaponButton) && (player->specialWeaponActive & 0xf) > 1 &&
            (model = CreateCommonModel()) != 0) {
            model->flags = 1;
            model->type = 0x17;
            model->spawnFlags |= 5;
            model->variant = 0;
            model->spawn.settings.spawnSetting = (player->specialWeaponActive & 0xf) - 1;
            model->position.components.x.value = player->partPositions[0].x * 65536;
            model->position.components.y.value = player->partPositions[0].y * 65536;
            model->position.components.z.value = player->partPositions[0].z * 65536;
        }
        player->specialWeaponActive = 0;
    }
    velocity[0] = player->velocity.x + player->addedVelocity.x;
    velocity[1] = player->velocity.y + player->addedVelocity.y;
    velocity[2] = player->velocity.z + player->addedVelocity.z;
    g_originalStackWriter = WRITER_PLAYER_MOVE; /* original stack */
    if (g_eventSceneFlags != 0) {
        MoveEntityLocalWithoutExtraTurn(player, velocity[0], velocity[1], velocity[2]);
    } else {
        step = 16 - (signed char)player->slowdown;
        if ((signed char)player->underwater != 0) {
            if (player->velocity.y > 320) {
                player->velocity.y = 320;
            }
            if (((player->shoes == 1 && (signed char)player->underwater == 0) ||
                 (player->shoes == 2 && (signed char)player->underwater != 0)) &&
                (player->action == 3 || player->action == 9)) {
                MoveEntityLocalWithoutExtraTurn(player, (short)(velocity[0] * step >> 4), (short)(velocity[1] >> 1),
                                                (short)(velocity[2] * step >> 4));
            } else {
                MoveEntityLocalWithoutExtraTurn(player, (short)(velocity[0] * step >> 5), (short)(velocity[1] >> 1),
                                                (short)(velocity[2] * step >> 5));
            }
        } else {
            MoveEntityLocalWithoutExtraTurn(player, (short)(velocity[0] * step >> 4), velocity[1],
                                            (short)(velocity[2] * step >> 4));
        }
    }
    player->slowdown = 0;
    collision = MoveEntityWithMapCollision((struct EntityBody *)player) | player->entityCollision;
    g_originalStackWriter = 0; /* original stack */
    player->mapCollision = collision;
    if ((signed char)player->airborne == 1 && (collision & COLLISION_CEILING) &&
        (player->action == 7 || player->action == 8) && player->actionStep < 4) {
        SetEntityAnimation(player, 0x15, 0, 1);
        player->actionStep = 4;
        player->velocity.y = 0;
        player->addedVelocity.y = 0;
        player->acceleration.y = 0;
    }
    if ((collision & COLLISION_WALL) && player->action == 3 && player->actionStep > 3 && player->actionStep < 7) {
        player->velocity.z = -640;
        if ((signed char)player->drag > 0) {
            player->velocity.z -= (signed char)player->drag * player->velocity.z >> 6;
        }
    }
    player->bodyHit.hit.flags = 0;
    QueueCollisionBody(player);
}

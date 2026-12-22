#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "camera.h"
#include "colors.h"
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
#include "input_buttons_functions.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_hit_views.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "player_weapon_fire_tables.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon.h"
#include "weapon_records.h"
#include "world_units.h"
#include "yosyonke_gallery.h"

/* 0x800C47F4 */
void StartPlayerControl(Player *player)
{
    PLAYER_START_STATE(player, PLAYER_STATE_FREE);
    *(uint32_t *)&player->velocity = 0;
    player->engineFlags |= ENGINE_UPDATE | ENGINE_DRAW;
    *(uint32_t *)&player->velocity.z = 0;
    *(uint32_t *)&player->addedVelocity = 0;
    *(uint32_t *)&player->addedVelocity.z = 0;
    player->previousAnimation = ANIMATION_NONE;
    player->animation = 0xff;
    player->mouthSequence.number = -1;
    player->eyeSequence.number = -1;
    player->slowdown = 0;
    player->slipping = 0;
    player->underwater = 0;
    player->drag = 0;
    player->secondaryAnimationParts = 0;
    player->noLean = 0;
    player->controlLock = 0;
    player->levelPitch = 0;
    player->lockOnBlocked = 0;
    player->jumpQueued = 0;
    player->liftJumpBoost = 0;
    player->specialWeaponFiring = 0;
    player->specialWeaponInUse = 0;
    ResetPlayerMotionFields(player);
    UpdateWeaponEnergyFlags(player);
    player->bodyHit.hit.flags = 0;
    player->hitSphere.hit.flags = 0;
    player->tint = COLOR_NEUTRAL;
    player->appliedTint = 0xffffffff;
    player->recentDamage = 0;
    player->recentHits = 0;
    LoadControllerButtonConfig(player);
    player->controllerType = g_controller0Type;
    SetPlayerMotionSequences(player, 0, 0);
    SetEntityAnimation(player, 0, 0, 1);
    SetSecondaryAnimationSequence(player, 0, 0, 0);
}

/* 0x800C7C68 */
void ClimbOrLetGoWhileHanging(Player *player)
{
    int pressed;
    pressed = player->buttonsPressed;
    if ((pressed & player->forwardButton) != 0 && player->actionStep == 2) {
        SetEntityAnimation(player, 0x42, 0, 0);
        player->actionStep++;
        return;
    }
    if ((pressed & player->backButton) != 0 || player->interactTarget == 0) {
        *(uint32_t *)&player->velocity = 0x300000;
        player->velocity.z = 42;
        player->wasAirborne = 1;
        player->airborne = 1;
        player->lockOnBlocked = 0;
        player->interactTarget = 0;
        UpdateWeaponEnergyFlags(player);
        SetEntityAnimation(player, 0x12, 0, 1);
        SetCameraMode(0);
        player->actionStep = 5;
    }
}

/* 0x800CE8B8 */
void FireHeldSpecialWeapon(Player *player)
{
    WeaponRecord *timing;
    int buttons;
    signed char phase;
    buttons = player->buttonsHeld;
    timing = &g_weaponRecords[(signed char)player->currentSpecialWeapon];
    phase = (signed char)player->firePhase;
    switch (phase) {
        case 0:
            if ((signed char)player->animationPose == timing->fireFrame) {
                player->firePhase += 2;
                player->weaponFireFlags |= PLAYER_SPECIAL_SHOT_RELEASED;
            }
            break;
        case 1:
            player->firePhase++;
            player->weaponFireFlags |= PLAYER_SPECIAL_SHOT_RELEASED;
            break;
        case 2:
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_SHOT_RELEASED | PLAYER_MAIN_SHOT_RELEASED);
            if ((buttons & player->specialWeaponButton) == 0 ||
                player->specialWeaponEnergy < player->specialWeaponShotCost) {
                player->firePhase++;
            } else if ((signed char)player->animationPose >= timing->endFireFrame) {
                player->firePhase++;
            } else if ((signed char)player->animationPose >= timing->rapidFireBaseFrame + 2) {
                SetPrimaryAnimationSequence(player, player->animation, timing->rapidFireBaseFrame);
            }
            break;
        case 3:
            SetPrimaryAnimationSequence(player, player->animation, timing->endFireFrame);
            player->firePhase++;
            break;
        case 4:
            if ((signed char)player->animationStatus == -1) {
                player->weaponFireFlags &= 0x3f38;
            }
            break;
    }
    if ((signed char)player->slipping == 0) {
        player->velocity.x = 0;
        player->velocity.z = 0;
    }
}

/* 0x800CADA0 */
uint32_t TryStartPlayerKnockbackRecovery(Player *player)
{
    uint16_t held;
    held = player->buttonsHeld;
    if ((held & player->jumpButton) != 0) {
        player->action = 10;
        if ((player->rotationOffset.heading + (uint16_t)(player->velocity.z < 0) * ANGLE_180 & ANGLE_MASK) >
            ANGLE_180) {
            PLAYER_START_ACTION_STEP(player, 0x200);
        } else {
            PLAYER_START_ACTION_STEP(player, 0x300);
        }
        SetPlayerMotionSequences(player, 0, 0);
        return 1;
    }
    if ((held & (player->turnLeftButton | player->turnRightButton)) != 0 &&
        (held & (player->turnLeftButton | player->turnRightButton)) !=
            (player->turnLeftButton | player->turnRightButton)) {
        player->action = 10;
        if ((held & player->turnLeftButton) != 0) {
            PLAYER_START_ACTION_STEP(player, 0x200);
        } else {
            PLAYER_START_ACTION_STEP(player, 0x300);
        }
        SetPlayerMotionSequences(player, 0, 0);
        return 1;
    }
    if ((held & (player->stepLeftButton | player->stepRightButton)) != 0 &&
        (held & (player->stepLeftButton | player->stepRightButton)) !=
            (player->stepLeftButton | player->stepRightButton)) {
        player->action = 10;
        if ((held & player->stepLeftButton) != 0) {
            PLAYER_START_ACTION_STEP(player, 0x200);
        } else {
            PLAYER_START_ACTION_STEP(player, 0x300);
        }
        SetPlayerMotionSequences(player, 0, 0);
        return 1;
    }
    return 0;
}

/* 0x800CBB9C */
int HasReachedWeaponFireFrame(Player *player)
{
    int fireMode;
    signed char weapon;
    fireMode = player->weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN);
    if (fireMode == 0)
        goto reached;
    if (fireMode == PLAYER_FIRING_SPECIAL) {
        weapon = player->currentSpecialWeapon;
        if (weapon != 0 && (signed char)player->secondaryPose > g_weaponRecords[weapon].fireFrame)
            goto reached;
    }
    if (fireMode == PLAYER_FIRING_MAIN &&
        (signed char)player->secondaryPose > g_weaponRecords[(signed char)player->currentMainWeapon].fireFrame) {
    reached:
        return 1;
    }
    return 0;
}

/* 0x800CD0EC */
uint32_t SteerPlayerWithStickAndAnimate(Player *player, int acceleration, int maxSpeed, int animate)
{
    int stickX;
    int turnInput;
    uint32_t turned;
    stickX = (signed char)player->stick[0];
    turned = 0;
    if (stickX < 0 ? -stickX >= 56 : stickX >= 56) {
        turnInput = stickX;
        turned = AcceleratePlayerTurn(player, acceleration, maxSpeed, turnInput);
        if (animate != 0) {
            /* Both stick directions pick the same animation. */
            if (turnInput < 0) {
                SetEntityAnimation(player, 3, 0, 0);
            } else {
                SetEntityAnimation(player, 3, 0, 0);
            }
        }
    } else {
        if (animate != 0) {
            SetEntityAnimation(player, 0, 0, 0);
        }
        player->turnSpeed = 0;
        player->upperBodyTurnTarget = 0;
    }
    return turned;
}

/* 0x800CEA2C */
void SwingBladeArm(Player *player)
{
    int phase;
    int pressed;
    int weapon;
    WeaponRecord *timing;
    phase = (signed char)player->firePhase;
    pressed = player->buttonsPressed;
    weapon = (signed char)player->currentSpecialWeapon;
    timing = &g_weaponRecords[weapon];
    switch (phase) {
        case 0:
            if ((signed char)player->animationPose == timing->fireFrame) {
                player->weaponFireFlags |= PLAYER_SPECIAL_SHOT_RELEASED;
                player->specialWeaponFiring = 1;
                player->firePhase++;
            } else {
                player->velocity.z = -512;
            }
            break;
        case 1:
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_SHOT_RELEASED | PLAYER_MAIN_SHOT_RELEASED);
            player->specialWeaponFiring = 1;
            player->firePhase++;
            break;
        case 2:
            player->specialWeaponFiring = 1;
            if ((signed char)player->animationStatus == -1) {
                SetPrimaryAnimationSequence(player, 0x61, 0);
                player->firePhase += 6;
            } else if ((pressed & player->specialWeaponButton) != 0) {
                if ((signed char)player->weaponLevels[weapon][STAT_ENERGY] >= 3) {
                    player->firePhase++;
                } else {
                    short energy = player->specialWeaponEnergy;
                    int cost = player->specialWeaponShotCost;
                    if (energy >= cost) {
                        player->specialWeaponEnergy = energy - cost;
                        player->firePhase++;
                    }
                }
            }
            break;
        case 3:
            player->specialWeaponFiring = 1;
            if ((signed char)player->animationStatus == -1) {
                SetPrimaryAnimationSequence(player, 0x62, 0);
                player->velocity.z = -320;
                player->invincible = 2;
                player->invincibleTimer = 24;
                player->firePhase++;
            }
            break;
        case 4:
            player->specialWeaponFiring = 2;
            if ((signed char)player->animationPose == 5) {
                PlaySoundAtPlayer(SOUND_PLAYER_JUMP);
                player->airborne = 1;
                player->velocity.y = -384;
                player->velocity.z = -640;
                player->firePhase++;
            }
            break;
        case 5:
            player->specialWeaponFiring = 2;
            if ((signed char)player->airborne == 0) {
                PlaySoundAtPlayer(SOUND_PLAYER_LAND);
                player->firePhase++;
            } else if ((signed char)player->animationStatus == -1) {
                player->firePhase += 2;
            }
            break;
        case 6:
            player->specialWeaponFiring = 2;
            if ((signed char)player->animationStatus == -1) {
                SetPrimaryAnimationSequence(player, 99, 0);
                if ((signed char)player->slipping == 0) {
                    player->velocity.z = 0;
                }
                player->firePhase += 3;
            }
            break;
        case 7:
            player->specialWeaponFiring = 2;
            if ((signed char)player->airborne == 0) {
                SetPrimaryAnimationSequence(player, 99, 0);
                PlaySoundAtPlayer(SOUND_PLAYER_LAND);
                if ((signed char)player->slipping == 0) {
                    player->velocity.z = 0;
                }
                player->firePhase += 2;
            }
            break;
        case 8:
            player->specialWeaponFiring = 1;
            if ((signed char)player->animationPose > 0) {
                if ((signed char)player->slipping == 0) {
                    player->velocity.z = 0;
                }
                player->firePhase++;
            }
            break;
        case 9:
            if ((signed char)player->animationStatus == -1) {
                player->weaponFireFlags &= 0x3f38;
                player->airborne = 0;
            }
            break;
    }
    if ((signed char)player->airborne != 0) {
        player->velocity.y += 48;
    } else if ((signed char)player->slipping == 0 && player->velocity.z < 0) {
        player->velocity.z += 32;
    }
}

/* 0x800C7564 */
void PlayerAction09(Player *player)
{
    int buttons;
    int forwardButton;

    buttons = player->buttonsHeld;
    switch (player->actionStep) {
        case 0:
            player->previousAnimation = player->animation;
            player->airborne = 1;
            forwardButton = player->forwardButton;
            if ((buttons & (forwardButton | player->backButton)) != 0) {
                if ((buttons & forwardButton) != 0) {
                    player->velocity.y = -736;
                    if ((signed char)player->underwater != 0) {
                        SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
                    }
                    PlaySoundAtPlayer(SOUND_PLAYER_JUMP);
                } else {
                    player->velocity.y = 0;
                }
            } else {
                player->velocity.y = -384;
                if ((signed char)player->underwater != 0) {
                    SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
                }
                PlaySoundAtPlayer(SOUND_PLAYER_JUMP);
            }

            StopSoundVoiceRange((int)(signed char)player->skateSound);
            PlaySoundAtPlayer(SOUND_JET_SKATES_STOP);
            ClearPlayerActionFlags(player);
            SetEntityAnimation(player, 0x3b, 0, 0);
            MovePlayerWithStick(player, 2);
            player->actionStep++;
            return;
        case 1:
            if ((signed char)player->animationStatus == -1) {
                SetEntityAnimation(player, 0x3c, 0, 0);
                player->actionStep++;
            }
        case 2:
            GetPlayerActionButtons(player, 0);
            MovePlayerWithStick(player, 2);
            return;
        case 3:
            if ((signed char)player->animationPose == 2) {
                SpawnGroundImpactRing(player, 0);
            }
            if ((buttons & player->skateButton) != 0) {
                if ((signed char)player->animationStatus != -1) {
                    return;
                }
                SetEntityAnimation(player, 0x3e, 0, 0);
                player->upperBodyTurnTarget = 0;
                player->action = 3;
                PLAYER_START_ACTION_STEP(player, 3);
                return;
            }
            player->actionStep++;
            return;
        case 4:
            if ((signed char)player->animationStatus == -1) {
                *(uint16_t *)&player->skating = 0;
                if ((buttons & player->forwardButton) != 0) {
                    SetEntityAnimation(player, 0x3f, 0, 0);
                } else {
                    player->upperBodyTurnTarget = 0;
                }
                player->action = 3;
                PLAYER_START_ACTION_STEP(player, 7);
            }
        default:
            return;
    }
}

/* 0x800CB410 */
void ApplyPlayerHitDamage(Player *player, uint32_t knockdownHits, uint32_t hits, int damage)
{
    int damageScale;
    int lifeLost;
    int died;
    int hitHeading;
    int turn;
    int turnAngle;
    Model *spark;
    PlayerHitOrigin *origin;
    damageScale = 4 - (player->armor >> 1);
    lifeLost = damage * damageScale >> 2;
    if (lifeLost == 0) {
        lifeLost = 1;
    }
    died = AdjustEntityLife(player, -lifeLost);
    player->recentDamage += lifeLost;
    player->recentHits++;
    if (player->recentDamage > damageScale * 4 + 16 || player->recentHits > 3 || (hits & knockdownHits) != 0 ||
        (signed char)player->airborne != 0 || died != 0) {
        player->action = 15;
        player->actionStep = 0;
    } else {
        if (player->action == 14 && player->actionStep < 2) {
            return;
        }
        player->action = 14;
        player->actionStep = 0;
    }
    if (player->bodyHit.hit.flags != 0) {
        hitHeading = ratan2(player->position.components.x.parts.units - player->bodyHit.fromX,
                            player->position.components.z.parts.units - player->bodyHit.fromZ);
    } else {
        origin = (PlayerHitOrigin *)&player->hitSphere.fromX;
        if (origin->fromHeading != 0) {
            hitHeading = player->hitSphere.fromX - ANGLE_180;
        } else {
            hitHeading = ratan2(player->position.components.x.parts.units - player->hitSphere.fromX,
                                player->position.components.z.parts.units - origin->fromZ);
        }
    }
    turn = player->rotation.heading - hitHeading;
    if (((turn - player->rotationOffset.heading) + ANGLE_90 & ANGLE_MASK) < ANGLE_180) {
        player->rotationOffset.heading = turn & ANGLE_MASK;
        player->actionPhase = 0;
    } else {
        player->rotationOffset.heading = turn + ANGLE_180 & ANGLE_MASK;
        player->actionPhase = 1;
    }
    turnAngle = player->rotationOffset.heading + ANGLE_45 & ANGLE_MASK;
    if (turnAngle < ANGLE_180) {
        if (turnAngle > ANGLE_90) {
            player->turnQuarter = 1;
        } else {
            player->turnQuarter = 0;
        }
    } else if (turnAngle > ANGLE_270) {
        player->turnQuarter = 3;
    } else {
        player->turnQuarter = 2;
    }
    player->upperBodyTurn = 0;
    player->upperBodyTurnTarget = 0;
    spark = CreateCommonModel();
    if (spark != 0) {
        spark->flags = 1;
        spark->type = 0xd;
        spark->spawnFlags |= 5;
        spark->variant = 0;
        spark->position.components.x.value = player->position.components.x.value;
        spark->position.components.y.value = player->position.components.y.value - WORLD_UNITS(88);
        spark->position.components.z.value = player->position.components.z.value;
        spark->spawn.values.spawnValue = 0;
        spark->spawn.values.spawnValue2 = hitHeading;
    }
}

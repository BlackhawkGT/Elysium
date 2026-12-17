#include "ps1_libgte.h"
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
#include "sound_names.h"
#include "player_turn.h"
#include "nino_zimmerman_scene.h"


/* 0x800C89DC */
void PlayerAction15(Player *player)
{
    int velocityZ;
    switch (player->actionStep) {
        case 0:
        case 1:
            LaunchPlayerUpward(player, 0);
            PlaySoundAtPlayer(SOUND_PLAYER_KNOCKED_INTO_AIR);
            StartVibration(0x501, 0x210ff);
            player->actionStep++;
            return;
        case 2:
            if ((signed char)player->airborne == 0) {
                if (player->actionPhase == 0)
                    SetEntityAnimation(player, 0x23, 0, 1);
                else
                    SetEntityAnimation(player, 0x27, 0, 1);
                *(uint32_t *)&player->addedVelocity = 0;
                player->addedVelocity.z = 0;
                SpawnGroundImpactRing(player, 1);
                PlaySoundAtPlayer(SOUND_PLAYER_KNOCKDOWN_LANDING);
                player->actionStep++;
                return;
            }
            if ((signed char)player->animationEvents == 1)
                player->actionStep += 3;
            GetPlayerActionButtons(player, 0);
            return;
        case 3:
            DampenPlayerVelocity(player, 16);
            if ((signed char)player->animationStatus == -1) {
                if (player->life >= 0) {
                    if (player->actionPhase == 0)
                        SetEntityAnimation(player, 0x25, 0, 1);
                    else
                        SetEntityAnimation(player, 0x29, 0, 1);
                }
                player->actionStep++;
            }
            return;
        case 4:
            if ((signed char)player->slipping == 0) {
                if (player->velocity.z > 0) {
                    player->velocity.z -= 64;
                    if (player->velocity.z < 0)
                        player->velocity.z = 0;
                } else {
                    player->velocity.z += 64;
                    if (player->velocity.z > 0)
                        player->velocity.z = 0;
                }
            }
            velocityZ = player->velocity.z;
            if (velocityZ == 0 || (signed char)player->slipping != 0) {
                if (player->life < 0) {
                    if (velocityZ != 0) {
                        DampenPlayerVelocity(player, 16);
                    } else {
                        player->state = PLAYER_STATE_DEFEATED;
                        player->action = 0;
                    }
                } else {
                    player->action = 8;
                    player->actionStep = 6;
                    SetPlayerMotionSequences(player, 0, 0);
                    player->recentDamage = 0;
                    player->recentHits = 0;
                    player->invincible = 1;
                    player->invincibleTimer = 64;
                }
            } else {
                SpawnPlayerFootDust(player);
            }
            return;
        case 5:
            if ((signed char)player->airborne == 0) {
                if (player->actionPhase == 0)
                    SetEntityAnimation(player, 0x24, 0, 1);
                else
                    SetEntityAnimation(player, 0x28, 0, 1);
                if ((signed char)player->helmet == 0)
                    AdjustEntityLife(player, -8);
                *(uint32_t *)&player->addedVelocity = 0;
                player->addedVelocity.z = 0;
                SpawnGroundImpactRing(player, 1);
                PlaySoundAtPlayer(SOUND_PLAYER_HARD_LANDING);
                player->actionStep++;
                return;
            }
            GetPlayerActionButtons(player, 0);
            return;
        case 6:
            DampenPlayerVelocity(player, 16);
            if ((signed char)player->animationStatus == -1) {
                if (player->life >= 0) {
                    if (player->actionPhase == 0)
                        SetEntityAnimation(player, 0x29, 0, 1);
                    else
                        SetEntityAnimation(player, 0x25, 0, 1);
                } else if (player->actionPhase == 0) {
                    SetEntityAnimation(player, 0x27, 0, 1);
                } else {
                    SetEntityAnimation(player, 0x23, 0, 1);
                }
                player->actionStep++;
            }
            return;
        case 7:
            if ((signed char)player->slipping == 0) {
                if (player->velocity.z > 0) {
                    player->velocity.z -= 64;
                    if (player->velocity.z < 0)
                        player->velocity.z = 0;
                } else {
                    player->velocity.z += 64;
                    if (player->velocity.z > 0)
                        player->velocity.z = 0;
                }
            }
            velocityZ = player->velocity.z;
            if (velocityZ == 0 || (signed char)player->slipping != 0) {
                if (player->life >= 0) {
                    player->action = 8;
                    player->actionStep = 6;
                    SetPlayerMotionSequences(player, 0, 0);
                    player->recentDamage = 0;
                    player->recentHits = 0;
                    player->invincible = 1;
                    player->invincibleTimer = 64;
                } else if (velocityZ != 0)
                    DampenPlayerVelocity(player, 16);
                else
                    player->actionStep++;
            } else {
                SpawnPlayerFootDust(player);
            }
            return;
        case 8:
            if ((signed char)player->animationStatus == -1) {
                player->state = PLAYER_STATE_DEFEATED;
                player->action = 0;
            }
            return;
    }
}

/* 0x800C7030 */
void MovePlayerWithStick(Player *player, int mode)
{
    short sideAcceleration;
    short acceleration;
    short sideLimit;
    short forwardLimit;
    int angle;
    if (mode == 2) {
        sideAcceleration = 8;
        acceleration = 24;
        sideLimit = 128;
        forwardLimit = 1024;
    } else {
        sideAcceleration = 8;
        sideLimit = 256;
        forwardLimit = 640;
        acceleration = ABS(player->velocity.z) > 512 ? 4 : 8;
    }
    if ((signed char)player->drag > 0) {
        forwardLimit -= forwardLimit * (signed char)player->drag >> 6;
    }
    if ((ABS((signed char)player->stick[2]) > ABS((signed char)player->stick[3])
             ? ABS((signed char)player->stick[2])
             : ABS((signed char)player->stick[3])) >= 104 &&
        (signed char)player->maxSinkDepth == 0) {
        angle = player->rotationOffset.heading - ratan2(-(signed char)player->stick[2], -(signed char)player->stick[3]);
        if ((player->weaponFireFlags & PLAYER_FIRING_SPECIAL) == 0 || (signed char)player->currentSpecialWeapon != 0) {
            if (ABS(player->velocity.x -= *((angle & ANGLE_MASK) * 2 + rcossin_tbl) * sideAcceleration >> 12) >
                sideLimit) {
                if (player->velocity.x > 0) {
                    player->velocity.x = sideLimit;
                } else {
                    player->velocity.x = -sideLimit;
                }
            }
            if (ABS(player->velocity.z -= *(rcossin_tbl + (angle & ANGLE_MASK) * 2 + 1) * acceleration >> 12) >
                forwardLimit) {
                if (player->velocity.z > 0) {
                    player->velocity.z = forwardLimit;
                } else {
                    player->velocity.z = -forwardLimit;
                }
            } else {
                forwardLimit = 640;
                if ((signed char)player->drag > 0) {
                    forwardLimit -= (signed char)player->drag * forwardLimit >> 6;
                }
                if (mode == 2) {
                    if (player->velocity.z > 0 && player->velocity.z < forwardLimit) {
                        player->velocity.z = forwardLimit;
                    }
                    if (player->velocity.z < 0 && player->velocity.z > -forwardLimit) {
                        player->velocity.z = -forwardLimit;
                    }
                }
            }
        } else if ((signed char)player->slipping == 0) {
            player->velocity.x = 0;
            player->velocity.z = 0;
        }
    }
    TurnPlayerWithStick(player, 4, 32, 1);
    ClampTurnOffsetTo400(player);
    if ((signed char)player->airborne == 0) {
        if ((signed char)player->slipping == 0) {
            player->velocity.x = 0;
        }
        player->velocity.y = 0;
        *(int *)&player->addedVelocity = 0;
        player->addedVelocity.z = 0;
        if ((player->carryFlags & PLAYER_THROWING) && player->interactTarget != 0) {
            player->carryFlags = 3;
            player->secondaryAnimation = 74;
            player->secondaryPose = 0;
        }
        switch (mode) {
            case 0:
                SetEntityAnimation(player, 0x13, 0, 1);
                player->action = 8;
                player->actionStep = 6;
                break;
            case 1:
                SetEntityAnimation(player, 0x16, 0, 1);
                player->action = 8;
                player->actionStep = 6;
                break;
            case 2:
                SetEntityAnimation(player, 0x3d, 0, 1);
                player->action = 9;
                player->actionStep = 3;
                break;
        }
        ClearPlayerActionFlags(player);
        PlaySoundAtPlayer(SOUND_PLAYER_LAND);
        if ((signed char)player->underwater != 0) {
            for (angle = 0; angle < 6; angle++) {
                SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
            }
        }
    }
}

/* 0x800C53A8 */
void PlayerAction01(Player *player)
{
    if (player->actionPhase == 0) {
        if ((signed char)player->slipping != 0 && player->velocity.z < -96) {
            player->velocity.z += 16;
        } else {
            player->velocity.z = -80;
        }
        PLAYER_DATA(player)->velocity.vector.packed.xy = 0;
        player->rotationOffset.heading =
            ratan2(-(signed char)player->stick[2], -(signed char)player->stick[3]) & ANGLE_MASK;
    } else {
        if ((signed char)player->slipping != 0 && player->velocity.z > 96) {
            player->velocity.z -= 16;
        } else {
            player->velocity.z = 80;
        }
        PLAYER_DATA(player)->velocity.vector.packed.xy = 0;
        player->rotationOffset.heading =
            ratan2((signed char)player->stick[2], (signed char)player->stick[3]) & ANGLE_MASK;
    }
    if (player->actionStep == 0) {
        player->upperBodyTurnTarget = -player->rotationOffset.heading;
        player->weaponFireFlags |= PLAYER_FIRE_UPPER_BODY_ONLY;
        player->actionStep = 1;
        PLAYER_DATA(player)->skating.state.halfword = 0;
        if ((player->weaponFireFlags &
             (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) != 0) {
            if ((player->weaponFireFlags & PLAYER_FIRING_SPECIAL) != 0) {
                SetEntityAnimation(player, 0x60, (signed char)player->secondaryPose, 0);
                return;
            }
            SetEntityAnimation(player, 0x70, (signed char)player->secondaryPose, 0);
            return;
        }
    }
    if ((player->weaponFireFlags &
         (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) == 0) {
        if (player->actionPhase == 0) {
            SetEntityAnimation(player, 2, 0, 0);
            TurnPlayerWithStick(player, 2, 32, 1);
        } else {
            SetEntityAnimation(player, 3, 0, 0);
            TurnPlayerWithStick(player, 4, 64, 1);
        }
        player->upperBodyTurnTarget += player->rotationOffset.heading;
        if (((signed char)player->animationEvents & PLAYER_CUE_FOOTSTEP) != 0) {
            if ((signed char)player->underwater != 0) {
                SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
            }
            PlaySoundAtPlayer(SOUND_PLAYER_STEP);
        }
    }
}

/* 0x800C652C */
void PlayerAction06(Player *player)
{
    uint16_t held;
    uint16_t sideButtons;
    held = player->buttonsHeld;
    if (player->actionStep == 0) {
        player->weaponFireFlags |= PLAYER_FIRE_UPPER_BODY_ONLY;
        player->actionStep = 1;
        player->turnQuarter = 0;
        player->rotationOffset.heading = 0;
        player->upperBodyTurn = 0;
        player->upperBodyTurnTarget = 0;
        PLAYER_DATA(player)->skating.state.halfword = 0;
    }
    sideButtons = player->turnLeftButton | player->turnRightButton;
    if ((sideButtons & held) != sideButtons) {
        if ((held & player->turnLeftButton) != 0) {
            SetEntityAnimation(player, 5, 0, 0);
            if ((signed char)player->slipping != 0 && player->velocity.x > 78)
                player->velocity.x -= 32;
            else
                player->velocity.x = 46;
        } else {
            SetEntityAnimation(player, 4, 0, 0);
            if ((signed char)player->slipping != 0 && player->velocity.x < -78)
                player->velocity.x += 32;
            else
                player->velocity.x = -46;
        }
        player->velocity.y = 0;
        player->velocity.z = 0;
        player->addedVelocity.y = 0;
        player->addedVelocity.z = 0;
    } else {
        PLAYER_DATA(player)->velocity.vector.words.xy = 0;
        player->velocity.z = 0;
        PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
        player->addedVelocity.z = 0;
    }
    if ((signed char)player->animationPose == 0)
        PlaySoundAtPlayer(SOUND_PLAYER_SIDESTEP);
}

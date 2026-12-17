#include "angles.h"
#include "animation_pose.h"
#include "camera.h"
#include "collision_shape.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "player_motion_helpers.h"
#include "sound_names.h"

/* 0x800C6654 */
void PlayerAction07(Player *player)
{
    uint16_t buttons = player->buttonsHeld;
    switch (player->actionStep) {
        case 0:
            player->turnQuarter = 0;
            player->rotationOffset.heading = 0;
            player->velocity.y = 0;
            player->addedVelocity.y = 0;
            player->turnSpeed = 0;
            player->jumpQueued = 0;
            ClearPlayerActionFlags(player);
            SetEntityAnimation(player, 0x10, 0, 1);
            player->actionStep++;
            return;
        case 1:
            if ((signed char)player->animationStatus == -1) {
                player->previousAnimation = player->animation;
                player->airborne = 1;
                if (player->carryFlags == 0) {
                    player->velocity.y = -800;
                } else {
                    player->velocity.y = -640;
                }
                if ((signed char)player->slowdown != 0) {
                    if ((signed char)player->maxSinkDepth > 48) {
                        player->velocity.y >>= 1;
                    } else {
                        player->velocity.y = (short)(player->velocity.y * 3 >> 2);
                    }
                }
                if ((signed char)player->underwater != 0) {
                    player->velocity.y = (short)(player->velocity.y * 5 >> 2);
                }
                UpdateWeaponEnergyFlags(player);
                SetEntityAnimation(player, 0x11, 0, 1);
                MovePlayerWithStick(player, 0);
                if ((signed char)player->underwater != 0) {
                    SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
                }
                PlaySoundAtPlayer(SOUND_PLAYER_JUMP);
                player->actionStep++;
                return;
            }
            break;
        case 2:
            if ((buttons & player->jumpButton) != 0) {
                GetPlayerActionButtons(player, 0);
                if (player->velocity.y >= 0) {
                    SetEntityAnimation(player, 0x12, 0, 1);
                    player->actionStep += 2;
                }
            } else {
                player->actionStep++;
            }
            MovePlayerWithStick(player, 0);
            return;
        case 3:
            if (-player->velocity.y > 576) {
                GetPlayerActionButtons(player, 1);
            } else {
                SetEntityAnimation(player, 0x12, 0, 1);
                player->actionStep += 2;
                player->velocity.y = 0;
            }
            MovePlayerWithStick(player, 0);
            return;
        case 4:
            SetEntityAnimation(player, 0x12, 0, 1);
            if (ShouldStopFiringOnLanding(player) != 0) {
                player->weaponFireFlags &= 0xff38;
                if ((player->carryFlags & PLAYER_THROWING) == 0) {
                    SetSecondaryAnimationSequence(player, 0, 0x12, 0);
                }
            }
            player->jumpQueued = 0;
            player->actionStep++;
        case 5:
            GetPlayerActionButtons(player, 2);
            MovePlayerWithStick(player, 0);
            break;
        case 6:
            break;
    }
}

/* 0x800C778C */
void PlayerAction10(Player *player)
{
    int bubble;
    switch (player->actionStep) {
        case 0:
            *(signed char *)&player->invincible = -1;
            player->lockOnBlocked = 1;
            if ((signed char)player->animationStatus == -1) {
                player->airborne = 1;
                player->rotationOffset.heading = 0;
                if ((player->actionPhase & 1) != 0) {
                    PLAYER_DATA(player)->velocity.vector.words.xy = 0xfffffe00;
                    player->velocity.z = 0;
                    SetEntityAnimation(player, 0x18, 0, 1);
                } else {
                    PLAYER_DATA(player)->velocity.vector.words.xy = 0x200;
                    player->velocity.z = 0;
                    SetEntityAnimation(player, 0x19, 0, 1);
                }
                PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
                player->addedVelocity.z = 0;
                if ((signed char)player->underwater != 0) {
                    SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
                }
                PlaySoundAtPlayer(SOUND_PLAYER_SIDE_HOP);
                player->actionStep = (signed char)player->actionStep + 1;
                return;
            }
            break;
        case 1:
            if ((signed char)player->animationStatus == -1) {
                if ((player->actionPhase & 1) != 0) {
                    player->turnQuarter = 3;
                    player->rotationOffset.heading = -ANGLE_90;
                } else {
                    player->turnQuarter = 1;
                    player->rotationOffset.heading = ANGLE_90;
                }
                PLAYER_DATA(player)->velocity.vector.words.xy = 0xff800000;
                player->velocity.z = -512;
                SetEntityAnimation(player, 0x1a, 0, 1);
                player->actionStep = (signed char)player->actionStep + 1;
            }
            player->airborne = 1;
            return;
        case 2:
            GetPlayerActionButtons(player, 0);
            if ((signed char)player->animationStatus == -1) {
                if ((player->actionPhase & 2) == 0) {
                    player->invincible = 0;
                }
                if ((signed char)player->airborne != 0) {
                    SetEntityAnimation(player, 0x1c, 0, 1);
                    player->actionStep = (signed char)player->actionStep + 1;
                    return;
                }
                SetEntityAnimation(player, 0x1b, 0, 1);
                player->velocity.y = 0;
                player->actionStep = (signed char)player->actionStep + 2;
                return;
            }
            player->airborne = 1;
            return;
        case 3:
            GetPlayerActionButtons(player, 0);
            if ((signed char)player->airborne == 0) {
                SetEntityAnimation(player, 0x1b, (signed char)player->animationPose, 1);
                player->velocity.y = 0;
                player->actionStep = (signed char)player->actionStep + 1;
                return;
            }
            if ((signed char)player->animationStatus == -1) {
                if ((player->actionPhase & 2) != 0) {
                    player->invincible = 0;
                }
                SetEntityAnimation(player, 0x15, 0, 1);
                UpdateWeaponEnergyFlags(player);
                player->lockOnBlocked = 0;
                player->action = 8;
                player->actionStep = 5;
                return;
            }
            break;
        case 4:
            if ((signed char)player->animationEvents == 1) {
                if ((player->actionPhase & 2) != 0) {
                    player->invincible = 0;
                }
                PlaySoundAtPlayer(SOUND_PLAYER_LAND);
                if ((signed char)player->underwater != 0) {
                    bubble = 0;
                    do {
                        SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
                        bubble++;
                    } while (bubble < 6);
                }
                player->action = 8;
                player->actionStep = 6;
            }
    }
}

/* 0x800C408C */
void UpdatePlayerMotionAndCollision(void)
{
    Player *player = &g_player;
    int distance;
    uint32_t hitFlags;
    int floorHeight;
    int distanceToFloor;
    int pull;
    int pullStep;
    int16_t position[4];
    short angles[4];
    if ((signed char)player->onEntity != 0) {
        MoveRiderWithPlatform((struct EntityBody *)player, player->groundEntity);
    } else {
        if ((signed char)player->wasOnEntity != 0 && (player->airborne | player->wasAirborne) == 0) {
            RotatePlayerVelocity(player, 0, 0);
        }
    }
    if (player->life >= 0) {
        CheckDoorTriggers(player);
    }
    if ((signed char)player->maxSinkDepth != 0 && player->life >= 0) {
        if ((short)(player->collisionShape->maxY -= 2) < -(int)(signed char)player->maxSinkDepth) {
            player->collisionShape->maxY = -(short)(signed char)player->maxSinkDepth;
        }
        if (player->collisionShape->maxY < -64) {
            player->collisionShape->maxY = -64;
        }
        if (player->collisionShape->maxY < -48) {
            player->hiddenParts = 0x6c00;
        } else if (player->collisionShape->maxY < -24) {
            player->hiddenParts = 0x4800;
        }
    } else {
        if (player->collisionShape->maxY != 0) {
            player->collisionShape->maxY = 0;
            player->appliedTint = 0;
        }
    }
    if ((signed char)player->beingPulled != 0) {
        position[0] = player->position.components.x.parts.units;
        position[1] = player->position.components.y.parts.units;
        position[2] = player->position.components.z.parts.units;
        angles[1] = (short)GetHeadingToShort(position, &player->pullCenter.x);
        distance = GetDistanceXZShort(position, &player->pullCenter.x);
        pull = (int)player->pullStrength * (player->pullRadius - distance) / (int)player->pullRadius;
        pullStep = pull * (short)rcossin_tbl[(angles[1] & ANGLE_MASK) * 2];

        if (((pullStep >> 16) < 0 ? distance < -(pullStep >> 16) : distance < (pullStep >> 16)) && pull > 0) {
            player->position.components.x.value = (int)player->pullCenter.x << 16;
        } else {
            player->position.components.x.value += pullStep;
        }
        pullStep = pull * (short)*(rcossin_tbl + (angles[1] & ANGLE_MASK) * 2 + 1);
        if (((pullStep >> 16) < 0 ? distance < -(pullStep >> 16) : distance < (pullStep >> 16)) && pull > 0) {
            player->position.components.z.value = (int)player->pullCenter.z << 16;
        } else {
            player->position.components.z.value += pullStep;
        }
    }
    player->mapCollision = MoveEntityWithMapCollision((struct EntityBody *)player) | player->entityCollision;
    if ((player->mapCollision & COLLISION_WALL) != 0 && player->action == 3 && player->actionStep > 3 &&
        player->actionStep < 7) {
        player->velocity.z = -640;
        if (player->drag > 0) {
            player->velocity.z -= player->drag * player->velocity.z >> 6;
        }
    }
    floorHeight = GetEntityFloorHeight((struct EntityBody *)player);
    floorHeight -= player->collisionShape->maxY;
    if ((player->state == PLAYER_STATE_FREE || player->state == PLAYER_STATE_DEFEATED) && player->life >= 0 &&
        (signed char)player->onEntity == 0 && player->airborne == 0) {
        distanceToFloor = floorHeight - player->position.components.y.parts.units;
        if (distanceToFloor > (int)(((int)player->skating ^ 1U) * 32 + 16)) {
            if ((signed char)player->wasAirborne == 0) {
                switch (player->action) {
                    case 16:
                        player->interactTarget = 0;
                        player->carryFlags = 0;
                        break;
                }
                if (player->action == 15) {
                    if ((signed char)player->invincible < 0) {
                        player->invincible = 1;
                        player->invincibleTimer = 64;
                    }
                } else if ((signed char)player->invincible != 0) {
                    player->invincible = 1;
                    player->invincibleTimer = 0;
                }
                if (player->skating != 0) {
                    player->action = 9;
                    PLAYER_DATA(player)->action.state.halfword = 0;
                } else {
                    UpdateWeaponEnergyFlags(player);
                    if (player->velocity.z <= -512) {
                        player->action = 8;
                    } else {
                        player->action = 7;
                    }
                    PLAYER_DATA(player)->action.state.halfword = 4;
                }
                player->velocity.y = 0;
                player->addedVelocity.y = 0;
                player->airborne = 1;
                SetPlayerMotionSequences(player, 0, 0);
                if ((signed char)g_dialogueEvent.active != 0) {
                    EndDialogueEvent();
                }
            }
        } else if (distanceToFloor > 0) {
            player->position.components.y.value = floorHeight * 65536;
        }
    }
    EasePlayerLeanAndTwist(player);
    EvaluateAnimationPosePair(player);
    BuildAnimatedModelPose(player);
    ApplyPlayerStatusDamage(player);

    if (((signed char)player->flags & player->engineFlags & ENTITY_VISIBLE) && player->collisionShape->maxY == 0) {
        AddShadow((struct EntityBody *)player, 0x30, 352, 0);
    }
    if (player->lockOnTarget != 0 && *(signed char *)player->lockOnTarget == 0) {
        PLAYER_DATA(player)->lockOn.indices.word = 0;
        PLAYER_DATA(player)->lockOn.timers.halfword = 0;
        player->lockOnTarget = 0;
    }
    position[0] = player->position.components.x.parts.units;
    position[1] = player->position.components.y.parts.units - 88;
    position[2] = player->position.components.z.parts.units;
    player->hitSphere.hit.x = player->previousPosition.x.parts.units;
    player->hitSphere.hit.flags = 0;
    player->hitSphere.hit.z = player->previousPosition.z.parts.units;
    if ((player->invincible | player->talking) == 0) {
        hitFlags = HIT_COMPARE_STRENGTH | HIT_RECORD_ATTACKER_DIRECTION;
        AddHitSphere(position, &player->hitSphere.hit,
                     ((uint32_t)player->index << 24 | (((uint32_t)player->armorStrength << 9) | hitFlags)) | 0xc,
                     HIT_TOUCH | 4);
    }
}

#include "frame_counter.h"
#include "game_functions.h"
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
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "linked_entity_watcher.h"
#include "main_disc.h"
#include "main_functions.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "math_macros.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "player_weapon_aim_views.h"
#include "player_damage_state.h"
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
#include "weapon.h"
#include "weapon_development_weapon_list.h"
#include "world_functions.h"
#include "world_units.h"
#include "sound_names.h"
#include "player_turn.h"

/* 0x800CC750 */
void SpawnPlayerFootDust(Player *player)
{
    Unit *unit;
    if ((g_frameCounter & 3) == 0) {
        unit = CreateCommonUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            unit->type = 3;
            unit->spawnFlags |= 5;
            unit->variant = 0xe;
            unit->position.x = player->partPositions[11].x;
            unit->position.y = player->partPositions[11].y;
            unit->position.z = player->partPositions[11].z;
            unit->spawn.values.spawnValue = player->rotation.heading & ANGLE_MASK;
        }
    }
    if ((g_frameCounter & 3) == 2) {
        unit = CreateCommonUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            unit->type = 3;
            unit->spawnFlags |= 5;
            unit->variant = 0xe;
            unit->position.x = player->partPositions[14].x;
            unit->position.y = player->partPositions[14].y;
            unit->position.z = player->partPositions[14].z;
            unit->spawn.values.spawnValue = player->rotation.heading & ANGLE_MASK;
        }
    }
}

/* 0x800C8828 */
void PlayerAction14(Player *player)
{
    switch (player->actionStep) {
        case 0:
            if (player->actionPhase == 0) {
                SetEntityAnimation(player, 0x20, 0, 1);
                player->velocity.z = 512;
            } else {
                SetEntityAnimation(player, 0x21, 0, 1);
                player->velocity.z = -512;
            }
            *(uint32_t *)&player->velocity = 0;
            player->lastLockOnTarget = 0;
            player->interactTarget = 0;
            player->carryFlags = 0;
            *(signed char *)&player->invincible = -1;
            player->noLean = 0;
            player->lockOnBlocked = 1;
            player->levelPitch = 1;
            player->jumpQueued = 0;
            SetPlayerMotionSequences(player, 1, 1);
            *(uint16_t *)&player->skating = 0;
            ClearPlayerActionFlags(player);
            PlaySoundAtPlayer(SOUND_PLAYER_HURT);
            StartVibration(0x301, 0x10aa0);
            SetCameraMode(0);
            player->actionStep++;
            return;
        case 1:
            if ((signed char)player->animationPose > 4) {
                player->invincible = 0;
                player->actionStep++;
            }
        case 2:
            if (player->actionPhase == 0) {
                player->velocity.z -= 64;
            } else {
                player->velocity.z += 64;
            }
            if (player->velocity.z == 0) {
                player->actionStep++;
                return;
            }
            break;
        case 3:
            if (*(signed char *)&player->animationStatus == -1) {
                player->action = 8;
                player->actionStep = 6;
                SetPlayerMotionSequences(player, 0, 0);
            }
    }
}

/* 0x800C63B0 */
void PlayerAction05(Player *player)
{
    uint16_t moveButtons;
    int turnAngle;
    uint16_t buttons;
    buttons = player->buttonsHeld;
    switch (player->actionStep) {
        case 0:
            if ((short)(player->rotationOffset.heading & ANGLE_MASK) > ANGLE_180) {
                player->turnStep = 192;
            } else {
                player->turnStep = -192;
            }
            player->lockOnBlocked = 1;
            player->actionStep++;
        case 1:
            moveButtons = MOVEMENT_BUTTONS(player) & buttons;
            if (moveButtons != player->previousMoveButtons || moveButtons == 0) {
                player->previousMoveButtons = 0;
            }
            turnAngle = player->rotationOffset.heading & ANGLE_MASK;
            if (turnAngle - ANGLE_180 >= 0 ? ANGLE_360 - turnAngle > 192 : turnAngle > 192) {
                player->rotation.heading = player->rotation.heading + player->turnStep & ANGLE_MASK;
                player->rotationOffset.heading = player->rotationOffset.heading + player->turnStep & ANGLE_MASK;
            } else {
                RotatePlayerVelocity(player, 0, 1);
                player->rotation.heading = player->rotation.heading - player->rotationOffset.heading & ANGLE_MASK;
                player->rotationOffset.heading = 0;
                player->turnQuarter = 0;
                player->lockOnBlocked = 0;
                player->action = 0;
                PLAYER_START_ACTION_STEP(player, 0x100);
                UpdateWeaponEnergyFlags(player);
            }
            break;
    }
    if ((player->weaponFireFlags &
         (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) == 0) {
        player->upperBodyTurnTarget = 0;
        SetEntityAnimation(player, 1, 0, 0);
    }
}

/* 0x800C9060 */
void PlayerTalkAction(Player *player)
{
    uint32_t messageBoxStatus;
    uint32_t heading;
    switch (player->actionStep) {
        case 0:
            SetEntityAnimation(player, 0x50, 0, 0);
            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
            player->velocity.z = 0;
            PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
            player->addedVelocity.z = 0;
            player->turnSpeed = 0;
            player->rotationOffset.heading = 0;
            if (g_dialoguePartner != 0) {
                heading = GetHeadingTo(g_dialoguePartner, &player->position.coordinates);
                player->upperBodyTurnTarget = (short)((heading - player->rotation.heading) << 4) >> 4;
                if (ABS(player->upperBodyTurnTarget) > 640) {
                    if (player->upperBodyTurnTarget > 0) {
                        player->upperBodyTurnTarget = 640;
                    } else {
                        player->upperBodyTurnTarget = -640;
                    }
                }
            }
            player->actionStep = *(signed char *)&player->actionStep + 1;
            return;
        case 1:
            if (*(signed char *)&player->animationStatus == -1) {
                player->actionStep = *(signed char *)&player->actionStep + 1;
                return;
            }
            break;
        case 2:
            if (g_dialogueEvent.playerAnimation != 0) {
                if (player->animation != 0x52 || (signed char)player->animationStatus == -1) {
                    SetEntityAnimation(player, 0x52, 0, 1);
                }
                g_dialogueEvent.playerAnimation = 0;
            }
            messageBoxStatus = GetMessageBoxStatus(*(uint8_t *)&g_dialogueEvent.window);
            if ((messageBoxStatus & 1) == 0) {
                SetEntityAnimation(player, 0x51, 0, 0);
                player->upperBodyTurnTarget = 0;
                player->actionStep = *(signed char *)&player->actionStep + 1;
                return;
            }
            break;
        case 3:
            if (*(signed char *)&player->animationStatus == -1) {
                player->action = 0;
                PLAYER_START_ACTION_STEP(player, 0);
            }
    }
}

/* 0x800C5220 */
void PlayerAction00(Player *player)
{
    if (player->actionStep == 0) {
        player->actionStep = 1;
        player->weaponFireFlags &= 0xfffc;
        player->upperBodyTurn = 0;
        player->upperBodyTurnTarget = 0;
        PLAYER_DATA(player)->skating.state.halfword = 0;
        player->lockOnBlocked = 0;
        player->jumpQueued = 0;
        if ((signed char)player->slipping == 0) {
            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
            player->velocity.z = 0;
            PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
            player->addedVelocity.z = 0;
        }
        if ((player->weaponFireFlags &
             (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) != 0) {
            if ((player->weaponFireFlags & PLAYER_FIRING_SPECIAL) != 0) {
                SetEntityAnimation(player, (char)ChoosePlayerMotion96(player), (signed char)player->secondaryPose, 0);
            } else {
                SetEntityAnimation(player, (char)ChoosePlayerMotion112(player), (signed char)player->secondaryPose, 0);
            }
        } else {
            if ((player->carryFlags & PLAYER_THROWING) != 0) {
                SetEntityAnimation(player, 0x49, 0, 0);
            } else {
                UpdateWeaponEnergyFlags(player);
                SetEntityAnimation(player, 0, 0, 0);
            }
        }
    } else {
        if ((player->weaponFireFlags &
             (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) == 0 &&
            (player->carryFlags & PLAYER_THROWING) == 0) {
            SetEntityAnimation(player, 0, 0, 0);
        }
        if ((player->weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_SPECIAL_REFIRE)) == 0 &&
            (signed char)player->slipping == 0) {
            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
            player->velocity.z = 0;
            PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
            player->addedVelocity.z = 0;
        }
    }
    if ((signed char)player->airborne == 0) {
        DampenPlayerVelocity(player, 32);
    }
    player->turnSpeed = 0;
    player->rotationOffset.heading = 0;
    player->turnQuarter = 0;
}

/* 0x800C5A5C */
void UpdatePlayerForwardSpeedAndTurn(Player *player, int stopMoving)
{
    if (stopMoving != 0) {
        RotatePlayerVelocity(player, 0, 1);
        player->upperBodyTurnTarget = 0;
        return;
    }
    if ((player->slipping | player->underwater) != 0) {
        if ((signed char)player->turnQuarter == 1) {
            if (-(int)player->velocity.x < (int)player->velocity.z) {
                player->velocity.z = -player->velocity.x;
            }
        }
        if ((signed char)player->turnQuarter == 3 && player->velocity.x < player->velocity.z) {
            player->velocity.z = player->velocity.x;
        }
        if (player->velocity.z > 0) {
            if ((signed char)player->turnQuarter == 2) {
                player->velocity.z = -player->velocity.z;
            } else {
                player->velocity.z = 0;
            }
        }
        player->velocity.z -= 16;
        if (player->velocity.z < -512) {
            player->velocity.z = -512;
        }
    } else {
        player->velocity.z = -512;
    }
    if (player->drag != 0) {
        player->velocity.z -= (short)((int)player->velocity.z * (int)player->drag >> 6);
    }
    PLAYER_DATA(player)->velocity.vector.words.xy = 0;
    TurnPlayerWithStick(player, 32, 32, 1);
    ClampTurnOffsetTo400(player);
}

/* 0x800CC678 */
void SpawnGroundImpactRing(Player *player, int large)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->spawnFlags |= 5;
        unit->type = 7;
        if (large != 0) {
            unit->position.x = player->partPositions[8].x >> g_mapScaleShift;
            unit->position.z = player->partPositions[8].z >> g_mapScaleShift;
            unit->spawn.settings.spawnSetting4 = 1;
        } else {
            unit->position.x = player->position.components.x.parts.units;
            unit->position.z = player->position.components.z.parts.units;
            unit->spawn.settings.spawnSetting4 = player->onEntity;
        }
        unit->position.y = player->position.components.y.parts.units;
        unit->spawn.values.spawnValue = (uint32_t)large * 0x60 + 0xa0;
        unit->spawn.settings.spawnSetting3 = (uint32_t)large * 6 + 10;
    }
}

/* 0x800C8F44 */
void PlayerAction17(Player *player)
{
    uint8_t step;
    step = player->actionStep;
    switch (step) {
        case 1:
        case 4:
            break;
        case 0:
        case 3:
            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
            player->velocity.z = 0;
            PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
            player->addedVelocity.z = 0;
            PLAYER_DATA(player)->lockOn.indices.word = 0;
            PLAYER_DATA(player)->lockOn.timers.halfword = 0;
            player->lastLockOnTarget = 0;
            player->lockOnTarget = 0;
            player->lockOnBlocked = 1;
            player->rotationOffset.heading = 0;
            player->turnQuarter = 0;
            player->upperBodyTurn = 0;
            player->upperBodyTurnTarget = 0;
            player->invincible = 0;
            ClearPlayerActionFlags(player);
            if (player->actionStep == 0) {
                SetEntityAnimation(player, 0x5b, 0, 0);
            } else {
                SetEntityAnimation(player, 0x5a, 0, 0);
                SetPlayerMotionSequences(player, 1, 1);
            }
            player->actionStep++;
            break;
        case 2:
            SetEntityAnimation(player, 0x5a, 0, 0);
            SetPlayerMotionSequences(player, 1, 1);
            player->actionStep += 2;
            break;
    }
}

/* 0x800C8DB8 */
void PlayerAction16(Player *player)
{
    uint16_t buttons;
    int hit;
    buttons = player->buttonsHeld;
    if (player->actionStep == 0) {
        player->actionStep = 1;
        player->upperBodyTurn = 0;
        player->upperBodyTurnTarget = 0;
        PLAYER_DATA(player)->velocity.vector.words.xy = 0;
        player->velocity.z = 0;
        PLAYER_DATA(player)->addedVelocity.vector.words.xy = 0;
        player->addedVelocity.z = 0;
        *(uint32_t *)&player->lockOnIndex = 0;
        *(uint16_t *)&player->lockOnSoundTimer = 0;
        player->lastLockOnTarget = 0;
        player->lockOnTarget = 0;
        player->lockOnBlocked = 1;
        ClearPlayerActionFlags(player);
        SetEntityAnimation(player, 0x48, 0, 0);
        PlaySoundAtPlayer(0xa1);
        return;
    }
    if ((signed char)player->animationStatus != -1) {
        return;
    }
    player->carryFlags |= 3;
    player->secondaryAnimation = 74;
    player->secondaryPose = 0;
    hit = 0;
    switch ((signed char)player->turnQuarter) {
        case 0:
            UpdateWeaponEnergyFlags(player);
            RotatePlayerVelocity(player, 0, 1);
            player->lockOnBlocked = 0;
            player->action = 0;
            PLAYER_START_ACTION_STEP(player, 0);
            return;
        case 1:
            if ((buttons & player->turnLeftButton) != 0)
                hit = 1;
            break;
        case 2:
            if ((buttons & player->backButton) != 0)
                hit = 1;
            break;
        case 3:
            if ((buttons & player->turnRightButton) != 0) {
                hit = 1;
            }
            break;
    }
    if (hit) {
        UpdateWeaponEnergyFlags(player);
        player->lockOnBlocked = 0;
        player->previousTurnQuarter = player->turnQuarter;
        player->action = 2;
        PLAYER_START_ACTION_STEP(player, 0);
        return;
    }
    player->action = 2;
    PLAYER_START_ACTION_STEP(player, 6);
}

/* 0x800CC9A4 */
void SpawnTwoUnderwaterBubbles(Player *player)
{
    Model *model;
    int count;
    uint32_t *randomSeed;
    short heading;
    count = 0;
    randomSeed = &g_randomSeed;
    do {
        model = CreateStageModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 0x48;
            model->spawnFlags |= 5;
            model->variant = 0x80;
            model->position.attachment.source.point = &player->partPositions[11 + count * 3].x;
            model->position.attachment.xOffset = 0;
            model->position.attachment.yOffset = 16;
            model->position.attachment.zOffset = 0;
            model->rotation.pitch = 0;
            heading = player->rotation.heading;
            heading -= ANGLE_180;
            model->rotation.heading = heading;
            model->rotation.roll = 0;
            model->velocity.z = 512;
            model->spawn.settings.spawnSetting = 7;
            model->spawn.settings.spawnSetting2 = ((*randomSeed = NEXT_RANDOM_SEED2(*randomSeed)) & 3) + 16;
            model->spawn.settings.spawnSetting3 = 8;
        }
    } while (++count < 2);
}

/* 0x800CC880 */
void SpawnUnderwaterBubbles(Player *player, int part, int dx, int dy, int dz)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 0x48;
        model->spawnFlags |= 5;
        if (part < 0) {
            model->variant = 0x40;
            model->position.attachment.source.player = player;
        } else {
            model->variant = 0x80;
            model->position.attachment.source.point = &player->partPositions[part].x;
            model->position.attachment.xOffset = dx;
            model->position.attachment.yOffset = dy;
            model->position.attachment.zOffset = dz;
        }
        model->rotation.pitch = 0;
        model->rotation.heading = player->rotation.heading;
        model->rotation.roll = 0;
        model->velocity.z = 0;
        model->spawn.settings.spawnSetting = 7;
        model->spawn.settings.spawnSetting2 = ((uint8_t)NEXT_RANDOM2() & 0xf) + 0x18;
        model->spawn.settings.spawnSetting3 = ((uint8_t)NEXT_RANDOM2() & 3) + 4;
    }
}

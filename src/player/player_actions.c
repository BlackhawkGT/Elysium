#include "angles.h"
#include "animation_pose.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "camera.h"
#include "collision_shape.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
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
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "hit_record.h"
#include "item_ids.h"
#include "items.h"
#include "linked_entity_watcher.h"
#include "main_disc.h"
#include "main_functions.h"
#include "map_piece.h"
#include "math_macros.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_action_state_helpers.h"
#include "player_damage_state.h"
#include "player_data.h"
#include "player_functions.h"
#include "player_motion_helpers.h"
#include "player_pitch.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "player_weapon_aim_views.h"
#include "race_state.h"
#include "random.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "shop_tables.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "nino_zimmerman_scene.h"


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

/* 0x800C7D40 */
void PlayerAction12(Player *player)
{
    int buttons;
    int pressed;
    int value;
    buttons = player->buttonsHeld;
    pressed = player->buttonsPressed;
    switch (player->actionStep) {
        case 0:
            *(uint32_t *)&player->velocity = 0;
            player->velocity.z = 0;
            *(uint32_t *)&player->addedVelocity = 0;
            player->addedVelocity.z = 0;
            player->turnSpeed = 0;
            player->upperBodyTurn = 0;
            player->upperBodyTurnTarget = 0;
            player->wasAirborne = 2;
            player->airborne = 2;
            player->onEntity = 0;
            player->lockOnBlocked = 1;
            *(uint16_t *)&player->skating = 0;
            ClearPlayerActionFlags(player);
            SetEntityAnimation(player, 0x1d, 0, 0);
            PlaySoundAtPlayer(0x94);
            player->actionStep++;
            return;
        case 1:
            if ((signed char)player->animationStatus == -1) {
                SetEntityAnimation(player, 0x1e, 0, 0);
                player->actionStep++;
            }
            break;
        case 2:
            if ((pressed & player->backButton) != 0) {
                *(uint32_t *)&player->velocity = 0;
                player->velocity.z = 42;
                StartPlayerFalling(player);
                return;
            }
            player->ledgePosition.x.value += player->position.components.x.value - player->previousPosition.x.value;
            player->ledgePosition.y.value += player->position.components.y.value - player->previousPosition.y.value;
            player->ledgePosition.z.value += player->position.components.z.value - player->previousPosition.z.value;
            value = FindFloorHeightAt(&player->ledgePosition, 0, 0, 1) + 180;
            if (ABS(player->position.components.y.parts.units - value) < 32) {
                player->position.components.y.value = value << 16;
            } else {
                StartPlayerFalling(player);
                break;
            }
            if ((buttons & player->forwardButton) == 0) {
                return;
            }
            *(uint32_t *)&player->velocity = 0xff700000;
            player->velocity.z = 0;
            SetEntityAnimation(player, 0x1f, 0, 0);
            player->actionStep++;
            return;
        case 3:
            if ((signed char)player->animationEvents == 1) {
                goto nextStep;
            }
            break;
        case 4:
            if ((signed char)player->underwater == 0) {
                *(uint32_t *)&player->velocity = 0xfe500000;
            } else {
                *(uint32_t *)&player->velocity = 0xfdd00000;
            }
            player->velocity.z = -80;
        nextStep:
            player->actionStep++;
            return;
        case 5:
            GetPlayerActionButtons(player, 0);
            if ((signed char)player->airborne == 0) {
                SetEntityAnimation(player, 0x13, 0, 1);
                PlaySoundAtPlayer(SOUND_PLAYER_LAND);
                if ((signed char)player->underwater != 0) {
                    for (value = 0; value < 6; value++) {
                        SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
                    }
                }
                player->action = 8;
                player->actionStep = 6;
            }
            if ((signed char)player->animationStatus == -1) {
                StartPlayerFalling(player);
            }
            break;
    }
}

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

/* 0x800CA5E4 */
void PlayerAction15_CheckInput(Player *player)
{
}

/* 0x800CA5EC */
void PlayerAction16_CheckInput(Player *player)
{
}

/* 0x800CA628 */
void PlayerAction18_CheckInput(Player *player)
{
}

/* 0x800CA630 */
void PlayerAction19_CheckInput(Player *player)
{
}

/* 0x800CA638 */
void PlayerAction20_CheckInput(Player *player)
{
}

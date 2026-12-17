#include "angles.h"
#include "callbacks.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_input_views.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "world_units.h"
#include "sound_names.h"
#include "main_functions.h"

/* 0x800CCE1C */
void MoveEntityLocalWithoutExtraTurn(Player *player, int x, int y, int z)
{
    x = (int16_t)x;
    y = (int16_t)y;
    z = (int16_t)z;
    player->rotation.heading -= player->rotationOffset.heading;
    MoveEntityLocal((struct EntityBody *)player, x, y, z);
    player->rotation.heading += player->rotationOffset.heading;
}

/* 0x800CD954 */
void ResetPlayerMotionFields(Player *player)
{
    player->weaponFireFlags = 0;
    player->carryFlags = 0;
    player->aimFlags = 0;
    player->aimHoldTimer = 0;
    player->specialWeaponFiring = 0;
    player->specialWeaponActive = 0;
    player->specialWeaponInUse = 0;
    *(uint32_t *)&player->lockOnIndex = 0;
    *(uint16_t *)&player->lockOnSoundTimer = 0;
    player->lastLockOnTarget = 0;
    player->lockOnTarget = 0;
    player->mainWeaponShotCount = 0;
    player->interactTarget = 0;
}

/* 0x800CDB90 */
void EnterPlayerEventState(Player *player)
{
    PLAYER_START_STATE(player, PLAYER_STATE_EVENT);
    player->secondaryAnimationParts = 0;
    player->engineFlags |= (ENGINE_UPDATE | ENGINE_DRAW);
    player->upperBodyTurn = 0;
    player->upperBodyTurnTarget = 0;
    ResetPlayerMotionFields(player);
    UpdateWeaponEnergyFlags(player);
    SetCameraMode(0);
}

/* 0x800CD98C */
void ClearPlayerActionFlags(Player *player)
{
    player->weaponFireFlags &= (PLAYER_SPECIAL_FIRE_QUEUED | PLAYER_MAIN_FIRE_QUEUED);
    if (player->lockOnBlocked) {
        player->aimFlags = 0;
        player->aimHoldTimer = 0;
    }
    if (!(player->carryFlags & 3)) {
        player->secondaryAnimation = player->animation;
        player->secondaryPose = player->animationPose;
    }
}

/* 0x800CC528 */
void UpdatePlayerEventState(Player *player)
{
    int previousAnimation;
    previousAnimation = player->previousAnimation;
    player->previousPosition = player->position.coordinates;
    SAVE_PREVIOUS_FACING(player);
    player->previousAnimation = player->animation;
    player->previousSecondaryAnimation = player->secondaryAnimation;
    if (player->requestedAnimation != ANIMATION_NONE) {
        if (player->animation != player->requestedAnimation) {
            SetEntityAnimation(player, player->requestedAnimation, player->requestedAnimationFrame, 1);
        } else if (previousAnimation == ANIMATION_NONE) {
            SetEntityAnimation(player, player->requestedAnimation, player->requestedAnimationFrame, 1);
        }
        player->requestedAnimation = ANIMATION_NONE;
    }
    if ((player->animationEvents & 0x20) != 0) {
        PlaySoundAtPlayer(0x140);
    }
    if ((player->animationEvents & PLAYER_CUE_SECOND_FOOTSTEP) != 0) {
        if (*(signed char *)&player->underwater != 0) {
            SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
            ORIGINAL_STACK(0x1F800378) = 0x800CCB14; /* original stack */
        }
        PlaySoundAtPlayer(SOUND_PLAYER_STEP);
    }
    if ((*(signed char *)&player->animationEvents & PLAYER_CUE_FOOTSTEP) != 0) {
        if (*(signed char *)&player->underwater != 0) {
            SpawnUnderwaterBubbles(player, -1, 0, 0, 0);
            ORIGINAL_STACK(0x1F800378) = 0x800CCB14; /* original stack */
        }
        PlaySoundAtPlayer(SOUND_PLAYER_RUNNING_STEP);
    }
}

/* 0x800CD738 */
void ReduceTowardZero(int16_t *value, int amount)
{
    int16_t current = *value;
    if (current) {
        if (current > 0) {
            current -= amount;
            *value = current;
            if (current < 0) {
                *value = 0;
                return;
            }
        } else {
            current += amount;
            *value = current;
            if (current > 0)
                *value = 0;
        }
    }
}

/* 0x800CFEEC */
int IsPlayerExaminingEntity(const void *entity)
{
    unsigned value = g_playerInteractTarget;
    if ((value & INTERACT_ENTITY_MASK) == ((uintptr_t)entity & INTERACT_ENTITY_MASK) &&
        ((value >> 24) & (INTERACT_EXAMINE >> 24)))
        return 1;
    return 0;
}

/* 0x800CDAE8 */
int TryEnterPlayerEventState(void)
{
    if (g_playerState == PLAYER_STATE_FREE) {
        EnterPlayerEventState(&g_player);
        return 0;
    }
    return -1;
}

/* 0x800CDA58 */
int ChoosePlayerMotion112(Player *player)
{
    int action;
    if (player->currentMainWeapon == 1)
        return 65;
    action = player->action;
    if (action == 2 || action == 7 || action == 8)
        return 113;
    return 112;
}

/* 0x800CDAA0 */
int ChoosePlayerMotion96(Player *player)
{
    int action;
    if (player->currentSpecialWeapon == 1)
        return 64;
    action = player->action;
    if (action == 2 || action == 7 || action == 8)
        return 97;
    return 96;
}

/* 0x800CDB24 */
int TryStartPlayerEvent(void)
{
    Player *player = &g_player;
    if (PLAYER_INPUT_DATA(player)->state.stateAndAction == 1 && player->actionStep) {
        EnterPlayerEventState(player);
        return 0;
    }
    if (*(signed char *)&player->airborne == 2)
        player->airborne = 1;
    return -1;
}

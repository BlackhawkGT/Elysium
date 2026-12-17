#include "math_macros.h"
#include "game_functions.h"
#include "player_struct.h"
#include "player_functions.h"
#include "player_action_state_helpers.h"
#include "flag_names.h"
#include "sound_names.h"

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

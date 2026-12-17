#include "ps1_libgte.h"
#include "angles.h"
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
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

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

#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"
#include "render_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x8004DD48 */
uint32_t SetTextSkippable(MessageWindow *window)
{
    uint8_t mode;
    window->script += 2;
    mode = *window->script++;
    if (mode)
        window->flags &= ~MSGWIN_NO_SKIP;
    else
        window->flags |= MSGWIN_NO_SKIP;
    return MSG_STEP_NEXT;
}

/* 0x8004DD98 */
uint32_t BranchOnDifficulty(MessageWindow *window)
{
    uint8_t destination = 0xFF;
    switch (g_difficulty) {
        case 0:
            destination = window->script[2];
            break;
        case 1:
            destination = window->script[3];
            break;
        case 2:
            destination = window->script[4];
            break;
        case 3:
            destination = window->script[5];
            break;
        case 4:
            destination = window->script[6];
            break;
        default:
            break;
    }
    if (destination != 0xFF) {
        window->flags &= ~MSGWIN_ANIMATED;
        SwitchToMessage(window, destination);
    } else
        window->script += 7;
    return MSG_STEP_WAIT;
}

/* 0x8004DCA8 */
uint32_t BranchOnFlag(MessageWindow *window)
{
    uint32_t flag = (window->script[2] << 8) | window->script[3];
    uint16_t destination;
    if (IsGameFlagSet(flag))
        destination = window->script[4];
    else
        destination = window->script[5];
    if (destination == 0xFF)
        window->script += 6;
    else {
        window->flags &= ~MSGWIN_ANIMATED;
        SwitchToMessage(window, destination);
    }
    return MSG_STEP_NEXT;
}

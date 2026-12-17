#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "message_flags.h"
#include "message_progress.h"
#include "message_window.h"
#include "render_data.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x8004E994 */
uint32_t BranchIfCounterAtLeast(MessageWindow *window)
{
    uint32_t threshold = (uint32_t)window->script[3] << 24 | (uint32_t)window->script[4] << 16 |
                         (uint32_t)window->script[5] << 8 | window->script[6];
    int amount;
    uint8_t destination;
    switch (window->script[2]) {
        case 1:
            amount = g_saveGameplayState.pokteRepairPaid & 0xffff;
            break;
        case 2:
            amount = g_founderStatueDonations;
            break;
        default:
            amount = g_zenny;
            break;
    }
    if (amount >= (int)threshold)
        destination = window->script[7];
    else
        destination = window->script[8];
    if (destination != 0xFF) {
        window->flags &= ~MSGWIN_ANIMATED;
        SwitchToMessage(window, destination);
    } else
        window->script += 9;
    return MSG_STEP_NEXT;
}

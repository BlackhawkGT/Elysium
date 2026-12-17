#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_flags.h"
#include "message_progress.h"
#include "message_window.h"
#include "position_math_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x8004E450 */
uint32_t UseListLayout(MessageWindow *window)
{
    window->flags |= MSGWIN_LIST_MODE;
    window->script += 2;
    return MSG_STEP_NEXT;
}

/* 0x8004E268 */
uint32_t AddToCounterOrZenny(MessageWindow *window)
{
    uint8_t mode = window->script[2];
    uint32_t value = (uint32_t)window->script[3] << 24 | (uint32_t)window->script[4] << 16 |
                     (uint32_t)window->script[5] << 8 | window->script[6];
    window->script += 7;
    switch (mode) {
        case 1:
            g_saveGameplayState.pokteRepairPaid += value;
            break;
        case 2:
            g_founderStatueDonations += value;
            break;
        default:
            AddZenny(value);
            break;
    }
    return MSG_STEP_NEXT;
}

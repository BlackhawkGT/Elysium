#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "items.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_progress.h"
#include "message_window.h"
#include "render_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x8004E71C */
void DrawStoredItemName(MessageWindow *window)
{
    uint16_t *name;
    window->render += 2;
    window->renderReturn = window->render;
    name = &g_itemNames[(int16_t)(window->itemValue - ITEM_FLAG_BASE)];
    window->render = (uint8_t *)g_itemNames + *name;
}

/* 0x8004E6BC */
uint32_t InsertStoredItemName(MessageWindow *window)
{
    if (!window->scriptReturn) {
        uint16_t *name;
        name = &g_itemNames[(int16_t)(window->itemValue - ITEM_FLAG_BASE)];
        window->script += 2;
        window->scriptReturn = window->script;
        window->script = (uint8_t *)g_itemNames + *name;
    } else
        window->script += 2;
    return MSG_STEP_NEXT;
}

/* 0x8004E75C */
uint32_t ChangeReputation(MessageWindow *window)
{
    AdjustReputation((int16_t)((window->script[2] << 8) | window->script[3]));
    window->script += 4;
    return MSG_STEP_NEXT;
}

/* 0x8004E878 */
uint32_t ChangeUpgradeCostMeter(MessageWindow *window)
{
    AdjustUpgradeCostMeter((int16_t)((window->script[2] << 8) | window->script[3]));
    window->script += 4;
    return MSG_STEP_NEXT;
}

/* 0x8004E7B4 */
uint32_t BranchOnReputation(MessageWindow *window)
{
    uint8_t destination = 0xFF;
    switch (g_gameplayState.reputationLevel) {
        case 0:
            destination = window->script[2];
            break;
        case 1:
            destination = window->script[3];
            break;
        case 2:
            destination = window->script[4];
            break;
        default:
            break;
    }
    if (destination != 0xFF) {
        window->flags &= ~MSGWIN_ANIMATED;
        SwitchToMessage(window, destination);
    } else
        window->script += 5;
    return MSG_STEP_NEXT;
}

/* 0x8004E8D0 */
uint32_t BranchOnUpgradeCostMeter(MessageWindow *window)
{
    uint8_t destination = 0xFF;
    switch (g_gameplayState.upgradeCostLevel) {
        case 0:
            destination = window->script[2];
            break;
        case 1:
            destination = window->script[3];
            break;
        case 2:
            destination = window->script[4];
            break;
        default:
            break;
    }
    if (destination != 0xFF) {
        window->flags &= ~MSGWIN_ANIMATED;
        SwitchToMessage(window, destination);
    } else
        window->script += 5;
    return MSG_STEP_NEXT;
}

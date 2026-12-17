#include "callbacks_entity.h"
#include "controller.h"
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
#include "gameplay_state.h"
#include "message_window_views.h"

/* 0x8004C244 */
uint32_t CloseBoxAfterDelay(MessageWindow *window)
{
    if (!(window->flags & MSGWIN_BUSY)) {
        window->flags |= MSGWIN_BUSY;
        window->timer = (window->script[2] << 8) | window->script[3];
    }
    if (!window->timer--)
        ResetMessageBox(window->index, 0);
    return MSG_STEP_WAIT;
}

/* 0x8004C44C */
uint32_t WaitForOtherBox(MessageWindow *window)
{
    uint8_t *command;
    uint8_t otherBox;
    uint8_t untilClosed;
    command = window->script;
    otherBox = command[2];
    untilClosed = command[3];
    if (*(signed char *)&command[2] == -1)
        otherBox = window->childWindow;
    if (untilClosed != 0) {
        if (g_messageBoxes[(signed char)otherBox].flags == 0) {
            window->script = command + 4;
        }
    } else {
        if ((g_messageBoxes[(signed char)otherBox].flags &
             (MSGWIN_WAIT_BUTTON | MSGWIN_CHOICE | MSGWIN_BUSY | MSGWIN_IN_USE)) == 0 ||
            (g_messageBoxes[(signed char)otherBox].flags & MSGWIN_ANSWERED) != 0) {
            window->script = command + 4;
        }
    }
    return MSG_STEP_WAIT;
}

/* 0x8004C2B8 */
uint32_t AnimateBoxOpening(MessageWindow *window)
{
    if (!(window->flags & MSGWIN_ANIMATED)) {
        window->flags |= MSGWIN_ANIMATED;
        window->openStyle = window->script[2];
        window->openPhase = 1;
    } else if (window->openPhase >= 3) {
        window->flags |= MSGWIN_OPEN;
        window->script += 4;
        return MSG_STEP_NEXT;
    }
    return MSG_STEP_WAIT;
}

/* 0x8004C31C */
uint32_t MoveAndResizeBox(MessageWindow *window)
{
    window->script += 2;
    window->x = (window->script[0] << 8) | window->script[1];
    window->script += 2;
    window->y = (window->script[0] << 8) | window->script[1];
    window->script += 2;
    window->columns = *window->script++;
    window->rows = *window->script & 0xF;
    window->rubyExtraRows = *window->script >> 4;
    window->script++;
    window->boxPos.x = window->x - 7;
    window->boxPos.y = window->y - 3;
    window->boxSize.w = window->columns * (g_englishVersion ? 2 : 12) + 3;
    if ((signed char)g_gameplayState.messageRubyEnabled != 0)
        window->boxSize.h = window->rubyExtraRows * 19 + (window->rows - window->rubyExtraRows) * 16;
    else
        window->boxSize.h = window->rows * 16;
    window->boxSize.h += 7;
    ((MessageWindowBoundsWords *)window)->words.framePosition = ((MessageWindowBoundsWords *)window)->words.boxPosition;
    ((MessageWindowBoundsWords *)window)->words.frameSize = ((MessageWindowBoundsWords *)window)->words.boxSize;
    MessageBoxJumped(window); /* native UI */
    return MSG_STEP_NEXT;
}

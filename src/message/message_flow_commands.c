#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state_views.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"
#include "render_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* Message command FB 0E n continues with text n of the window's text table. */
/* 0x8004C784 */
uint32_t ContinueWithMessage(MessageWindow *window)
{
    uint8_t entry;
    window->script += 2;
    entry = *window->script++;
    if (window->textTable)
        SwitchToMessage(window, entry);
    return MSG_STEP_WAIT;
}

/* 0x8004C5C0 */
void ChangeTextColor(MessageWindow *window)
{
    int dim = 0;
    window->render += 2;
    window->prevColor = window->color;
    window->color = *window->render++;
    if (window->color & MESSAGE_COLOR_DIMMED)
        dim = 1;
    window->color &= ~MESSAGE_COLOR_DIMMED;
    if (window->color >= 8)
        window->color = 0;
    if (dim)
        window->shade = 4;
    else
        window->shade = 8;
}

/* 0x8004C4DC */
uint32_t PauseText(MessageWindow *window)
{
    if (!(window->flags & MSGWIN_BUSY)) {
        window->flags |= MSGWIN_BUSY;
        window->timer = (window->script[2] << 8) | window->script[3];
    }
    if (!window->timer--) {
        window->script += 4;
        window->flags &= ~MSGWIN_BUSY;
        window->timer = window->typingDelay;
    }
    return MSG_STEP_FAST;
}

/* 0x8004C62C */
void RestoreTextColor(MessageWindow *window)
{
    int dim = 0;
    window->render += 2;
    window->color = window->prevColor;
    if (window->color & MESSAGE_COLOR_DIMMED)
        dim = 1;
    window->color &= ~MESSAGE_COLOR_DIMMED;
    if (dim)
        window->shade = 4;
    else
        window->shade = 8;
}

/* 0x8004C664 */
uint32_t AnimateBoxClosing(MessageWindow *window)
{
    if (window->flags & MSGWIN_ANIMATED) {
        if (window->openPhase <= 3) {
            window->flags &= ~MSGWIN_OPEN;
            window->openPhase = 4;
        }
    } else
        window->script += 2;
    return MSG_STEP_WAIT;
}

/* 0x8004C6B8 */
uint32_t ScrollToNextPage(MessageWindow *window)
{
    if (!(window->flags & MSGWIN_BUSY)) {
        window->flags |= MSGWIN_BUSY;
        window->timer = (window->script[2] << 8) | window->script[3];
        window->timer += (int32_t)((uint32_t)window->line << 24) >> 22;
    }
    if (window->timer < (signed char)window->line * 4) {
        window->scrollY -= 4;
        if (!window->timer) {
            MessageBoxJumped(window); /* native UI */
            window->scrollY = 0;
            window->flags &= ~MSGWIN_BUSY;
            window->pageStart = window->script + 4;
            BeginMessagePage(window);
            return MSG_STEP_NEXT;
        }
    }
    window->timer--;
    return MSG_STEP_WAIT;
}

/* With message command FB 09 n, n > 0 types one character every n-1 frames and n = 0 shows whole pages at once. */
/* 0x8004C558 */
uint32_t SetTextSpeed(MessageWindow *window)
{
    uint8_t speed;
    window->script += 2;
    speed = *window->script++;
    if (speed) {
        window->typingDelay = --speed;
        window->timer = window->typingDelay;
        window->flags &= ~MSGWIN_INSTANT;
    } else {
        window->flags |= MSGWIN_INSTANT;
    }
    return MSG_STEP_REMASK | MSG_STEP_NEXT;
}

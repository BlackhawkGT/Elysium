#include "dialogue_event.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x8004BEA0 */
uint32_t StartNewLine(MessageWindow *window)
{
    window->line++;
    if (window->flags & MSGWIN_DOUBLE_HEIGHT)
        window->line++;
    window->script++;
    return MSG_STEP_NEXT;
}

/* 0x8004BF80 */
uint32_t WaitThenNewPage(MessageWindow *window)
{
    uint8_t *script;
    if (!(window->flags & MSGWIN_BUSY)) {
        window->flags |= MSGWIN_BUSY;
        script = window->script;
        window->timer = (script[1] << 8) | script[2];
    }
    if (!window->timer--) {
        window->flags &= ~MSGWIN_BUSY;
        window->pageStart = window->script + 3;
        BeginMessagePage(window);
        return MSG_STEP_NEXT;
    }
    return MSG_STEP_WAIT;
}

/* 0x8004BEE4 */
void NewLineWhenDrawing(MessageWindow *window)
{
    window->renderLine++;
    if (window->flags & MSGWIN_DOUBLE_HEIGHT)
        window->renderLine++;
    window->penX = window->x;
    window->penY = (int16_t)GetMessageLineY(window, (signed char)window->renderLine) + window->y;
    window->penY += SaveListNewLine(window); /* save list */
    if (window->flags & MSGWIN_DOUBLE_HEIGHT)
        window->flags &= ~MSGWIN_DOUBLE_HEIGHT;
    window->render++;
}

/* 0x8004BD9C */
void BeginMessagePage(MessageWindow *window)
{
    if (!(window->flags & (MSGWIN_SHOP_LAYOUT | MSGWIN_MENU_STYLE)))
        window->flags &= ~(MSGWIN_INSTANT | MSGWIN_FAST_FORWARD);
    window->line = 1;
    window->timer = 0;
    window->script = window->pageStart;
    window->rubyLineMask = (window->script[1] << 8) | window->script[0];
    window->script += 2;
    ApplyMessageTalkAnimation(window);
}

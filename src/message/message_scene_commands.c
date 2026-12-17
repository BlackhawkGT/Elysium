#include "controller.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_flags.h"
#include "message_window.h"
#include "render_data.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x8004CF3C */
uint32_t BranchOnStoryProgress(MessageWindow *window)
{
    uint8_t entry;
    if (g_storyProgress == window->script[2])
        entry = window->script[4];
    else if (g_storyProgress > window->script[2])
        entry = window->script[3];
    else
        entry = window->script[5];
    if (entry == 0xFF)
        window->script += 6;
    else {
        window->flags &= ~MSGWIN_ANIMATED;
        SwitchToMessage(window, entry);
    }
    return MSG_STEP_NEXT;
}

/* 0x80048358 */
void SkipTwoBytesWhenDrawing(MessageWindow *window)
{
    window->render += 2;
}

/* 0x8004CFC8 */
void SkipTwoBytesWhenDrawing2(MessageWindow *window)
{
    window->render += 2;
}

/* 0x8004CFDC */
uint32_t WaitForButtonWithArrow(MessageWindow *window)
{
    /* The text buttons differ between versions. */
    if (!(window->flags & MSGWIN_WAIT_BUTTON))
        window->flags |= MSGWIN_WAIT_BUTTON;
    else if ((g_controller0.pressed & CONFIRM_BUTTON) || (g_controller0.held & CANCEL_BUTTON)) {
        window->flags &= ~MSGWIN_WAIT_BUTTON;
        window->flags &= ~(MSGWIN_INSTANT | MSGWIN_FAST_FORWARD);
        window->script += 2;
    }
    return MSG_STEP_WAIT;
}

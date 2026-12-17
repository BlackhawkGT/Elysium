#include "game_globals.h"
#include "message_flags.h"
#include "message_window.h"
#include "scalar_types.h"

/* 0x8004DE78 */
uint32_t WaitForGameSignal(MessageWindow *window)
{
    if (!(window->flags & MSGWIN_BUSY)) {
        window->flags |= MSGWIN_BUSY;
        g_waitingMessageBoxes |= 1u << (uint8_t)window->index;
    }
    if (!(g_waitingMessageBoxes & (1u << (uint8_t)window->index))) {
        window->flags &= ~MSGWIN_BUSY;
        window->script += 2;
    }
    return MSG_STEP_WAIT;
}

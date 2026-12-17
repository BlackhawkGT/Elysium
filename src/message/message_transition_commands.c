#include "message_window.h"
#include "gameplay_state.h"
#include "message_format.h"

/* 0x8004E474 */
void PrintZennyAmount(MessageWindow *window)
{
    window->render += 2;
    FormatMessageInteger(g_zenny, (signed char *)window->render, 0);
}

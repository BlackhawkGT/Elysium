#include "game_globals.h"
#include "message_flags.h"
#include "message_functions.h"

/* 0x8004BC84 */
int GetMessageLineY(MessageWindow *window, int index)
{
    uint32_t flags = window->flags;
    int offset;
    int mask;
    if (flags & (int)MSGWIN_LIST_MODE)
        offset = index * 12;
    else if (!(flags & MSGWIN_SHOP_LAYOUT) && (flags & MSGWIN_MENU_STYLE))
        offset = index * 16 + 2;
    else if (*(const signed char *)&g_messageRubyEnabled) {
        offset = 3;
        if (window->rubyLineMask & 1)
            offset = 7;
        if (index) {
            mask = window->rubyLineMask;
            do {
                if ((mask >> index) & 1)
                    offset += 19;
                else
                    offset += 16;
                index--;
            } while (index);
        }
    } else {
        offset = index * 16 + 3;
    }
    return offset + window->scrollY;
}

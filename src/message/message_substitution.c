#include "gameplay_state.h"
#include "message_data.h"
#include "message_flags.h"
#include "items.h"
#include "message_format.h"
#include "message_functions.h"
#include "message_glyph.h"
#include "message_script_encoding.h"
#include "message_window.h"
#include "scalar_types.h"

/* clang-format off */
signed char g_insertedNumberText[12] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT, 0xff, 0xff, 0xff
};
/* clang-format on */

/* 0x8004D284 */
void DrawItemName(MessageWindow *window)
{
    uint32_t item;
    uint32_t high;
    window->render += 2;
    high = window->render[0];
    item = (window->render[1] | (high << 8)) - ITEM_FLAG_BASE;
    window->render += 2;
    window->renderReturn = window->render;
    window->render = (uint8_t *)g_itemNames + g_itemNames[(uint16_t)item];
}

/* 0x8004D2DC */
uint32_t InsertNumber(MessageWindow *window)
{
    uint8_t mode;
    int count;
    window->script += 2;
    mode = *window->script++;
    if (mode & 0x80)
        count = FormatMessageInteger(g_zenny, g_insertedNumberText, mode & 0x7F);
    else
        count = FormatMessageInteger(window->number, g_insertedNumberText, mode & 0x7F);
    g_insertedNumberText[count] = MESSAGE_COMMAND;
    g_insertedNumberText[count + 1] = MSGCMD_FINISH_INSERTED_TEXT;
    window->scriptReturn = window->script;
    window->script = (uint8_t *)g_insertedNumberText;
    return MSG_STEP_NEXT;
}

/* 0x8004D36C */
void DrawNumber(MessageWindow *window)
{
    uint8_t mode;
    int count;
    window->render += 2;
    mode = *window->render++;
    if (mode & 0x80)
        count = FormatMessageInteger(g_zenny, g_insertedNumberText, mode & 0x7F);
    else
        count = FormatMessageInteger(window->number, g_insertedNumberText, mode & 0x7F);
    g_insertedNumberText[count] = MESSAGE_COMMAND;
    g_insertedNumberText[count + 1] = MSGCMD_FINISH_INSERTED_TEXT;
    window->renderReturn = window->render;
    window->render = (uint8_t *)g_insertedNumberText;
}

/* 0x8004C014 */
uint32_t TypeFuriganaChar(MessageWindow *window)
{
    uint32_t count;
    uint8_t *ruby;
    int step = MSG_STEP_FAST;
    if (window->timer-- == 0) {
        window->timer = window->typingDelay;
        window->script++;
        if (*window->script >= MESSAGE_TWO_BYTE_FIRST)
            window->script++;
        ruby = window->script;
        window->script++;
        count = *window->script;
        window->script = ruby + count + 3;
        step = MSG_STEP_FAST | MSG_STEP_TYPED;
    }
    return step;
}

/* 0x8004C090 */
void DrawFurigana(MessageWindow *window)
{
    uint8_t *cursor;
    uint8_t count;
    short x;
    short y;
    uint16_t nextX;
    uint16_t nextY;
    signed char offset;
    uint32_t flags;

    window->render++;
    window->penX += EmitMessageGlyph(WINDOW_GLYPH_CODE(window), &window->render, window->flags, window->layer);
    cursor = window->render;
    count = *cursor++;
    window->render = cursor;
    offset = *cursor++;
    window->render = cursor;
    flags = window->flags;
    if (((flags & MSGWIN_SHOP_LAYOUT) || !(flags & MSGWIN_MENU_STYLE)) &&
        (signed char)g_gameplayState.messageRubyEnabled != 0) {
        window->flags = flags | MSGWIN_SMALL_GLYPHS;
        nextX = window->penX;
        nextX += offset - 12;
        nextY = window->penY;
        nextY -= 6;
        x = window->penX;
        y = window->penY;
        window->penX = nextX;
        window->penY = nextY;
        while (count-- != 0) {
            window->penX += EmitMessageGlyph(WINDOW_GLYPH_CODE(window), &window->render, window->flags, window->layer);
        }
        window->penX = x;
        window->penY = y;
        window->flags &= ~MSGWIN_SMALL_GLYPHS;
        return;
    }
    window->render = cursor + count;
}

/* 0x8004D214 */
uint32_t InsertItemName(MessageWindow *window)
{
    uint32_t item;
    uint32_t high;
    if (!window->scriptReturn) {
        window->script += 2;
        high = window->script[0];
        item = (window->script[1] | (high << 8)) - ITEM_FLAG_BASE;
        window->script += 2;
        window->scriptReturn = window->script;
        window->script = (uint8_t *)g_itemNames + g_itemNames[(uint16_t)item];
    }
    return MSG_STEP_NEXT;
}

#include "callbacks_entity.h"
#include "controller.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_format.h"
#include "message_functions.h"
#include "message_script_encoding.h"
#include "message_window.h"
#include "render_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* clang-format off */
signed char g_insertedTimeText[12] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT, 0xff, 0xff
};
/* clang-format on */

/* Message commands FB 26 hi lo and FB 36 hi lo set game flag (hi << 8 | lo). */
/* 0x8004DC30 */
uint32_t SetFlagFromText(MessageWindow *window)
{
    uint32_t flag = (window->script[2] << 8) | window->script[3];
    window->script += 4;
    SetGameFlag(flag);
    return MSG_STEP_NEXT;
}

/* 0x8004E22C */
uint32_t SetFlagFromText2(MessageWindow *window)
{
    uint32_t flag = (window->script[2] << 8) | window->script[3];
    window->script += 4;
    SetGameFlag(flag);
    return MSG_STEP_NEXT;
}

/* 0x8004DB84 */
uint32_t SetBoxPlacement(MessageWindow *window)
{
    uint8_t mode;
    window->script += 2;
    mode = *window->script++;
    window->flags &= ~(MSGWIN_SHOP_LAYOUT | MSGWIN_MENU_STYLE);
    /* The window's bits are set in the global word, where the shop-layout bit means box 4 is open. */
    switch (mode) {
        case 1:
            g_messageGlobalFlags |= MSGWIN_MENU_STYLE;
            break;
        case 2:
            g_messageGlobalFlags |= MSGWIN_SHOP_LAYOUT;
            break;
        case 3:
            g_messageGlobalFlags |= MSGWIN_SHOP_LAYOUT | MSGWIN_MENU_STYLE;
            break;
    }
    return MSG_STEP_NEXT;
}

/* 0x8004DA34 */
void DrawTime(MessageWindow *window)
{
    uint8_t mode;
    int count = 0;
    window->render += 2;
    mode = *window->render++;
    window->penX -= SaveListTimeShift(window); /* save list */
    switch (mode) {
        case 0:
            count = FormatTimeText(g_playTime, (char *)g_insertedTimeText, 0);
            break;
        case 1:
            count = FormatTimeText(window->value, (char *)g_insertedTimeText, 0);
            break;
        case 2:
            count = FormatTimeText(window->value, (char *)g_insertedTimeText, 1);
            break;
    }
    g_insertedTimeText[count] = MESSAGE_COMMAND;
    g_insertedTimeText[count + 1] = MSGCMD_FINISH_INSERTED_TEXT;
    window->renderReturn = window->render;
    window->render = (uint8_t *)g_insertedTimeText;
}

/* 0x8004DB04 */
uint32_t WaitForButtonNoArrow(MessageWindow *window)
{
    /* The text buttons differ between versions. */
    if (!(window->flags & MSGWIN_WAIT_BUTTON))
        window->flags |= MSGWIN_NO_ARROW | MSGWIN_WAIT_BUTTON;
    else if ((g_controller0.pressed & CONFIRM_BUTTON) || (g_controller0.held & CANCEL_BUTTON)) {
        window->flags &= ~MSGWIN_WAIT_BUTTON;
        window->flags &= ~(MSGWIN_NO_ARROW | MSGWIN_INSTANT | MSGWIN_FAST_FORWARD);
        window->script += 2;
    }
    return MSG_STEP_WAIT;
}

/* 0x8004EA90 */
uint32_t SetFlagForChoice(MessageWindow *window)
{
    uint8_t offset;
    uint8_t count;
    short flag;
    /* Two bytes per choice. */
    offset = (uint8_t)((window->flags & MSGWIN_CHOICE_MASK) >> 7);
    window->script += 2;
    count = *window->script++;
    flag = (window->script[offset] << 8) | window->script[offset + 1];
    if (flag != -1) {
        SetGameFlag(flag);
    } else
        window->script += count * 2;
    return MSG_STEP_NEXT;
}

/* 0x8004D960 */
uint32_t InsertTime(MessageWindow *window)
{
    uint8_t mode;
    int count = 0;
    window->script += 2;
    mode = *window->script++;
    switch (mode) {
        case 0:
            count = FormatTimeText(g_playTime, (char *)g_insertedTimeText, 0);
            break;
        case 1:
            count = FormatTimeText(window->value, (char *)g_insertedTimeText, 0);
            break;
        case 2:
            count = FormatTimeText(window->value, (char *)g_insertedTimeText, 1);
            break;
    }
    g_insertedTimeText[count] = MESSAGE_COMMAND;
    g_insertedTimeText[count + 1] = MSGCMD_FINISH_INSERTED_TEXT;
    window->scriptReturn = window->script;
    window->script = (uint8_t *)g_insertedTimeText;
    return MSG_STEP_NEXT;
}

/* 0x8004DC6C */
uint32_t ClearFlagFromText(MessageWindow *window)
{
    uint32_t flag = (window->script[2] << 8) | window->script[3];
    window->script += 4;
    ClearGameFlag(flag);
    return MSG_STEP_NEXT;
}

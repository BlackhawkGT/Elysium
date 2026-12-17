#include "controller.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "main_controller_poll.h"
#include "message_button_names.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"
#include "player.h"
#include "scalar_types.h"
#include "sound_names.h"

/* Continues the window with text `entry` of its text table: clears the answered flag and the choice, then starts
   that text's first page. */
/* 0x8004BD3C */
void SwitchToMessage(MessageWindow *window, short entry)
{
    int offset;
    window->flags &= ~MSGWIN_ANSWERED;
    offset = ((uint16_t *)window->textTable)[entry];
    window->pageStart = window->textTable + offset;
    window->flags &= ~MSGWIN_CHOICE_MASK;
    BeginMessagePage(window);
}

/* 0x8004899C */
int GetMessageBoxStatus(signed char slot)
{
    int status;
    int i;
    uint32_t boxFlags;
    status = 0;
    if ((uint8_t)slot < 5) {
        MessageWindow *windows = g_messageBoxes;
        i = slot;
        boxFlags = windows[i].flags;
        if (boxFlags & MSGWIN_IN_USE)
            status = 1;
        if (boxFlags & MSGWIN_ANIMATED)
            status |= 2;
        if (status != 0 && ((g_waitingMessageBoxes >> i) & 1) != 0)
            status |= 4;
    }
    return status;
}

/* 0x80048A10 */
void SetMessageGlobalModeFlags(signed char mode)
{
    g_messageGlobalFlags &= ~(MESSAGE_SHOP_LAYOUT | MESSAGE_MENU_STYLE);
    switch (mode) {
        case 1:
            g_messageGlobalFlags |= MESSAGE_MENU_STYLE;
            break;
        case 2:
            g_messageGlobalFlags |= MESSAGE_SHOP_LAYOUT;
            return;
        case 3:
            g_messageGlobalFlags |= MESSAGE_SHOP_LAYOUT | MESSAGE_MENU_STYLE;
            return;
    }
}

/* 0x80048420 */
void InitMessageBoxes(void)
{
    int i;
    for (i = 0; i < 5; i++) {
        MessageWindow *window = &g_messageBoxes[i];
        window->flags = 0;
        window->index = (uint8_t)i;
        window->script = 0;
        window->pageStart = 0;
        window->textTable = 0;
        window->renderReturn = 0;
        window->scriptReturn = 0;
    }
    g_messageGlobalFlags = 0;
    g_waitingMessageBoxes = 0;
}

#define CHOICE_COLUMN_WIDTH (g_englishVersion ? 2 : 12)

/* 0x8004C988 */
int MoveChoiceCursor(MessageWindow *window, int canCancel)
{
    uint8_t k;
    uint8_t decided = 0;
    uint8_t playSound = 1;
    if (!(window->flags & MSGWIN_CHOICE)) {
        window->flags |= MSGWIN_CHOICE;
        window->flags &= ~8u;
        k = (window->flags & MSGWIN_CHOICE_MASK) >> MSGWIN_CHOICE_SHIFT;
        window->flags = (window->flags & ~MSGWIN_CHOICE_MASK) | ((uint32_t)k << MSGWIN_CHOICE_SHIFT);
        k <<= 1;
        window->choiceColumn = window->script[k + 3];
        window->choiceLine = window->script[k + 4];
        if (window->flags & MSGWIN_LIST_MODE) {
            window->choiceCursorX = window->choiceTargetX = window->choiceColumn * 12 - 8;
            window->choiceCursorY = window->choiceTargetY = GetMessageLineY(window, window->choiceLine) + 7;
        } else {
            window->choiceCursorX = window->choiceTargetX = window->choiceColumn * CHOICE_COLUMN_WIDTH;
            window->choiceCursorY = window->choiceTargetY = GetMessageLineY(window, window->choiceLine);
        }
        window->choiceStepX = window->choiceStepY = 0;
        g_messageGlobalFlags &= ~MESSAGE_CHOICE_DECIDED;
        window->savedRepeatRates = (g_controller0RepeatRate * 256) | g_controller0RepeatDelay;
        SetControllerRepeatRates(15, 3);
    } else {
        /* Start does not confirm a choice in either version. */
        if (g_controller0.pressed & CONFIRM_BUTTON) {
            if (!(window->flags & MSGWIN_TYPING_SOUND)) {
                if (window->flags & MSGWIN_LIST_MODE)
                    playSound = 0;
            }
            if (playSound)
                PlaySound(SOUND_MENU_CONFIRM);
            decided = 1;
        } else if (canCancel != 0 && (g_controller0.pressed & CANCEL_BUTTON)) {
            window->flags = (window->flags & ~MSGWIN_CHOICE_MASK) |
                            (((uint32_t)window->script[2] << MSGWIN_CHOICE_SHIFT) & MSGWIN_CHOICE_MASK);
            if (!(window->flags & MSGWIN_TYPING_SOUND)) {
                if (window->flags & MSGWIN_LIST_MODE)
                    playSound = 0;
            }
            if (playSound)
                PlaySound(SOUND_MENU_CANCEL);
            decided = 1;
        }
        if (decided) {
            window->flags |= 8u | MSGWIN_ANSWERED;
            window->flags &= ~MSGWIN_CHOICE;
            window->color = window->prevColor;
            window->shade = 8;
            window->script += 2;
            k = *window->script++;
            window->script += k * 2;
            g_messageGlobalFlags |= MESSAGE_CHOICE_DECIDED;
            k = (window->flags & MSGWIN_CHOICE_MASK) >> MSGWIN_CHOICE_SHIFT;
            g_messageGlobalFlags &= ~MESSAGE_CHOICE_MASK((uint8_t)window->index);
            g_messageGlobalFlags |= (uint32_t)k << ((uint8_t)window->index << 2);
            SetControllerRepeatRates((uint8_t)window->savedRepeatRates, (uint8_t)(window->savedRepeatRates >> 8));
        }
    }
    return 0;
}

/* Message command FB 38 entry count targets[count] shows `entry` (a choice) in a child window. It then continues
   with the target listed for the answer given there, which it reads from the child's 4 bits in g_messageGlobalFlags. */
/* 0x8004E318 */
uint32_t AskInChildBoxAndBranch(MessageWindow *window)
{
    uint8_t entry;
    if (!(window->flags & MSGWIN_BUSY)) {
        window->flags |= MSGWIN_BUSY;
        entry = window->script[2];
        if (window->textTable)
            window->childWindow = OpenMessageBox(MESSAGE_BOX_ANY_FREE, window->textTable, entry);
    } else if (!GetMessageBoxStatus(window->childWindow)) {
        uint8_t count, choice;
        int shift;
        shift = window->childWindow * 4;
        choice = (g_messageGlobalFlags & (0xFu << shift)) >> shift;
        window->flags &= ~MSGWIN_BUSY;
        window->script += 3;
        count = *window->script++;
        entry = window->script[choice];
        if (entry != 0xFF && window->textTable) {
            window->flags &= ~MSGWIN_ANIMATED;
            SwitchToMessage(window, entry);
        } else
            window->script += count;
    }
    return MSG_STEP_WAIT;
}

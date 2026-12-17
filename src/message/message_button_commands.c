#include "controller.h"
#include "gameplay_state.h"
#include "message_button_names.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"

/* 0x8004D3F8 */
uint32_t InsertButtonName(MessageWindow *window)
{
    uint8_t layout;
    uint8_t button;
    uint16_t *textEntry;
    if (window->scriptReturn == 0) {
        if (g_controller0.type == CONTROLLER_TYPE_ANALOG)
            layout = g_gameplayState.buttonSettings.values.analogButtonLayout + 3;
        else
            layout = g_gameplayState.buttonSettings.values.buttonLayout;
        window->script += 2;
        button = *window->script++;
        window->scriptReturn = window->script;
        button = g_layoutButtonNames[layout].names[button];
        textEntry = &g_buttonNameTexts[button];
        window->script = (uint8_t *)g_buttonNameTexts + *textEntry;
    }
    return MSG_STEP_NEXT;
}

/* 0x8004D4A0 */
void DrawButtonName(MessageWindow *window)
{
    uint8_t layout;
    uint8_t button;
    uint16_t *textEntry;
    if (g_controller0.type == CONTROLLER_TYPE_ANALOG)
        layout = g_gameplayState.buttonSettings.values.analogButtonLayout + 3;
    else
        layout = g_gameplayState.buttonSettings.values.buttonLayout;
    window->render += 2;
    button = *window->render++;
    window->renderReturn = window->render;
    button = g_layoutButtonNames[layout].names[button];
    textEntry = &g_buttonNameTexts[button];
    window->render = (uint8_t *)g_buttonNameTexts + *textEntry;
}

/* 0x8004B458 */
int MoveMenuCursorByLayout(MessageWindow *window)
{
    /* The script lists a column and line byte pair per choice; entry is the offset of the chosen pair. */
    signed char entry;
    uint8_t layoutSize;
    uint32_t buttons;
    uint8_t best;
    uint8_t i;
    uint8_t distance;
    entry = (window->flags & MSGWIN_CHOICE_MASK) >> (MSGWIN_CHOICE_SHIFT - 1);
    layoutSize = window->script[2] * 2;
    if (layoutSize <= 4) {
        buttons = g_controller0.pressed;
    } else {
        buttons = g_controller0.repeat;
    }
    { /* save list */
        const int kept = SaveListMoveCursor(window, entry >> 1, buttons);
        if (kept >= 0) {
            return kept;
        }
    } /* end of save list */
    best = 0xff;
    if (buttons & PAD_UP) {
        for (i = 0; i < layoutSize; i += 2) {
            if (window->choiceColumn == window->script[i + 3]) {
                distance = -window->script[i + 4] + window->choiceLine;
                if (distance != 0 && best >= distance) {
                    best = distance;
                    entry = i;
                }
            }
        }
    } else if (buttons & PAD_DOWN) {
        for (i = 0; i < layoutSize; i += 2) {
            if (window->choiceColumn == window->script[i + 3]) {
                distance = window->script[i + 4];
                distance -= window->choiceLine;
                if (distance != 0 && best >= distance) {
                    best = distance;
                    entry = i;
                }
            }
        }
    }
    window->choiceColumn = window->script[entry + 3];
    window->choiceLine = window->script[entry + 4];
    best = 0xff;
    if (buttons & PAD_LEFT) {
        for (i = 0; i < layoutSize; i += 2) {
            if (window->choiceLine == window->script[i + 4]) {
                distance = -window->script[i + 3] + window->choiceColumn;
                if (distance != 0 && best >= distance) {
                    best = distance;
                    entry = i;
                }
            }
        }
    } else if (buttons & PAD_RIGHT) {
        for (i = 0; i < layoutSize; i += 2) {
            if (window->choiceLine == window->script[i + 4]) {
                distance = window->script[i + 3];
                distance -= window->choiceColumn;
                if (distance != 0 && best >= distance) {
                    best = distance;
                    entry = i;
                }
            }
        }
    }
    if (entry >= layoutSize) {
        entry = layoutSize - 2;
    }
    if (entry < 0) {
        entry = 0;
    }
    return entry >> 1;
}
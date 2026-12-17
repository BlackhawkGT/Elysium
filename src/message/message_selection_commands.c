#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"
#include "message_window_views.h"
#include "scalar_types.h"

/* 0x8004C7C8 */
void HighlightChoice(MessageWindow *window)
{
    uint8_t glyph = 0x10;
    uint8_t *text = &glyph;
    uint8_t selected = 0;
    uint8_t index;
    uint32_t flags;
    window->render += 2;
    flags = window->flags;
    window->penX += 12;
    if (flags & MSGWIN_CHOICE) {
        index = *window->render++;
        selected = index == (((MessageWindowFlags *)window)->bytes.choice & 0xF);
    } else {
        if (flags & 8) {
            index = *window->render;
            if (index == ((flags & MSGWIN_CHOICE_MASK) >> MSGWIN_CHOICE_SHIFT)) {
                selected = 1;
            }
        }
        window->render++;
    }
    if (selected) {
        window->color = window->baseColor;
        window->shade = 8;
    } else if (window->flags & MSGWIN_LIST_MODE) {
        window->color = 6;
        window->shade = 8;
    } else {
        window->color = window->baseColor;
        window->shade = 4;
    }
    if (window->flags & MSGWIN_LIST_MODE) {
        EmitMessageGlyph(((uint32_t)window->color << 19) | (((uint32_t)(window->penY + 6) & 0x1ff) << 10) |
                             ((window->penX - 8) & 0x3ff),
                         &text, 0, window->layer);
    }
}

/* 0x8004C938 */
void SkipChoicesWhenDrawing(MessageWindow *window)
{
    unsigned int count;
    uint8_t *render;
    window->render += 2;
    render = window->render;
    count = *render++;
    window->shade = 8;
    window->render = render + count * 2;
}

/* 0x8004C918 */
uint32_t ShowChoices(MessageWindow *state)
{
    return (uint32_t)MoveChoiceCursor(state, 0);
}

/* 0x8004C968 */
uint32_t ShowCancelableChoices(MessageWindow *state)
{
    return (uint32_t)MoveChoiceCursor(state, 1);
}

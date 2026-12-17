#include "drill_bon.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"
#include "message_window_views.h"
#include "render_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x8004CC30 */
uint32_t BranchOnChoice(MessageWindow *window)
{
    uint8_t count, destination, choice;
    window->script += 2;
    choice = ((MessageWindowFlags *)window)->bytes.choice;
    count = *window->script++;
    destination = window->script[choice & 0xF];
    if (destination != 0xFF && window->textTable) {
        window->flags &= ~MSGWIN_ANIMATED;
        SwitchToMessage(window, destination);
    } else
        window->script += count;
    return MSG_STEP_WAIT;
}

/* 0x8004CCE4 */
uint32_t OpenChildBox(MessageWindow *window)
{
    signed char target;
    uint8_t entry;
    window->script += 2;
    target = (signed char)*window->script++;
    entry = *window->script++;
    if (window->textTable)
        window->childWindow = OpenMessageBox(target, window->textTable, entry);
    return MSG_STEP_WAIT;
}

/* 0x8004CD48 */
uint32_t OpenBoxForChoice(MessageWindow *window)
{
    signed char target;
    uint8_t count, entry, choice;
    window->script += 2;
    target = (signed char)*window->script++;
    choice = ((MessageWindowFlags *)window)->bytes.choice;
    count = *window->script++;
    entry = window->script[choice & 0xF];
    if (entry != 0xFF && window->textTable)
        window->childWindow = OpenMessageBox(target, window->textTable, entry);
    window->script += count;
    return MSG_STEP_WAIT;
}

/* 0x8004CE08 */
uint32_t OpenBoxIfChosen(MessageWindow *window)
{
    uint8_t choice, entry, lastChoice;
    signed char target;
    window->script += 2;
    choice = *window->script++;
    target = (signed char)*window->script++;
    lastChoice = ((MessageWindowFlags *)window)->bytes.choice;
    entry = *window->script++;
    if ((lastChoice & 0xF) == choice && window->textTable)
        window->childWindow = OpenMessageBox(target, window->textTable, entry);
    return MSG_STEP_WAIT;
}

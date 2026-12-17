#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_progress.h"
#include "message_window.h"
#include "render_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x8004EBBC */
void SelectRecordTime(MessageWindow *window)
{
    signed char index;
    BestTimeRecord *record;
    window->render += 2;
    index = (signed char)*window->render++;
    if (index < 0)
        index = (signed char)window->recordIndex;
    if (index < 5) {
        record = &g_bestTimeRecords[index];
        window->number = index + 1;
        window->number += SaveListFirstSlot(window); /* save list */
        window->destination = record->destination;
        window->value = record->time;
    } else {
        if (!SaveListRowOut(window, index)) { /* save list */
        window->number = -1;
        window->value = -2;
        window->destination = 0;
        } /* end of save list */
    }
}

/* 0x8004EC44 */
uint32_t BranchOnRegionCounter(MessageWindow *window)
{
    uint8_t counter = window->script[2];
    uint8_t threshold = window->script[3];
    uint8_t destination;
    if (counter >= 8)
        counter = 0;
    if (g_saveGameplayState.regionChanges.counters[counter] >= threshold)
        destination = window->script[4];
    else
        destination = window->script[5];
    if (destination != 0xFF) {
        window->flags &= ~MSGWIN_ANIMATED;
        SwitchToMessage(window, destination);
    } else
        window->script += 6;
    return MSG_STEP_NEXT;
}

/* Message command FB 44 continues the text with travel destination name `destination` until its FB 1F. The name
   table starts with one 16-bit byte offset per name. */
/* 0x8004EB40 */
uint32_t InsertDestinationName(MessageWindow *window)
{
    uint8_t destination = window->destination;
    uint16_t *entry;
    window->script += 3;
    window->scriptReturn = window->script;
    entry = &g_destinationNames[destination];
    window->script = (uint8_t *)g_destinationNames + *entry;
    return MSG_STEP_NEXT;
}

/* The render pass's side of InsertDestinationName. It draws travel destination name `destination` until its FB 1F. */
/* 0x8004EB80 */
void DrawDestinationName(MessageWindow *window)
{
    uint8_t destination = window->destination;
    uint16_t *entry;
    window->render += 3;
    window->renderReturn = window->render;
    entry = &g_destinationNames[destination];
    window->render = (uint8_t *)g_destinationNames + *entry;
}

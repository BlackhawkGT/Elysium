#include "message_flags.h"
#include "message_data.h"
#include "message_functions.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_window.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x8004ED58 */
void SelectHighScoreWhenDrawing(MessageWindow *window)
{
    signed char entry;
    SavedHighScoreData *record;
    window->render += 2;
    entry = (signed char)*window->render++;
    if (entry < 0)
        entry = window->recordIndex;
    if (entry < 9) {
        record = &g_highScores[entry];
        window->recordIndex = entry;
        window->value = record->values.score;
    } else
        window->value = -1;
}

/* 0x8004ECE0 */
uint32_t SelectHighScore(MessageWindow *window)
{
    signed char entry;
    SavedHighScoreData *record;
    window->script += 2;
    entry = (signed char)*window->script++;
    if (entry < 0)
        entry = window->recordIndex;
    if (entry < 9) {
        record = &g_highScores[entry];
        window->recordIndex = entry;
        window->value = record->values.score;
    } else
        window->value = -1;
    return MSG_STEP_NEXT;
}

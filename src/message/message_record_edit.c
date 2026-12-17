#include "message_flags.h"
#include "message_data.h"
#include "message_functions.h"
#include "controller.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_window.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x8004F16C */
uint32_t ResetHighScoreInitials(MessageWindow *window)
{
    signed char entry;
    window->script += 2;
    entry = (signed char)*window->script++;
    if (entry < 0)
        entry = window->recordIndex;
    if (entry < 9) {
        SavedHighScoreData *record = &g_highScores[entry];
        /* The discs use glyph numbers instead of ASCII letters. */
        record->values.initials[0] = INITIALS_LETTER_A;
        record->values.initials[1] = INITIALS_LETTER_A;
        record->values.initials[2] = INITIALS_LETTER_A;
        record->values.initialsEnd = 0xFF;
        window->editPosition = -1;
    }
    return MSG_STEP_NEXT;
}

/* 0x8004EFAC */
uint32_t EnterHighScoreInitials(MessageWindow *window)
{
    int done = 0;
    signed char index = (signed char)window->script[2];
    SavedHighScoreData *entry;
    signed char character;
    if (index < 0)
        index = window->recordIndex;
    if (!(window->flags & MSGWIN_EDIT_INITIALS)) {
        window->flags |= MSGWIN_EDIT_INITIALS;
        window->editPosition = 0;
        window->initials[0] = 0;
        window->initials[1] = 0;
        window->initials[2] = 0;
    } else if (index < 9) {
        entry = &g_highScores[index];
        /* The confirm and cancel buttons differ between versions. */
        if (g_controller0Pressed & (PAD_RIGHT | CONFIRM_BUTTON))
            window->editPosition++;
        else if (g_controller0Pressed & (PAD_LEFT | CANCEL_BUTTON))
            window->editPosition--;
        if (window->editPosition == 3 && (g_controller0Pressed & CONFIRM_BUTTON))
            done = 1;
        if (window->editPosition < 0)
            window->editPosition = 0;
        else if (window->editPosition > 2)
            window->editPosition = 2;
        character = window->initials[window->editPosition];
        if (g_controller0.repeat & PAD_UP)
            character--;
        else if (g_controller0.repeat & PAD_DOWN)
            character++;
        if (character < 0)
            character = 43;
        else if (character >= 44)
            character = 0;
        window->initials[window->editPosition] = character;
        {
            uint16_t *letter = entry->values.initials;
            letter += window->editPosition;
            *letter = (g_englishVersion ? g_initialsLetters : g_initialsLettersJapanese)[character];
        }
        if (done) {
            window->flags &= ~MSGWIN_EDIT_INITIALS;
            window->pageStart = window->script + 3;
            return MSG_STEP_NEXT;
        }
    }
    return MSG_STEP_WAIT;
}

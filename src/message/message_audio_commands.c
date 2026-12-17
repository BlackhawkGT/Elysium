#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"
#include "render_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "main_tables.h"

/* Message command FB 1D keeps typed characters silent. */
/* 0x8004D1B8 */
uint32_t TurnTypingSoundOff(MessageWindow *window)
{
    window->flags &= ~MSGWIN_TYPING_SOUND;
    window->script += 2;
    return MSG_STEP_NEXT;
}

/* Message command FB 1F ends an inserted string. Reading goes back to the saved script position. */
/* 0x8004D1F0 */
uint32_t FinishInsertedText(MessageWindow *window)
{
    uint8_t *cursor = window->scriptReturn;
    window->scriptReturn = 0;
    window->script = cursor;
    return MSG_STEP_NEXT;
}

/* When drawing, command FB 1F ends an inserted string, and drawing goes back to the saved text position. */
/* 0x8004D204 */
void FinishDrawingInsertedText(MessageWindow *window)
{
    uint8_t *cursor = window->renderReturn;
    window->renderReturn = 0;
    window->render = cursor;
}

/* 0x8004D054 */
uint32_t PlayTextSound(MessageWindow *window)
{
    uint16_t sound;
    window->script += 2;
    sound = (window->script[0] << 8) | window->script[1];
    window->script += 2;
    PlaySound(sound);
    return MSG_STEP_NEXT;
}

/* 0x8004D194 */
uint32_t TurnTypingSoundOn(MessageWindow *window)
{
    window->flags |= MSGWIN_TYPING_SOUND;
    window->script += 2;
    return MSG_STEP_NEXT;
}

/* 0x8004D1E0 */
uint32_t IgnoreTextCommand(void *state)
{
    return MSG_STEP_NEXT;
}

/* 0x8004D13C */
uint32_t WaitForVoiceLine(MessageWindow *window)
{
    if (!(window->flags & MSGWIN_VOICE_PLAYING) && IsCurrentStreamStopped())
        window->script += 2;
    return MSG_STEP_WAIT;
}

/* 0x8004D098 */
uint32_t StartVoiceLine(MessageWindow *window)
{
    if (!(window->flags & MSGWIN_BUSY)) {
        window->flags |= MSGWIN_BUSY;
        PlayVoiceClip((window->script[3] << 16) | (window->script[4] << 8) | window->script[5]);
        window->flags |= MSGWIN_VOICE_STARTING | MSGWIN_VOICE_PLAYING;
    } else if (IsCurrentStreamPlaying()) {
        window->script += 6;
        window->flags &= ~(MSGWIN_VOICE_STARTING | MSGWIN_BUSY);
        return MSG_STEP_NEXT;
    }
    return MSG_STEP_WAIT;
}

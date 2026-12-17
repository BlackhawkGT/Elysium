#include "audio_functions.h"
#include "game_functions.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "main_disc_requests.h"
#include "main_state_words.h"

/* 0x80048F34 */
void StopMessageVoices(void)
{
    unsigned int index = 4;
    MessageWindow *slot;
    do {
        uint32_t flags;
        slot = &g_messageBoxes[index];
        flags = slot->flags;
        if (flags & MSGWIN_VOICE_PLAYING) {
            if ((flags & MSGWIN_BUSY) && (flags & MSGWIN_VOICE_STARTING)) {
                PauseCurrentStream();
                slot->flags &= ~(MSGWIN_VOICE_PLAYING | MSGWIN_VOICE_STARTING | MSGWIN_BUSY);
                slot->script += 6;
            } else {
                BeginCurrentStreamFade(4);
                slot->flags &= ~MSGWIN_VOICE_PLAYING;
            }
        }
    } while (index-- > 0);
}

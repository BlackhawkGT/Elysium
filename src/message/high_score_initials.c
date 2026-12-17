#include "message_data.h"
#include "message_flags.h"
#include "message_script_encoding.h"
#include "message_window.h"

/* clang-format off */
signed char g_initialsText[40] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};
/* clang-format on */

/* 0x8004EDCC */
void DrawHighScoreInitials(MessageWindow *window)
{
    short length = 0;
    signed char rank;
    short i;
    SavedHighScoreData *initial;
    signed char left;
    signed char right;

    window->render += 2;
    rank = *window->render++;
    if (rank < 0) {
        rank = window->recordIndex;
    }
    if (rank < 9) {
        i = 0;
        initial = &g_highScores[rank];
        do {
            if ((window->flags & MSGWIN_EDIT_INITIALS) != 0) {
                g_initialsText[length++] = MESSAGE_COMMAND;
                g_initialsText[length++] = MSGCMD_CHANGE_TEXT_COLOR;
                if (window->editPosition == i) {
                    g_initialsText[length++] = 0;
                } else {
                    g_initialsText[length++] = 0x80;
                }
            }
            if (g_englishVersion) {
                if (initial->values.initials[i] < 107) {
                    left = (12 - g_optionFontGlyphWidths[initial->values.initials[i]]) / 2;
                    right = 12 - left;
                    right -= g_optionFontGlyphWidths[initial->values.initials[i]];
                } else {
                    right = left = 0;
                }
                g_initialsText[length++] = MESSAGE_COMMAND;
                g_initialsText[length++] = MSGCMD_MOVE_TEXT_X;
                g_initialsText[length++] = left;
            }
            if ((initial->values.initials[i] >> 8) >= MESSAGE_TWO_BYTE_FIRST) {
                g_initialsText[length++] = initial->values.initials[i] >> 8;
            }
            g_initialsText[length++] = initial->values.initials[i];
            if (g_englishVersion) {
                g_initialsText[length++] = MESSAGE_COMMAND;
                g_initialsText[length++] = MSGCMD_MOVE_TEXT_X;
                g_initialsText[length++] = right;
            }
            i++;
        } while (i < 3);
        if ((window->flags & MSGWIN_EDIT_INITIALS) != 0) {
            g_initialsText[length++] = MESSAGE_COMMAND;
            g_initialsText[length++] = MSGCMD_CHANGE_TEXT_COLOR;
            g_initialsText[length++] = 0;
        }
    }
    g_initialsText[length] = MESSAGE_COMMAND;
    g_initialsText[length + 1] = MSGCMD_FINISH_INSERTED_TEXT;
    window->renderReturn = window->render;
    window->render = (uint8_t *)g_initialsText;
}

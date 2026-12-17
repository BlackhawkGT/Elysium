#include "ps1_libc.h"
#include "message_flags.h"
#include "message_data.h"
#include "message_functions.h"
#include "colors.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_window.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "audio_functions.h"
#include "controller.h"
#include "message_callback_tables.h"
#include "message_script_encoding.h"
#include "sound_names.h"
#include "main_disc_requests.h"
#include "main_state_words.h"
#include "main_tables.h"

/* 0x80049E5C */
void PrepareMessageWindowGeometry(MessageWindow *window)
{
    if ((window->flags & MSGWIN_ANIMATED) && (unsigned int)(window->openPhase - 2) < 3 && window->frameSize.w != 0 &&
        window->frameSize.h != 0) {
        g_messageBoxFrameStyles[window->openStyle >> 4](window);
    }
}

/* 0x80049EE4 */
void UpdateMessageWindowGeometry(MessageWindow *window)
{
    switch (window->openPhase) {
        case 1:
            window->framePos.x = window->boxPos.x;
            window->framePos.y = window->boxPos.y;
            window->animStepX = (uint16_t)window->boxSize.w >> 2;
            window->animStepY = (uint16_t)window->boxSize.h >> 2;
            window->frameSize.w = 0;
            window->frameSize.h = 0;
            if (!window->animStepX)
                window->animStepX = 1;
            if (!window->animStepY)
                window->animStepY = 1;
            break;
        case 2:
            window->frameSize.w += (uint16_t)window->animStepX;
            window->frameSize.h += (uint16_t)window->animStepY;
            break;
        case 4:
            window->frameSize.w -= (uint16_t)window->animStepX;
            window->frameSize.h -= (uint16_t)window->animStepY;
            break;
    }
}

/* 0x8004A2A8 */
void AnimateMessageBoxFromCenterFast(MessageWindow *window)
{
    switch (window->openPhase) {
        case 1:
            window->framePos.x = (window->boxSize.w >> 1) + window->boxPos.x;
            window->framePos.y = (window->boxSize.h >> 1) + window->boxPos.y;
            window->frameSize.w = 0;
            window->frameSize.h = 0;
            window->animStepX = (uint16_t)window->boxSize.w >> 2;
            window->animStepY = (uint16_t)window->boxSize.h >> 2;
            break;
        case 2:
            window->framePos.x -= (uint16_t)window->animStepX;
            window->framePos.y -= (uint16_t)window->animStepY;
            window->frameSize.w += (uint16_t)window->animStepX << 1;
            window->frameSize.h += (uint16_t)window->animStepY << 1;
            if (window->framePos.x <= window->boxPos.x) {
                window->framePos.x = window->boxPos.x;
                window->animStepX = (uint16_t)window->boxSize.w >> 1;
            }
            if (window->framePos.y <= window->boxPos.y) {
                window->framePos.y = window->boxPos.y;
                window->animStepY = (uint16_t)window->boxSize.h >> 1;
            }
            break;
        case 4:
            window->framePos.x += (uint16_t)window->animStepX;
            window->framePos.y += (uint16_t)window->animStepY;
            window->frameSize.w -= (uint16_t)window->animStepX << 1;
            window->frameSize.h -= (uint16_t)window->animStepY << 1;
            break;
    }
}

/* 0x80049C80 */
void UpdateMessageBoxMode(MessageWindow *window)
{
    uint32_t frameSize, boxSize;
    uint8_t flags;
    g_messageBoxOpenAnimations[window->openStyle & 0xF](window);
    switch (window->openPhase) {
        case 0:
            break;
        case 1:
            window->openPhase = 2;
            break;
        case 2:
            if (window->frameSize.w > window->boxSize.w)
                window->frameSize.w = window->boxSize.w;
            if (window->frameSize.h > window->boxSize.h)
                window->frameSize.h = window->boxSize.h;
            if (window->frameSize.w <= 6)
                window->frameSize.w = 6;
            if (window->frameSize.h <= 6)
                window->frameSize.h = 6;
            memcpy(&frameSize, &window->frameSize, sizeof(frameSize));
            memcpy(&boxSize, &window->boxSize, sizeof(boxSize));
            if (frameSize != boxSize)
                break;
            window->framePos.x = window->boxPos.x;
            window->framePos.y = window->boxPos.y;
            window->openPhase = 3;
            /* fall through */
        case 3:
            if (!(window->flags & (MSGWIN_WAIT_BUTTON | MSGWIN_CHOICE | MSGWIN_BUSY | MSGWIN_IN_USE))) {
                window->flags &= ~MSGWIN_OPEN;
                window->openPhase = 4;
            }
            break;
        case 4:
            if (window->frameSize.w <= 6 && window->frameSize.h <= 6) {
                window->frameSize.w = 0;
                window->frameSize.h = 0;
            } else if (window->frameSize.w > 6 || window->frameSize.h > 6) {
                if (window->frameSize.w <= 6) {
                    window->frameSize.w = 6;
                    window->animStepX = 0;
                }
                if (window->frameSize.h <= 6) {
                    window->frameSize.h = 6;
                    window->animStepY = 0;
                }
            }
            if (window->frameSize.w != 0 || window->frameSize.h != 0)
                break;
            window->openPhase = 5;
            /* fall through */
        case 5:
            flags = (uint8_t)(window->flags &= ~(MSGWIN_OPEN | MSGWIN_ANIMATED));
            if (!(flags & MSGWIN_IN_USE)) {
                window->openPhase = 0;
                window->flags = 0;
            }
            break;
    }
}

/* 0x80049FBC */
void AnimateMessageBoxFromCenter(MessageWindow *window)
{
    switch (window->openPhase) {
        case 1:
            window->framePos.x = (window->boxSize.w >> 1) + window->boxPos.x;
            window->framePos.y = (window->boxSize.h >> 1) + window->boxPos.y;
            window->frameSize.w = 0;
            window->frameSize.h = 0;
            window->animStepX = (uint16_t)window->boxSize.w >> 3;
            window->animStepY = (uint16_t)window->boxSize.h >> 3;
            break;
        case 2:
            window->framePos.x -= (uint16_t)window->animStepX;
            window->framePos.y -= (uint16_t)window->animStepY;
            window->frameSize.w += (uint16_t)window->animStepX << 1;
            window->frameSize.h += (uint16_t)window->animStepY << 1;
            if (window->framePos.x < window->boxPos.x)
                window->framePos.x = window->boxPos.x;
            if (window->framePos.y < window->boxPos.y)
                window->framePos.y = window->boxPos.y;
            break;
        case 4:
            window->framePos.x += (uint16_t)window->animStepX;
            window->framePos.y += (uint16_t)window->animStepY;
            window->frameSize.w -= (uint16_t)window->animStepX << 1;
            window->frameSize.h -= (uint16_t)window->animStepY << 1;
            break;
    }
}

/* 0x8004A120 */
void AnimateMessageBoxUnroll(MessageWindow *window)
{
    switch (window->openPhase) {
        case 1:
            window->animStage = 0;
            window->framePos.x = window->boxPos.x;
            window->framePos.y = window->boxPos.y;
            window->frameSize.w = 0;
            window->frameSize.h = 4;
            window->animStepX = (uint16_t)window->boxSize.w >> 2;
            window->animStepY = (uint16_t)window->boxSize.h >> 2;
            break;
        case 2:
            if (!window->animStage) {
                window->frameSize.w += (uint16_t)window->animStepX;
                if (window->frameSize.w >= window->boxSize.w)
                    window->animStage = 1;
            } else {
                window->frameSize.h += (uint16_t)window->animStepY;
                if (window->frameSize.h >= window->boxSize.h)
                    window->animStage = 0;
            }
            break;
        case 4:
            if (!window->animStage) {
                window->framePos.y += (uint16_t)window->animStepY;
                window->frameSize.h -= (uint16_t)window->animStepY;
                if (window->frameSize.h <= 4) {
                    window->frameSize.h = 4;
                    window->animStage = 1;
                    window->framePos.y = window->boxPos.y + window->boxSize.h - 5;
                }
            } else {
                window->framePos.x += (uint16_t)window->animStepX;
                window->frameSize.w -= (uint16_t)window->animStepX;
                if (window->frameSize.w <= 0)
                    window->frameSize.h = 0;
            }
            break;
    }
}

/* 0x800490B8 */
void UpdateMessageBoxes(void)
{
    MessageWindow *box;
    uint32_t i;
    uint32_t mask;
    uint32_t step;
    uint8_t bit;
    uint8_t pending;
    uint8_t *text;
    uint8_t op;
    uint8_t command;
    pending = 0;
    box = g_messageBoxes;
    for (i = 0; i < 5; i++, box++) {
        if (box->flags == 0)
            continue;
        bit = 1 << i;
        if (((g_controller0.pressed & CONFIRM_BUTTON) != 0 || (g_controller0.held & CANCEL_BUTTON) != 0) &&
            (box->flags & MSGWIN_NO_SKIP) == 0) {
            box->flags |= MSGWIN_FAST_FORWARD;
        }
        if ((box->flags & MSGWIN_VOICE_STARTING) == 0) {
            if ((box->flags & MSGWIN_FAST_FORWARD) != 0) {
                if ((box->flags & MSGWIN_VOICE_PLAYING) != 0) {
                    if ((box->flags & (MSGWIN_VOICE_STARTING | MSGWIN_BUSY)) == (MSGWIN_VOICE_STARTING | MSGWIN_BUSY)) {
                        PauseCurrentStream();
                        box->flags &= ~(MSGWIN_VOICE_STARTING | MSGWIN_VOICE_PLAYING | MSGWIN_BUSY);
                        box->script += 6;
                    } else {
                        BeginCurrentStreamFade(4);
                        box->flags &= ~MSGWIN_VOICE_PLAYING;
                    }
                }
            }
            if ((box->flags & MSGWIN_VOICE_PLAYING) != 0 && IsCurrentStreamStopped() != 0) {
                box->flags &= ~MSGWIN_VOICE_PLAYING;
            }
        }
        if ((box->flags & (MSGWIN_WAIT_BUTTON | MSGWIN_CHOICE | MSGWIN_BUSY | MSGWIN_IN_USE)) != 0 &&
            (box->flags & 1) != 0 && !MessageTypingRests(box)) { /* PSP options */
            mask = (box->flags & (MSGWIN_INSTANT | MSGWIN_FAST_FORWARD)) ? 0xff : 0xff00;
            do {
                if ((uint8_t)mask != 0) {
                    box->timer = 0;
                }
                text = box->script;
                op = *text;
                if (op < MESSAGE_COMMAND) {
                    step = MSG_STEP_FAST;
                    if (box->timer-- == 0) {
                        box->timer = box->typingDelay;
                        if (*box->script == MESSAGE_SPACE) {
                            step = MSG_STEP_NEXT;
                        } else {
                            if (*box->script >= MESSAGE_TWO_BYTE_FIRST) {
                                if (*box->script < MESSAGE_DOUBLE_HEIGHT_END) {
                                    box->flags |= MSGWIN_DOUBLE_HEIGHT;
                                }
                                box->script++;
                            }
                            pending |= bit;
                        }
                        box->script++;
                    }
                } else {
                    if (op == MESSAGE_END) {
                        box->script = text + 1;
                        break;
                    }
                    if (op == MESSAGE_COMMAND) {
                        command = text[1];
                    } else {
                        command = op + 4;
                    }
                    step = g_messageScriptCommands[command](box);
                    if ((box->flags & MSGWIN_NO_SKIP) != 0) {
                        box->flags &= ~MSGWIN_FAST_FORWARD;
                        mask = (box->flags & (MSGWIN_INSTANT | MSGWIN_FAST_FORWARD)) ? 0xff : 0xff00;
                    }
                    if ((step & MSG_STEP_REMASK) != 0) {
                        mask = (box->flags & (MSGWIN_INSTANT | MSGWIN_FAST_FORWARD)) ? 0xff : 0xff00;
                    }
                    if ((step & MSG_STEP_TYPED) != 0) {
                        pending |= bit;
                    }
                }
            } while ((step & mask) != 0);
        }
        if ((box->flags & 0x8001) != 0) {
            UpdateMessageBoxMode(box);
        }
        if ((box->flags & MSGWIN_TYPING_SOUND) == 0 || (box->flags & (MSGWIN_SHOP_LAYOUT | MSGWIN_MENU_STYLE)) != 0) {
            pending &= ~bit;
        }
    }
    if (pending != 0) {
        PlaySound(SOUND_MESSAGE_TYPING);
    }
}

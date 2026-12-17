#include "frame_counter.h"
#include "audio_functions.h"
#include "message_flags.h"
#include "message_data.h"
#include "message_font_data.h"
#include "message_functions.h"
#include "callbacks_entity.h"
#include "colors.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_window.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "sulphur_bottom_deck_effect_data.h"
#include "gpu_primitives.h"
#include "draw_env.h"
#include "libgpu.h"
#include "message_frame_data.h"
#include "math_macros.h"
#include "texture_pages.h"
#include "message_script_encoding.h"
#include "sound_names.h"
#include "main_disc_requests.h"
#include "main_state_words.h"

/* 0x80048760 */
void ResetMessageBox(signed char boxIndex, int clearAll)
{
    uint32_t *box;
    if (boxIndex < 5 && boxIndex >= 0) {
        box = &g_messageBoxes[boxIndex].flags;
        if ((*box & MSGWIN_VOICE_PLAYING) != 0) {
            if ((*box & MSGWIN_VOICE_STARTING) != 0) {
                PauseCurrentStream();
            } else {
                BeginCurrentStreamFade(4);
            }
        }
        if (clearAll == 0 && (*box & MSGWIN_ANIMATED) != 0) {
            *box &= 0xcf03;
        } else {
            *box = 0;
        }
        switch (boxIndex) {
            case 0:
                g_messageGlobalFlags &= ~MESSAGE_BOX0_OPEN;
                g_waitingMessageBoxes &= ~1u;
                break;
            case 1:
                g_messageGlobalFlags &= ~MESSAGE_BOX1_OPEN;
                g_waitingMessageBoxes &= ~2u;
                break;
            case 2:
                g_messageGlobalFlags &= ~MESSAGE_BOX2_OPEN;
                g_waitingMessageBoxes &= ~4u;
                break;
            case 3:
                g_messageGlobalFlags &= ~MESSAGE_BOX3_OPEN;
                g_waitingMessageBoxes &= ~8u;
                break;
            case 4:
                g_messageGlobalFlags &= ~MESSAGE_BOX4_OPEN;
                g_waitingMessageBoxes &= ~0x10u;
        }
        g_messageGlobalFlags &= ~MESSAGE_CHOICE_DECIDED;
    }
}

/* 0x800795B0 */
uint16_t g_optionFontClut[16] = { 0x7f3c, 0x7f3d, 0x7f3e, 0x7f3f, 0x7f7c, 0x7f7d, 0x7f7e, 0x7f7f,
                                  0x7fbc, 0x7fbd, 0x7fbe, 0x7fbf, 0x7ffc, 0x7ffd, 0x7ffe, 0x7fff };
/* 0x800795D0 */
MessageBorderColors g_messageBoxBorderColors = { { 0x808080, 0xf8f8f8, 0x606060 } };
/* 0x800795DC */
MessageFrameColors g_messageFrameColors = { 0xffffff, 0xc0c0c0, 0xa0a0a0, 0x808080 };
/* 0x800795EC */
signed char g_cursorWiggle[28] = { 2, 2, 2, 1, 1, 0, -1, -1, -2, -2, -2, -1, -1, 0,
                                   1, 1, 0, 1, 2, 3, 4,  5,  4,  3,  2,  1,  0,  0 };

/* 0x800498AC */
short EmitMessageGlyph(uint32_t glyph, uint8_t **text, uint32_t flags, uint8_t layer)
{
    uint8_t *textPos;
    uint32_t *packet;
    uint32_t *ot;
    uint32_t color;
    short x;
    short y;
    short palette;
    int u;
    int v;
    short width;
    short height;
    uint16_t clut;
    uint8_t page;
    uint8_t charCode;
    uint8_t row;
    uint8_t bank;

    page = 0x1f;
    x = glyph & 0x3ff;
    y = glyph >> 10 & 0x1ff;
    palette = glyph >> 19 & 7;
    color = glyph >> 23 & 0xf;
    textPos = *text;
    if (color != 0) {
        color = ((color << 16) | (color << 8) | color) * 16;
    } else {
        color = COLOR_NEUTRAL;
    }
    if (flags & MSGWIN_SMALL_GLYPHS) {
        clut = g_optionFontClut[palette];
        charCode = *textPos - 0x50;
        u = (charCode & 0x1f) * 6;
        v = (charCode >> 5) * 6 - 16;
        if (charCode == 0x39) {
            *text = ++textPos;
            return 6;
        }
        if (charCode >= 0x37) {
            x--;
            height = width = 3;
        } else if (charCode >= 0x2e) {
            width = 4;
            height = 6;
        } else {
            width = 6;
            height = 6;
        }
        if (AddMessageReading((glyph & ~0x3ffu) | (x & 0x3ff), charCode, layer)) { /* sharp letters */
            *text = ++textPos;
            return width;
        } /* end of sharp letters */
    } else if (*textPos >= MESSAGE_TWO_BYTE_FIRST && *textPos < MESSAGE_DOUBLE_HEIGHT_END) {
        uint8_t column;
        page = g_messageGlyphPages[*textPos++ - MESSAGE_TWO_BYTE_FIRST];
        bank = 0;
        if (*textPos >= 100) {
            bank = 1;
            v = (*textPos - 100) / 10 * 24;
        } else {
            row = *textPos / 10;
            v = row * 24;
        }
        height = width = 24;
        clut = g_optionFontClut[palette + bank * 8];
        column = *textPos % 10;
        u = column * 24;
    } else {
        uint8_t column;
        bank = *textPos >= 0xf9;
        clut = g_optionFontClut[palette + bank * 8];
        if (!g_englishVersion) {
            if (*textPos == 0xf8) {
                palette = (uint8_t)(textPos[1] - 0x15);
                if (palette < 4) {
                    clut = g_messageSpecialCluts[palette];
                }
            }
            width = 12;
        } else {
            if (*textPos >= 0x51 && *textPos <= 0x54) {
                palette = *textPos - 0x51;
                if (palette < 4) {
                    clut = g_messageSpecialCluts[palette];
                }
            }
            if (*textPos < 107) {
                width = g_optionFontGlyphWidths[*textPos];
            } else {
                width = 12;
            }
        }
        if (AddMessageLetter(glyph, textPos, width, layer)) { /* sharp letters */
            *text = textPos + (*textPos >= MESSAGE_DOUBLE_HEIGHT_END ? 2 : 1);
            return width;
        } /* end of sharp letters */
        if (g_englishVersion && (*textPos == 0x34 || *textPos == 0x37 || *textPos == 0x59 || *textPos == 0x5b)) {
            y++;
        }
        if (g_englishVersion && (*textPos == 0x3d || *textPos == 0x3e || *textPos == 0x46)) {
            y += 2;
        }
        if (*textPos < 0xf8) {
            row = *textPos / 20;
            v = row * 12;
        } else if (*textPos++ & 1) {
            row = *textPos / 20;
            v = row * 12;
        } else {
            row = *textPos / 20;
            v = row * 12 - 124;
        }
        height = 12;
        column = *textPos % 20;
        u = column * 12;
    }
    *text = ++textPos;
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[layer];
    GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + 2, 1);
    GPU_PACKET_FIELD(packet, DR_TPAGE, code[0]) = 0xe1000000 | page;
    packet += 2;
    GPU_PACKET_FIELD(packet, SPRT, tag) = *ot | 0x4000000;
    GPU_PACKET_FIELD(packet, SPRT, r0) = color | 0x64000000;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (uint32_t)y << 16 | (uint16_t)x;
    GPU_PACKET_FIELD(packet, SPRT, u0) = (uint32_t)clut << 16 | (v & 0xff) << 8 | (u & 0xff);
    GPU_PACKET_FIELD(packet, SPRT, w) = height << 16 | width;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 5;
    g_nextPacket = packet;
    return width;
}

/* 0x8004B708 */
void DrawMessageBoxCursors(MessageWindow *window)
{
    uint32_t value;
    uint32_t *packet;
    uint32_t *ot;
    uint16_t arrowTicks;
    short arrowFrame;
    signed char selected;
    signed char choiceOffset;
    short cursorX;
    short cursorY;
    int reached;
    uint32_t previous;
    uint16_t clut;
    int texV;

    MessageBoxClicks(window); /* native UI */
    if (window->flags & MSGWIN_NO_ARROW) {
        return;
    }
    if (window->flags & MSGWIN_WAIT_BUTTON) {
        switch (g_ticksPerFrame) {
            case 1:
                arrowTicks = g_frameCounter / 6U;
                arrowFrame = arrowTicks % 6U;
                break;
            case 2:
                arrowTicks = g_frameCounter / 3U;
                arrowFrame = arrowTicks % 6U;
                break;
            default:
                arrowTicks = g_frameCounter >> 1;
                arrowFrame = arrowTicks % 6U;
                break;
        }
        packet = g_nextPacket;
        cursorX = window->columns * (g_englishVersion ? 2 : 12) + window->x - 13;
        cursorY = window->boxPos.y + window->boxSize.h - 9;
        if (!DrawMessageBoxArrowUI(window, cursorX, cursorY, arrowFrame)) { /* native UI */
        ot = &g_currentDrawBuffer->orderingTable[window->layer];
        GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + 2, 1);
        GPU_PACKET_FIELD(packet, DR_TPAGE, code[0]) = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
        packet += 2;
        GPU_PACKET_FIELD(packet, SPRT_8, tag) = *ot | 0x3000000;
        GPU_PACKET_FIELD(packet, SPRT_8, r0) = 0x74808080;
        GPU_PACKET_FIELD(packet, SPRT_8, x0) = ((uint32_t)cursorY << 16) | cursorX;
        GPU_PACKET_FIELD(packet, SPRT_8, u0) = (short)(arrowFrame * 8 + 0x98) | 0x7fd08000;
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += 4;
        g_nextPacket = packet;
        } /* end of native UI */
    }
    value = window->flags;
    if ((value & MSGWIN_CHOICE) == 0) {
        return;
    }
    previous = (value & MSGWIN_CHOICE_MASK) >> MSGWIN_CHOICE_SHIFT;
    selected = MoveMenuCursorByLayout(window);
    SaveListWheel(window); /* save list */
    selected = MessageBoxPointedChoice(window, selected); /* native UI */
    choiceOffset = selected << 1;
    if (previous != selected) {
        window->flags =
            (window->flags & ~MSGWIN_CHOICE_MASK) | ((selected << MSGWIN_CHOICE_SHIFT) & MSGWIN_CHOICE_MASK);
        window->choiceColumn = window->script[choiceOffset + 3];
        window->choiceLine = window->script[choiceOffset + 4];
        if (window->flags & MSGWIN_LIST_MODE) {
            window->choiceTargetX = window->choiceColumn * 12 - 8;
            window->choiceTargetY = GetMessageLineY(window, window->choiceLine) + 7;
        } else {
            window->choiceTargetX = window->choiceColumn * (g_englishVersion ? 2 : 12);
            window->choiceTargetY = GetMessageLineY(window, window->choiceLine);
        }
        cursorX = window->choiceTargetX - window->choiceCursorX;
        if (ABS(cursorX) > 3) {
            window->choiceStepX = cursorX >> 1;
        } else {
            window->choiceStepX = cursorX < 0 ? -1 : 1;
        }
        cursorY = window->choiceTargetY - window->choiceCursorY;
        if (ABS(cursorY) > 3) {
            window->choiceStepY = cursorY >> 1;
        } else {
            window->choiceStepY = cursorY < 0 ? -1 : 1;
        }
        PlaySound(SOUND_MENU_CURSOR);
    }
    reached = 0;
    window->choiceCursorX += window->choiceStepX;
    window->choiceCursorY += window->choiceStepY;
    if (window->choiceStepX > 0 && window->choiceCursorX > window->choiceTargetX) {
        reached = 1;
    }
    if (window->choiceStepX < 0 && window->choiceCursorX < window->choiceTargetX) {
        reached = 1;
    }
    if (reached) {
        window->choiceStepX = 0;
        window->choiceCursorX = window->choiceTargetX;
        reached = 0;
    }
    if (window->choiceStepY > 0 && window->choiceCursorY > window->choiceTargetY) {
        reached = 1;
    }
    if (window->choiceStepY < 0 && window->choiceCursorY < window->choiceTargetY) {
        reached = 1;
    }
    if (reached) {
        window->choiceStepY = 0;
        window->choiceCursorY = window->choiceTargetY;
    }
    cursorX = g_cursorWiggle[(g_frameCounter >> 1) & 0xF] + (window->choiceCursorX + window->x) - 2;
    cursorY = window->choiceCursorY + window->y;
    if (window->baseColor != 0) {
        clut = g_optionFontClut[1];
        value = 0x9c;
        texV = 0x90;
    } else {
        clut = g_optionFontClut[0];
        value = 0xc0;
        texV = 0x90;
    }
    if (!DrawMessageBoxHandUI(window, window->choiceCursorX + window->x - 2, cursorY, clut, /* native UI */
                              window->baseColor != 0)) { /* native UI */
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[window->layer];
    GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + 2, 1);
    GPU_PACKET_FIELD(packet, DR_TPAGE, code[0]) = 0xe100021f;
    packet += 2;
    GPU_PACKET_FIELD(packet, SPRT, tag) = *ot | 0x4000000;
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = (uint32_t)cursorY << 16 | (uint16_t)cursorX;
    GPU_PACKET_FIELD(packet, SPRT, u0) = (uint32_t)clut << 16 | texV << 8 | (value & 0xff);
    GPU_PACKET_FIELD(packet, SPRT, w) = 0xc000c;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 5;
    g_nextPacket = packet;
    } /* end of native UI */
}

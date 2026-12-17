#ifndef MML2_MESSAGE_WINDOW_VIEWS_H
#define MML2_MESSAGE_WINDOW_VIEWS_H

#include "message_window.h"

typedef union MessageWindowBoundsWords {
    MessageWindow window;
    struct {
        uint8_t _00[offsetof(MessageWindow, framePos.x)];
        uint32_t framePosition;
        uint32_t frameSize;
        uint32_t boxPosition;
        uint32_t boxSize;
        uint8_t _64[0x1C];
    } words;
} MessageWindowBoundsWords;

typedef union MessageWindowFlags {
    MessageWindow window;
    struct {
        uint8_t _00;
        uint8_t choice;
        uint8_t _02[0x7E];
    } bytes;
} MessageWindowFlags;

#endif

#ifndef MML2_MESSAGE_WINDOW_H
#define MML2_MESSAGE_WINDOW_H

#include "scalar_types.h"
#include "screen_point.h"

typedef struct ScreenSize {
    int16_t w;
    int16_t h;
} ScreenSize;

typedef struct MessageWindow {
    uint32_t flags;
    int16_t timer;
    signed char index;
    uint8_t typingDelay;
    int16_t x;
    int16_t y;
    uint8_t _0C[4];
    int16_t penX;
    int16_t penY;
    uint8_t columns;
    uint8_t rows;
    uint8_t line;
    uint8_t renderLine;
    int16_t scrollY;
    uint8_t _1A;
    uint8_t shade;
    uint16_t rubyLineMask;
    signed char childWindow;
    signed char rubyExtraRows;
    uint8_t baseColor;
    uint8_t color;
    uint8_t prevColor;
    signed char layer;
    uint8_t talkAnimation;
    uint8_t playerTalkAnimation;
    uint8_t npcTalkAnimation;
    uint8_t unusedWarpByte;
    uint8_t *textTable;
    uint8_t *pageStart;
    uint8_t *script;
    uint8_t *render;
    uint8_t *scriptReturn;
    uint8_t *renderReturn;
    int16_t choiceCursorX;
    int16_t choiceCursorY;
    int16_t choiceTargetX;
    int16_t choiceTargetY;
    uint8_t choiceColumn;
    uint8_t choiceLine;
    signed char choiceStepX;
    signed char choiceStepY;
    uint8_t openStyle;
    uint8_t _4D[3];
    uint8_t openPhase;
    uint8_t animStage;
    uint8_t animStepX;
    uint8_t animStepY;
    ScreenPoint framePos;
    ScreenSize frameSize;
    ScreenPoint boxPos;
    ScreenSize boxSize;
    uint32_t value;
    uint32_t number;
    int16_t itemValue;
    uint8_t destination;
    signed char recordIndex;
    signed char editPosition;
    signed char initials[3];
    uint32_t savedRepeatRates;
    uint8_t _78[8];
} MessageWindow;

typedef union MessageWindowData {
    MessageWindow window;
    struct {
        uint8_t _00[0x24];
        uint32_t word;
        uint8_t _28[0x58];
    } talkAnimations;
} MessageWindowData;
#define MSGWIN_TYPING_SOUND 0x00010000u
#define MSG_STEP_NEXT 0x00101
#define MSG_STEP_WAIT 0x00000

#endif

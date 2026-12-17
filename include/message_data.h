#ifndef MML2_MESSAGE_DATA_H
#define MML2_MESSAGE_DATA_H

#include "scalar_types.h"
#include "message_window.h"
#include "message_flags_word.h"
#include "save_data.h"

typedef void (*MessageWindowHandler)(MessageWindow *window);

typedef struct MessageFrameColors {
    uint32_t topLeft;
    uint32_t topRight;
    uint32_t bottomLeft;
    uint32_t bottomRight;
} MessageFrameColors;

extern MessageFrameColors g_messageFrameColors;

typedef struct BestTimeRecord {
    uint8_t _00[3];
    uint8_t destination;
    uint32_t time;
} BestTimeRecord;

extern uint8_t g_warpScript[20];
extern signed char g_optionFontGlyphWidths[];

extern uint16_t g_destinationNames[];
extern uint16_t g_itemNames[];

typedef union ItemCountText {
    uint8_t script[12];
    struct {
        uint16_t lineOffset;
        char count[2];
        uint8_t slash;
        char capacity[2];
        uint8_t end[2];
        uint8_t _09[3];
    } line;
} ItemCountText;

extern ItemCountText g_itemCountText;
#define g_bestTimeRecords (*(BestTimeRecord(*)[5])(void *)g_saveSlotSummaries)
#define g_highScores (*(SavedHighScoreData(*)[9])(void *)g_saveGameplayState.highScores)
#define g_messageValue (g_messageBoxes[1].value)
extern MessageWindow g_messageBoxes[5];
extern MessageWindow g_mapBuffer1MessageBoxBackup[5];
extern MessageWindow g_mapBuffer0MessageBoxBackup[5];
extern uint32_t g_systemMessages[];
#define g_messageBox2Flags (g_messageBoxes[2].flags)
#define g_messageBox2Number (g_messageBoxes[2].number)
#define g_messageBox4Flags (g_messageBoxes[4].flags)
extern uint16_t g_initialsLetters[];
extern uint16_t g_initialsLettersJapanese[];
extern signed char g_insertedNumberText[12];
extern signed char g_insertedTimeText[12];
extern MessageWindowHandler g_messageBoxOpenAnimations[];
extern MessageWindowHandler g_messageBoxFrameStyles[];

extern signed char g_cursorWiggle[28];
extern uint16_t g_optionFontClut[16];

#include "load_game_card_scan.h"
#include "save_state_views.h"

#endif

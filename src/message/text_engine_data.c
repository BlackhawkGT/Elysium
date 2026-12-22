#include "game_functions.h"
#include "message_callback_tables.h"
#include "message_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

void SkipThreeBytesWhenDrawing(MessageWindow *window);
void DrawFurigana(MessageWindow *window);
void SkipOneByteWhenDrawing(MessageWindow *window);
void SkipFourBytesWhenDrawing(MessageWindow *window);
void SkipEightBytesWhenDrawing(MessageWindow *window);
void RestoreTextColor(MessageWindow *window);
void SkipTwoBytesWhenDrawing(MessageWindow *window);
void HighlightChoice(MessageWindow *window);
void SkipChoicesWhenDrawing(MessageWindow *window);
void SkipBranchListWhenDrawing(MessageWindow *window);
void SkipBoxListWhenDrawing(MessageWindow *window);
void SkipFiveBytesWhenDrawing(MessageWindow *window);
void SkipThirteenBytesWhenDrawing(MessageWindow *window);
void SkipSixBytesWhenDrawing(MessageWindow *window);
void SkipTwoBytesWhenDrawing2(MessageWindow *window);
void FinishDrawingInsertedText(MessageWindow *window);
void DrawItemName(MessageWindow *window);
void DrawNumber(MessageWindow *window);
void DrawButtonName(MessageWindow *window);
void DrawTime(MessageWindow *window);
void SkipSevenBytesWhenDrawing(MessageWindow *window);
void MoveTextX(MessageWindow *window);
void MoveTextY(MessageWindow *window);
void SkipThreeBytesWhenDrawing2(MessageWindow *window);
void SkipBoxListWhenDrawing2(MessageWindow *window);
void PrintZennyAmount(MessageWindow *window);
void SkipFourteenBytesWhenDrawing(MessageWindow *window);
void DrawStoredItemName(MessageWindow *window);
void SkipNineBytesWhenDrawing(MessageWindow *window);
void SkipChoiceFlagsWhenDrawing(MessageWindow *window);
void DrawDestinationName(MessageWindow *window);
void SelectRecordTime(MessageWindow *window);
void SelectHighScoreWhenDrawing(MessageWindow *window);
void DrawHighScoreInitials(MessageWindow *window);

/* 0x8006B508 */
/* What each message command does when the text is drawn. */
MessageWindowHandler g_messageDrawCommands[] = {
    NewLineWhenDrawing,
    SkipThreeBytesWhenDrawing,
    DrawFurigana,
    SkipOneByteWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipEightBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipThreeBytesWhenDrawing,
    ChangeTextColor,
    RestoreTextColor,
    SkipTwoBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipThreeBytesWhenDrawing,
    HighlightChoice,
    SkipChoicesWhenDrawing,
    SkipBranchListWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipBoxListWhenDrawing,
    SkipFiveBytesWhenDrawing,
    SkipThirteenBytesWhenDrawing,
    SkipSixBytesWhenDrawing,
    SkipTwoBytesWhenDrawing2,
    SkipTwoBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipSixBytesWhenDrawing,
    SkipTwoBytesWhenDrawing,
    SkipTwoBytesWhenDrawing,
    SkipTwoBytesWhenDrawing,
    DoNothing,
    FinishDrawingInsertedText,
    DrawItemName,
    DrawNumber,
    DrawButtonName,
    DrawTime,
    SkipTwoBytesWhenDrawing,
    SkipThreeBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipSixBytesWhenDrawing,
    SkipThreeBytesWhenDrawing,
    SkipSevenBytesWhenDrawing,
    SkipTwoBytesWhenDrawing,
    SkipThreeBytesWhenDrawing,
    SkipThreeBytesWhenDrawing,
    MoveTextX,
    MoveTextY,
    SkipThreeBytesWhenDrawing2,
    SkipTwoBytesWhenDrawing,
    SkipThreeBytesWhenDrawing,
    SkipThreeBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipSevenBytesWhenDrawing,
    SkipBoxListWhenDrawing2,
    SkipChoicesWhenDrawing,
    SkipTwoBytesWhenDrawing,
    PrintZennyAmount,
    SkipFourteenBytesWhenDrawing,
    DrawStoredItemName,
    SkipFourBytesWhenDrawing,
    SkipFiveBytesWhenDrawing,
    SkipFourBytesWhenDrawing,
    SkipFiveBytesWhenDrawing,
    SkipNineBytesWhenDrawing,
    SkipChoiceFlagsWhenDrawing,
    DrawDestinationName,
    SelectRecordTime,
    SkipTwoBytesWhenDrawing,
    SkipSixBytesWhenDrawing,
    SelectHighScoreWhenDrawing,
    DrawHighScoreInitials,
    SkipThreeBytesWhenDrawing,
    SkipThreeBytesWhenDrawing,
};

/* 0x80078F74 */
uint32_t g_waitingMessageBoxes = 0;

/* 0x80078F78 */
/* Nothing reads these in either version. */
uint8_t g_unusedMessageBoxBytes[8] = {
    0, 0, 0, 0, 0, 0, 0, 0,
};

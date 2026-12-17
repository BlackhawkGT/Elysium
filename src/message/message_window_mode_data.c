#include "message_callback_tables.h"
#include "message_data.h"
#include "message_functions.h"

uint32_t TypeFuriganaChar(MessageWindow *window);
uint32_t SkipOneTextByte(MessageWindow *window);
uint32_t CloseBoxAfterDelay(MessageWindow *window);
uint32_t AnimateBoxOpening(MessageWindow *window);
uint32_t MoveAndResizeBox(MessageWindow *window);
uint32_t WaitForOtherBox(MessageWindow *window);
uint32_t SetTextSpeed(MessageWindow *window);
uint32_t SkipThreeTextBytes(MessageWindow *window);
uint32_t SkipTwoTextBytes(MessageWindow *window);
uint32_t AnimateBoxClosing(MessageWindow *window);
uint32_t ScrollToNextPage(MessageWindow *window);
uint32_t ContinueWithMessage(MessageWindow *window);
uint32_t ShowChoices(MessageWindow *state);
uint32_t BranchOnChoice(MessageWindow *window);
uint32_t OpenChildBox(MessageWindow *window);
uint32_t OpenBoxForChoice(MessageWindow *window);
uint32_t OpenBoxIfChosen(MessageWindow *window);
uint32_t SetTalkCameraFromText(MessageWindow *window);
uint32_t BranchOnStoryProgress(MessageWindow *window);
uint32_t WaitForButtonWithArrow(MessageWindow *window);
uint32_t PlayTextSound(MessageWindow *window);
uint32_t StartVoiceLine(MessageWindow *window);
uint32_t WaitForVoiceLine(MessageWindow *window);
uint32_t TurnTypingSoundOn(MessageWindow *window);
uint32_t TurnTypingSoundOff(MessageWindow *window);
uint32_t IgnoreTextCommand(void *state);
uint32_t FinishInsertedText(MessageWindow *window);
uint32_t InsertItemName(MessageWindow *window);
uint32_t InsertNumber(MessageWindow *window);
uint32_t InsertButtonName(MessageWindow *window);
uint32_t InsertTime(MessageWindow *window);
uint32_t WaitForButtonNoArrow(MessageWindow *window);
uint32_t SetBoxPlacement(MessageWindow *window);
uint32_t SetFlagFromText(MessageWindow *window);
uint32_t ClearFlagFromText(MessageWindow *window);
uint32_t BranchOnFlag(MessageWindow *window);
uint32_t BranchOnDifficulty(MessageWindow *window);
uint32_t WaitForGameSignal(MessageWindow *window);
uint32_t ShowOrHideMegaMan(MessageWindow *window);
uint32_t SetPlayerInEventFromText(MessageWindow *window);
uint32_t SetBoxDrawLayer(MessageWindow *window);
uint32_t WaitForButtonOrChildBox(MessageWindow *window);
uint32_t SetTalkAnimation(MessageWindow *window);
uint32_t ChangePlayerLife(MessageWindow *window);
uint32_t ChangeSpecialWeaponEnergy(MessageWindow *window);
uint32_t SetFlagFromText2(MessageWindow *window);
uint32_t AddToCounterOrZenny(MessageWindow *window);
uint32_t AskInChildBoxAndBranch(MessageWindow *window);
uint32_t ShowCancelableChoices(MessageWindow *state);
uint32_t UseListLayout(MessageWindow *window);
uint32_t WarpToArea(MessageWindow *window);
uint32_t InsertStoredItemName(MessageWindow *window);
uint32_t ChangeReputation(MessageWindow *window);
uint32_t BranchOnReputation(MessageWindow *window);
uint32_t ChangeUpgradeCostMeter(MessageWindow *window);
uint32_t BranchOnUpgradeCostMeter(MessageWindow *window);
uint32_t BranchIfCounterAtLeast(MessageWindow *window);
uint32_t SetFlagForChoice(MessageWindow *window);
uint32_t InsertDestinationName(MessageWindow *window);
uint32_t BranchOnRegionCounter(MessageWindow *window);
uint32_t SelectHighScore(MessageWindow *window);
uint32_t EnterHighScoreInitials(MessageWindow *window);
uint32_t ResetHighScoreInitials(MessageWindow *window);
void UpdateMessageWindowGeometry(MessageWindow *window);
void AnimateMessageBoxFromCenter(MessageWindow *window);
void AnimateMessageBoxUnroll(MessageWindow *window);
void AnimateMessageBoxFromCenterFast(MessageWindow *window);
void DrawBlueMessageFrame(MessageWindow *window);
void DrawSolidMessageFrame(MessageWindow *window);
void DrawShadedMessageFrame(MessageWindow *window);
void DrawThinMessageFrame(MessageWindow *window);
void DrawDarkBlueMessageFrame(MessageWindow *window);

/* 0x8006B3D8 */
/* What each message command does while the text is typed. */
uint32_t (*g_messageScriptCommands[])() = {
    StartNewLine,
    WaitThenNewPage,
    TypeFuriganaChar,
    SkipOneTextByte,
    CloseBoxAfterDelay,
    AnimateBoxOpening,
    MoveAndResizeBox,
    WaitForOtherBox,
    PauseText,
    SetTextSpeed,
    SkipThreeTextBytes,
    SkipTwoTextBytes,
    AnimateBoxClosing,
    ScrollToNextPage,
    ContinueWithMessage,
    SkipThreeTextBytes,
    ShowChoices,
    BranchOnChoice,
    OpenChildBox,
    OpenBoxForChoice,
    OpenBoxIfChosen,
    SetTalkCameraFromText,
    BranchOnStoryProgress,
    SkipTwoTextBytes,
    WaitForButtonWithArrow,
    PlayTextSound,
    StartVoiceLine,
    WaitForVoiceLine,
    TurnTypingSoundOn,
    TurnTypingSoundOff,
    IgnoreTextCommand,
    FinishInsertedText,
    InsertItemName,
    InsertNumber,
    InsertButtonName,
    InsertTime,
    WaitForButtonNoArrow,
    SetBoxPlacement,
    SetFlagFromText,
    ClearFlagFromText,
    BranchOnFlag,
    SetTextSkippable,
    BranchOnDifficulty,
    WaitForGameSignal,
    ShowOrHideMegaMan,
    SetPlayerInEventFromText,
    SkipThreeTextBytes,
    SkipThreeTextBytes,
    SetBoxDrawLayer,
    SkipTwoTextBytes,
    WaitForButtonOrChildBox,
    SetTalkAnimation,
    ChangePlayerLife,
    ChangeSpecialWeaponEnergy,
    SetFlagFromText2,
    AddToCounterOrZenny,
    AskInChildBoxAndBranch,
    ShowCancelableChoices,
    UseListLayout,
    SkipTwoTextBytes,
    WarpToArea,
    InsertStoredItemName,
    ChangeReputation,
    BranchOnReputation,
    ChangeUpgradeCostMeter,
    BranchOnUpgradeCostMeter,
    BranchIfCounterAtLeast,
    SetFlagForChoice,
    InsertDestinationName,
    SkipThreeTextBytes,
    SkipTwoTextBytes,
    BranchOnRegionCounter,
    SelectHighScore,
    SkipThreeTextBytes,
    EnterHighScoreInitials,
    ResetHighScoreInitials,
};

/* 0x8006B6A4 */
MessageWindowHandler g_messageBoxOpenAnimations[] = {
    UpdateMessageWindowGeometry,
    AnimateMessageBoxFromCenter,
    AnimateMessageBoxUnroll,
    AnimateMessageBoxFromCenterFast,
};

/* 0x8006B6B4 */
MessageWindowHandler g_messageBoxFrameStyles[] = {
    DrawBlueMessageFrame, DrawSolidMessageFrame,    DrawShadedMessageFrame,
    DrawThinMessageFrame, DrawDarkBlueMessageFrame, DrawThinMessageFrame,
};

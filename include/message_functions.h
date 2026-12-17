#ifndef MML2_MESSAGE_FUNCTIONS_H
#define MML2_MESSAGE_FUNCTIONS_H

#include "message_window.h"

void ApplyMessageTalkAnimation(MessageWindow *window);
uint32_t SetTextSkippable(MessageWindow *window);
uint32_t StartNewLine(MessageWindow *window);
void PrepareMessageWindowGeometry(MessageWindow *window);
void ChangeTextColor(MessageWindow *window);
uint32_t PauseText(MessageWindow *window);

uint32_t WaitThenNewPage(MessageWindow *window);
void NewLineWhenDrawing(MessageWindow *window);
void BeginMessagePage(MessageWindow *window);

short EmitMessageGlyph(uint32_t glyph, uint8_t **text, uint32_t flags, uint8_t layer);
void ParseMessageScriptSegment(uint32_t code, uint8_t *base, short index, uint32_t flags);

void StopMessageVoices(void);
void ResetAllMessageBoxes(int clearAll);
int GetMessageLineY(MessageWindow *window, int index);

void SetMessageGlobalModeFlags(signed char mode);
void UpdateMessageSystem(void);
void UpdateMessageBoxMode(MessageWindow *window);
void DrawMessageBoxCursors(MessageWindow *window);

int MoveMenuCursorByLayout(MessageWindow *window);

int MoveChoiceCursor(MessageWindow *window, int canCancel);
void UpdateMessageBoxes(void);

#endif

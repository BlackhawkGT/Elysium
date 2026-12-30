#ifndef MML2_TITLE_SCREEN_H
#define MML2_TITLE_SCREEN_H

#include "scalar_types.h"

typedef struct TitleScreen {
    union {
        struct {
            signed char state;
            signed char phase;
        } bytes;
        int16_t stateAndPhase;
    } stateData;
    int16_t unusedExitWord;
    int16_t timer;
    int16_t unusedSetupWord;
    int16_t scrollPosition;
    int16_t unusedWord;
    signed char menuCursor;
    signed char difficultyCursor;
    uint16_t fade;
    uint8_t demoToggle;
    signed char slideFrames;
    int16_t slideFrom;
} TitleScreen;

#define TITLE_ORDERING_TABLE_SLOT 6

void DrawGameOverScreen(TitleScreen *gameOver);
void DrawDifficultyMenu(TitleScreen *title);
void DrawTitleBackground(TitleScreen *title);
void DrawTitleMenu(TitleScreen *menu);
void MoveTitleMenuCursor(TitleScreen *menu);
void UpdateAndDrawActors(void);
void UpdateDifficultyMenu(TitleScreen *menu);

#endif

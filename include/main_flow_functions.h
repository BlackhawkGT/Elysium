#ifndef MML2_MAIN_FLOW_FUNCTIONS_H
#define MML2_MAIN_FLOW_FUNCTIONS_H

#include "main_flow.h"
#include "gameplay_state.h"
#include "main_display_state.h"

typedef void (*MainFlowAction)(MainFlowState *);
extern MainFlowState g_mainFlowState;
extern MainFlowAction g_mainFlowStates[];

/* The main program clears the start of the title screen's TitleScreen record as three words: state and phase, timer,
   and scroll position, each with the 16-bit field that follows it. */
extern uint32_t g_titleStateWords[5];
#define g_titleState (g_titleStateWords[0])
#define g_titleTimer (g_titleStateWords[1])
#define g_titleScroll (g_titleStateWords[2])

void MainFlowInitialize(MainFlowState *mainFlow);
void MainFlowStartTitle(MainFlowState *mainFlow);
void MainFlowStartDemo(MainFlowState *mainFlow);
void MainFlowStartGame(MainFlowState *mainFlow);
void MainFlowShowGameOver(MainFlowState *mainFlow);

void TitleTaskLoop(void);
void GameplayTaskLoop(void);

#endif

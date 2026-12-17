#ifndef MML2_RECORDED_INPUT_H
#define MML2_RECORDED_INPUT_H

#include "controller.h"
#include "gameplay_state.h"
#include "gauges.h"
#include "game_macros.h"

extern uint16_t g_demoSavedControllerType;
extern uint8_t g_playbackSavedButtonLayout;
extern uint8_t g_playbackSavedAnalogButtonLayout;
#if !MML2_REGION_JP
extern uint8_t g_playbackSavedInvertLook;
extern uint8_t g_playbackSavedSpecialAutoLockOn;
extern uint8_t g_playbackSavedMainAutoLockOn;
#endif
extern uint8_t *g_demoInput;
extern uint8_t *g_demoInputCursor;

#undef g_controller0Type
#define g_controller0Type (g_controller0.type)
#define g_buttonLayout (g_gameplayState.buttonSettings.values.buttonLayout)
#define g_analogButtonLayout (g_gameplayState.buttonSettings.values.analogButtonLayout)

#endif

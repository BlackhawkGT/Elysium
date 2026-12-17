#ifndef MML2_RUNTIME_STARTUP_H
#define MML2_RUNTIME_STARTUP_H

#include "ps1_libspu.h"
#include "ps1_libgte.h"
#include "ps1_libgpu.h"
#include "ps1_libpad.h"
#include "ps1_libetc.h"
#include "controller.h"
#include "draw_env.h"
#include "scalar_types.h"
#include "main_display_state.h"

typedef void (*RuntimeVSyncHandler)(void);

extern ControllerState g_eventController;
extern ScreenRect g_wholeVramRect;
extern uint16_t g_unusedRuntimeWord;

void InitializeDiscSystem(void);
void InitMessageBoxes(void);
void InitScreenFillPackets(void);
void InitializeGameRuntime(void);

#endif

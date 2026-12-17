#ifndef MML2_SUB_SCREEN_STATE_H
#define MML2_SUB_SCREEN_STATE_H

#include "gpu_primitives.h"
#include "scalar_types.h"
#include "state_tables.h"

extern ActorFunc **g_subScreenSavedActorTypes;
extern uint8_t g_subScreenSavedClearBackground;
extern uint32_t g_pausedWaitingMessageBoxes;
extern uint32_t g_pausedMessageFlags;
extern ScreenRect g_subScreenSavedVramRect[];
extern ScreenRect g_subScreenSavedVramStripRect[];

extern ScreenRect g_subScreenVramMoveRect;

extern ScreenRect g_raceSavedVramRect;
extern ScreenRect g_raceSavedVramStripRect;
extern ScreenRect g_raceVramMoveRect;

extern ScreenRect g_diggerTestVramMoveRect;
extern ScreenRect g_diggerTestSavedVramRect;
extern ScreenRect g_diggerTestSavedVramStripRect;

#define g_raceVramStripBuffer0 (*(uint8_t(*)[0x7800])FILE_MEMORY(0x80124800))
#define g_raceVramStripBuffer1 (*(uint8_t(*)[0x7800])FILE_MEMORY(0x8013C800))

#endif

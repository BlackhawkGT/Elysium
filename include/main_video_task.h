#ifndef MML2_MAIN_VIDEO_TASK_H
#define MML2_MAIN_VIDEO_TASK_H

#include "main_thread_shutdown.h"
#include "main_video.h"
#include "render_data.h"
#include "screen_fade_state.h"

#define g_screenFadeDirection (g_screenFadeState.direction)
extern uint8_t g_drawClearBackground;

void FinishScreenFade(void);

#endif

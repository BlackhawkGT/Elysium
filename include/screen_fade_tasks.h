#ifndef MML2_SCREEN_FADE_TASKS_H
#define MML2_SCREEN_FADE_TASKS_H

#include "ps1_libgpu.h"
#include "main_thread_shutdown.h"
#include "main_video_task.h"
#include "screen_fade_state.h"
#include "screen_point.h"

void ScreenFadeColorTask(void);
void RunHorizontalScreenWipe(void);
void RunVerticalScreenWipe(void);
void RunCenterBoxScreenWipe(void);
void PrepareScreenWipe(void);

extern ScreenPoint g_spinningWipeCorners[4];
extern uint32_t g_spinningWipeColors[2][2];
extern uint32_t g_spinningWipeTpages[2][2];

void DrawScreenWipeStyle1(void);
void DrawSpinningScreenWipe(void);
void RotateScreenQuadCorners(short tileX, short tileY, short angle, short scale);

#endif

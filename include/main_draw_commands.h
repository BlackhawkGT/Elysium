#ifndef MML2_MAIN_DRAW_COMMANDS_H
#define MML2_MAIN_DRAW_COMMANDS_H

#include "ps1_libgpu.h"
#include "draw_env.h"
#include "main_video.h"
#include "main_video_task.h"
#include "main_functions.h"
#include "packet_tags.h"
#include "game_macros.h"
#include "render_data.h"
#include "menu_drawing_data.h"
#include "screen_fade_state.h"

#define g_screenFadeKeepPacketBank (*(signed char *)&g_screenFadeState.keepPacketBank)
#define g_savedPrimPacketBank (g_screenFadeState._0B)

#define g_unusedStartupByte (*(uint8_t *)FAST_MEMORY(0x1F800008))
#define g_screenWipeActive (*(uint8_t *)FAST_MEMORY(0x1F80000A))
#define g_primPacketBank (*(uint8_t *)FAST_MEMORY(0x1F80000B))

void EndScreenWipe(void);
void QueueDrawBufferCopy(void);
void DrawFullScreenClearRect(void);

#endif

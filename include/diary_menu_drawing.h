#ifndef MML2_DIARY_MENU_DRAWING_H
#define MML2_DIARY_MENU_DRAWING_H

#include "gpu_primitives.h"
#include "menus.h"

extern signed char g_diaryCursorBob[16];
extern uint8_t g_diaryEntryTitles[];
void FlutterEvent74_DrawMenuWindow(DiaryMenu *menu, short x, short y);

#endif

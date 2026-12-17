#include "game_globals.h"
#include "menus.h"
#include "save_state_views.h"

/* 0x800E7FDC */
void FlutterEvent74_BuildChoiceList(DiaryMenu *menu)
{
    const SaveGameplayState *state = &g_saveGameplayState;
    int count = 0;
    unsigned int i = 32;
    while (i-- > 0) {
        uint8_t entry = state->rollDiaryEntries[i];
        if (entry != 0xFF)
            g_diaryMenuEntries[count++] = entry;
    }
    g_diaryMenuEntries[count++] = 0x27;
    menu->itemCount = count;
    menu->visibleRows = 6;
}

#include "demo_cpu.h"
#include "title_screen.h"
#include "state_tables.h"

void LoadSceneDatAndSpawnEntities(TitleScreen *title);
void WaitForInputOrStartDemo(TitleScreen *title);
void RunTitleMenu(TitleScreen *title);
void RunDifficultyMenuScreen(TitleScreen *screen);
void ShowBackgroundScreen(TitleScreen *screen);
void OpenOptionsScreen(TitleScreen *screen);
void ShowGameOverScreen(TitleScreen *screen);

/* 0x800B10B0 */
void (*g_titleStates[])(TitleScreen *title) = {
    LoadSceneDatAndSpawnEntities, WaitForInputOrStartDemo, RunTitleMenu,       RunDifficultyMenuScreen,
    ShowBackgroundScreen,         OpenOptionsScreen,       ShowGameOverScreen,
};

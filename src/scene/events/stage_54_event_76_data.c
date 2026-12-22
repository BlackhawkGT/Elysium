#include "clear_time_screen.h"
#include "handler_tables.h"
#include "main_memory_card.h"
#include "menus.h"
#include "save_game_menu_status.h"
#include "scalar_types.h"
#include "state_tables.h"

void Stage54Event76_RecordClearTimeAndStart(EventScene *scene);
void RunSkippableEventTimeline(EventScene *scene);
void Stage54Event76_FadeOutAndRestartMainFlow(EventScene *scene);
void Stage54Event76_OpenOrCloseSaveMenu(LoadGameMenu *menu);
void RunSaveGameCardPrompt2(LoadGameMenu *menu, MainMemoryCardState *card);
void RunSaveGameCardFormat(SaveGameMenu *menu, MainMemoryCardState *card);
void Stage54Event76_ScanSaveGameCard(SaveGameMenu *menu, MainMemoryCardState *card);
void ChooseSaveGameSlot(LoadGameMenu *menu, MainMemoryCardState *card);
void Stage54Event76_WriteClearSave(LoadGameMenu *menu, MainMemoryCardState *card);

/* 0x800F6B7C */
EventSceneStepFunc g_stage54Event76Steps[] = {
    Stage54Event76_RecordClearTimeAndStart,
    RunSkippableEventTimeline,
    Stage54Event76_FadeOutAndRestartMainFlow,
};

/* 0x800F6B88 */
LoadGameMenuStep g_clearDataSaveSteps[] = {
    { .menu = Stage54Event76_OpenOrCloseSaveMenu },  { .menu = Stage54Event76_OpenOrCloseSaveMenu },
    { .withCard = RunSaveGameCardPrompt2 },          { .withCard = RunSaveGameCardFormat },
    { .withCard = Stage54Event76_ScanSaveGameCard }, { .withCard = ChooseSaveGameSlot },
    { .withCard = Stage54Event76_WriteClearSave },
};

/* 0x800F6BC0 */
LoadGameMenu g_stage54SaveMenu = { { { 0, 0, 0, 0 } }, { 0 }, 0, 0, 0, { 0 }, 0 };

/* 0x800F6BD0 */
uint32_t g_clearTime = 0;

/* 0x800F6AE4 */
ClearTimeSprite g_clearTimeSprites[15] = {
    { 0, 0, 4, 32, 32, 23, 3, 0 },     { 0, 0, 28, 32, 32, 23, 3, 0 },  { 0, 0, 52, 32, 32, 23, 3, 0 },
    { 0, 0, 76, 32, 32, 23, 3, 0 },    { 0, 0, 100, 32, 32, 23, 3, 0 }, { 0, 0, 124, 32, 32, 23, 3, 0 },
    { 0, 0, 148, 32, 32, 23, 3, 0 },   { 0, 0, 172, 32, 32, 23, 3, 0 }, { 0, 0, 196, 32, 32, 23, 3, 0 },
    { 0, 0, 220, 32, 32, 23, 3, 0 },   { 0, 0, 240, 32, 32, 15, 3, 0 }, { 60, 104, 0, 112, 40, 200, 3, 0 },
    { 56, 168, 0, 64, 40, 208, 3, 0 }, { 48, 32, 0, 0, 16, 224, 3, 0 }, { 80, 56, 0, 16, 16, 160, 3, 0 },
};

/* 0x800F6B7A */
uint16_t g_clearTimeSpritesPadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_54_event_76_data[] = {
    {"DAT/ST54T.BIN", &g_clearTime, sizeof(g_clearTime)},
    {"DAT/ST54T.BIN", &g_stage54SaveMenu, sizeof(g_stage54SaveMenu)},
    {0},
};

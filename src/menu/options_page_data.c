#include "default_options.h"
#include "display_options.h"
#include "game_globals.h"
#include "menu_data.h"
#include "options_menu.h"
#include "scalar_types.h"

void OpenOptionsPage(SubScreenMenu *menu);
void CloseOptionsPage(SubScreenMenu *menu);
void SetControllerButtons(SubScreenMenu *menu);
void SetVibration(SubScreenMenu *menu);
void ChangeAutoLockOn(SubScreenMenu *menu);

/* 0x801E3638 - the original stores this player pointer, but no code reads it */
uint8_t *g_optionsPagePlayer = (uint8_t *)&g_player;

/* 0x801E363C */
void (*g_optionsPageSteps[])(SubScreenMenu *menu) = {
    OpenOptionsPage, RunOptionsMenu,   CloseOptionsPage,  SetControllerButtons,
    SetPointOfView,  SetLockOnOptions, SetVibration,
#if MML2_REGION_JP
    SetRubyText,
#endif
    SetSoundOutput,  SetSoundVolume,   SetDisplayOptions, RestoreDefaultOptions,
};

/* 0x801E3688 */
void (*g_lockOnOptionSteps[5])(SubScreenMenu *menu) = {
    RunLockOnMenu, RunLockOnMenu, RunLockOnMenu, ChangeAutoLockOn, ChangeAutoLockOn,
};

/* 0x801E3494 */
MenuChoice g_digitalControllerButtonChoices[5] = {
    { .data = { .header = { 4, 2, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 136, 38, 0x6000, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
    { .data = { .icon = { 160, 38, 0x6018, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
    { .data = { .icon = { 184, 38, 0x6030, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
    { .data = { .icon = { 232, 38, 0x6060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};

/* 0x801E34D0 */
MenuChoice g_controllerButtonChoices[6] = {
    { .data = { .header = { 5, 2, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 136, 38, 0x6000, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
    { .data = { .icon = { 160, 38, 0x6018, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
    { .data = { .icon = { 184, 38, 0x6030, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
    { .data = { .icon = { 208, 38, 0x6048, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
    { .data = { .icon = { 232, 38, 0x6060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};

/* 0x801E3678 */
uint8_t g_controllerButtonLayouts[9] = {
    3, 4, 5, 7, 3, 4, 5, 6, 7,
};

/* 0x801E3681 */
signed char g_selectedControllerLayout = 0;

/* 0x801E3682 - unused bytes */
uint16_t g_selectedControllerLayoutPadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_options_page_data[] = {
    {"COMMON/SUBSCN.BIN", &g_selectedControllerLayout, sizeof(g_selectedControllerLayout)},
    {0},
};

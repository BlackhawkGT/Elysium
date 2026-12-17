#include "frame_counter.h"
#include "ps1_libgpu.h"
#include "sub_screen_open.h"
#include "game_functions.h"
#include "game_macros.h"
#include "render_functions.h"
#include "menus.h"
#include "sub_screen_menu_state.h"
#include "menu_functions.h"
#include "load_game_screen.h"

ScreenRect g_highlightPaletteRect = { 304, 508, 8, 1 };

/* 0x8004F2E4 */
/* Loads the menu's disc segment and reads its palette straight from VRAM. */
void OpenSubScreen(void)
{
    uint16_t *color;
    SubScreenMenu *subScreen = &g_subScreen;
    Player *player = &g_player;
    const SubScreenPageData *pageData = &g_subScreenPageData[SUB_SCREEN_INITIAL_DATA];
    int i;
    QueueDiscFileRange(0x38, pageData->sectorOffset, pageData->sizeBytes);
    ZeroWordRange(subScreen, LAST_WORD(subScreen->shownActor));
    StoreImage2(&g_highlightPaletteRect, (unsigned long *)g_highlightPalette);
    color = g_highlightPalette;
    i = 0;
    do {
        color[16] = *color;
        color++;
        i++;
    } while (i < 16);
    subScreen->savedRapidLevel = player->weaponLevels[2][3];
    subScreen->savedSpecialWeapon = player->currentSpecialWeapon;
    subScreen->savedRenderBuffer = g_modelBufferIndex;
    g_actorTypes = g_subScreenActorTypes;
    SetMessageGlobalModeFlags(1);
    subScreen->savedTicksPerFrame = g_ticksPerFrame;
    g_ticksPerFrame = 1;
}

/* 0x8004F3C0 */
uint32_t UpdateSubScreen(void)
{
    DrawSubScreenBackground(&g_subScreen);
    g_subScreenStates[g_subScreen.navigation.menu.screen](&g_subScreen);
    AnimateMenuBoxesInTurn(&g_subScreen);
    g_subScreen.cursor = g_subScreen.savedCursor;
    if (g_subScreen.navigation.menu.screen == 2 && g_subScreen.navigation.menu.page == 2) {
        LoadImage2(&g_highlightPaletteRect, (unsigned long *)g_highlightPalette);
        return 1;
    }
    return 0;
}

/* 0x80050398 */
/* Each 5-bit channel is widened to 8 bits by copying its top 3 bits into the low 3, then scaled by the pulse. */
void PulseHighlightColor(void)
{
    int phase;
    int color;
    uint16_t *pulsedColor;
    int i;
    uint32_t red;
    uint32_t green;
    uint32_t blue;
    uint32_t lo;
    uint32_t hi;
    uint32_t greenLevel;
    uint32_t blueLevel;

    phase = (uint8_t)(g_frameCounter % 48);
    phase = phase <= 24 ? phase * 4 + 32 : 128 - (phase - 24) * 4;
    i = 0;
    pulsedColor = g_highlightPalette;
    do {
        color = pulsedColor[i];
        lo = (uint16_t)color >> 2;
        hi = (uint16_t)color >> 7;
        greenLevel = hi & 7;
        greenLevel |= lo & 0xf8;
        green = (uint8_t)greenLevel * phase;
        blueLevel = (uint16_t)color >> 12 & 7;
        blueLevel |= hi & 0xf8;
        blue = (uint8_t)blueLevel * phase;
        lo &= 7;
        lo |= color << 3 & ~7;
        red = (uint8_t)lo * phase;
        color = (color & 0x8000) | (blue & 0x7c00) | ((green >> 5) & 0x3e0) | ((red >> 10) & 0x1f);
        pulsedColor[i + 16] = color;
        i++;
    } while (i < 16);
    LoadImage2(&g_highlightPaletteRect, (unsigned long *)g_pulsedHighlightPalette);
}

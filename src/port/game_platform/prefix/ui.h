#pragma once
/* The screens drawn from the game's state, the mouse, and the player's own controls */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Runs a step of the sub-screen's options page and draws it, in place of the game's page, and returns 1 */
int RunOptionsPage(void *menu);
/* Puts the options kept in settings.txt into the game, where it set its defaults or read a save's */
void UseGameOptions(void);
/* Draws a part of the title screen (background and logo, copyright and PRESS START BUTTON, title menu,
   difficulty menu) in place of the game's drawing. Nothing while g_screenWipeActive is set; returns 1. */
enum { TITLE_UI_BACKGROUND, TITLE_UI_TEXT, TITLE_UI_MENU, TITLE_UI_DIFFICULTY };
int DrawTitleUI(const void *title, int part);
/* The choice of the title's menus the mouse went onto, which the arrow goes straight to, or -1 */
int TitleUIPointedChoice(int choice);
/* The sub-screen, drawn from the game's state in place of the game's drawing. A menu's choices come from
   texture page 7 or 13; x is where one is drawn as it slides in, fullX where it ends up, `level` the menu depth
   and `active` set while it is chosen. */
typedef struct UIChoice {
    int16_t x, y, fullX;
    uint16_t uv, palette, width, height;
} UIChoice;
int DrawChoicesUI(const void *list, int page, const UIChoice *choices, int count, int level, int active);
/* The main menu's tabs (g_subScreenTabs), the one under the cursor lit. Both return 1. */
int DrawSubScreenTabsUI(const void *menu);
/* The tile the sub-screen's grid shows at a column and row, but the plain one under the special weapon's
   button, which DrawSubScreenStatusUI draws with the player's own button */
int SubScreenGridTile(int column, int row, int tile);
/* Draws the item page's list with its rows, the scroll bar and the cursor (DrawItemList's `flags`) and returns 1 */
int DrawItemListUI(const void *menu, uint32_t flags);
/* The equipment page's parts lists, with the cursor, scroll bar and outline (DrawPartsList), the parts in use
   (DrawCurrentEquipment) and the rating bars (DrawRatingBars, x and y as the game moves them). Each returns 1. */
int DrawPartsListUI(const void *menu, int x, int y, int visibleRows, int kind, uint32_t flags, const uint8_t *equipped,
                    int equippedCount);
int DrawCurrentEquipmentUI(const void *menu, int x, int y, uint32_t flags, int count, const short *items,
                           const uint8_t *textColors, const void *spots);
int DrawRatingBarsUI(const void *menu, int x, int y, int count, uint32_t flags, const char *levels,
                     const char *maxLevels, int infinite);
/* Where a list the game draws itself has its rows, for the mouse, `rows` rows of 16 pixels from (x, top),
   `width` wide, picked while `focused` is set */
void DrawListRowsUI(int x, int top, int width, int rows, int focused);
/* The bar along the bottom with the confirm and cancel buttons, its image (texture page `page`) from x
   `left`, and the page hints at the top while `hints` is set; returns 1 */
int DrawSubScreenBarUI(int left, int page, int hints, int screen);
/* The main menu's zenny and play time in sharp letters with the marks and labels around them, and the special
   weapon's line with the player's own button; returns 1 */
int DrawSubScreenStatusUI(void);
/* What the mouse did. The first gives the choice it went onto in the menu chosen at `level`, or -1. The second
   gives the row and column in an item or parts list (1, else 0). The third gives how many rows the wheel
   scrolls, down positive. */
int SubScreenUIPointedChoice(int level);
int SubScreenUIPointedItem(int *row, int *column);
int SubScreenUIListScroll(void);
/* How far the mouse dragged the map page's map since the last frame, in pixels right and down (1 while it
   drags, else 0) */
int SubScreenUIMapDrag(int *right, int *lower);
/* Whether the mouse is over a rectangle of the frame (right and bottom left out), 1 while it is, plus 2 when it
   moved and 4 when the left button went down, and shows a hand there when asked. The second says whether the
   right button went down. */
int PointerOnArea(int left, int top, int right, int bottom, int hand);
int PointerWentBack(void);
/* The pointer shows and isn't aiming */
int PointerInUse(void);
/* The lists that share the game's list cursor; ListPointer returns 1 to confirm */
int DrawShopListUI(const void *shop, uint32_t listMode);
int DrawDiaryListUI(const void *menu);
int DrawWeaponListUI(const void *menu, const short *items, int left, int top, int visibleRows,
                     const signed char *sway);
int ListPointer(const void *menu, short *cursor, short *scroll);
int ListShown(void);
/* weapon is -1 when none is chosen */
int DrawWeaponStatsUI(const void *menu, int x, int y, int weapon, const char *current, const char *maxima,
                      int previewStat, int unlimitedEnergy);
int DrawWeaponPreviewUI(int x, int y);
int DrawBevelBoxUI(int x, int y, int width, int height);
int DrawGaugeUI(const void *gauge, int index);
void DrawLeavingGaugeUI(int index);
uint32_t *DrawMinimapArrowUI(uint32_t *packet, int x, int y, int angle);
int DrawRepairCounterUI(int value, uint32_t color);
int DrawRaceSpeedUI(const void *sprite, int x, int y, int bar);
int DrawRaceCountdownUI(const void *sprite, int x, int y, uint32_t image);
int DrawScreenFadeUI(int level, uint32_t page, int width, int height);
int DrawScreenTintUI(uint32_t color, int width, int height);
int DrawWipeRingUI(int inner, int outer, int x, int y, int shift, uint32_t page, uint32_t inner_color,
                   uint32_t outer_color);
/* packets holds the dim's drawing mode, then its tile (style 1) */
int DrawWipeDimUI(const void *packets);
int DrawWipeBandsUI(int band, int width, int height, uint32_t page);
int DrawWipeAreaUI(const uint32_t *rect);
/* The closing circle of the game's ring wipe (style 4) over a screen drawn anew each frame, at the ring's count
   in 16ths (start down to 0, closed) */
int DrawClosingCircleUI(int count, int start, int x, int y, int shift, uint32_t page);
int DrawMissionBannerUI(const void *letters, const void *images, int count, int mode, uint32_t page, int x, int y);
/* PS1 buttons the mouse presses in the game's next frame, for one frame, as if their keys were pressed */
void PressNextFrame(uint16_t buttons);
/* Whether the game plays an area, in play or in its scenes and doors, but not the pause, the sub-screen or a demo */
int PlayingAnArea(void);
/* The notches the mouse wheel turned this frame, away from the player above 0 */
int PointerWheel(void);
/* Whether the mouse is wanted for a message box, when one asks a question or shows its text while MegaMan isn't
   under the player's control */
int MessageBoxWantsPointer(void);
/* The map page's floor labels (L1 and R1 with the floor's way), with the player's own buttons; returns 1 */
int DrawMapFloorLabelsUI(int up, int down);
/* Whether the mouse is wanted for a message box, when one asks a question or shows its text while MegaMan isn't
   under the player's control */
int DrawMessageBoxWindowUI(const void *window, int textShown);
int DrawMessageBoxArrowUI(const void *window, int x, int y, int step);
int DrawMessageBoxHandUI(const void *window, int x, int y, uint16_t palette, int light);
void MessageBoxJumped(const void *window);
void MessageBoxesJumped(void);
void BeginMessageBoxText(const void *window);
void EndMessageBoxText(void);
/* The message boxes, where DrawMessageBoxes drew them. The first call draws a window and the cut of its text,
   the next two the waiting arrow (step 0-5) and the hand before its sway (DrawMessageBoxCursors).
   MessageBoxJumped marks a window or its text put at its place at once, which doesn't go there between frames,
   and MessageBoxesJumped every window. */
void MessageBoxClicks(const void *window);
int MessageBoxPointedChoice(const void *window, int choice);
/* While the player's controls are in use, the game's actions take the first analog layout's buttons, whatever
   layout the game asks for. Not in the demos. */
void UsePlayerControls(uint16_t *buttons);
#ifdef __cplusplus
}
#endif

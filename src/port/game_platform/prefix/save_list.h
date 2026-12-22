#pragma once
/* The save slot lists, which grow past the game's 5 slots */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* The save slot lists of Load Game, Data's save and the clear data save show 5 slots at a time and as many as
   the saves folder holds. OpenSaveList reads them before the list opens. */
void OpenSaveList(void);
struct SaveSlotSummary;
/* Gives 0 for an empty slot or a damaged save */
int ReadSaveSummary(int slot, struct SaveSlotSummary *summary);
void ShowSaveList(void);
/* The menus go straight to the scan, past the question of which card to use */
#define SKIP_SAVE_CARD_QUESTION(menu, card)                                                                            \
    ((menu)->selection.cardAndSave.cardSlot = 0, (card)->slot = (menu)->selection.cardAndSave.cardSlot,                \
     (menu)->progress.bytes.phase = 2, (menu)->progress.bytes.subPhase = 0)
int SaveListSlot(int row);
void *SaveListSummary(int slot);
int SaveListFirstSlot(void *window);
int SaveListRowOut(void *window, int slot);
int SaveListMoveCursor(void *window, int choice, uint32_t buttons);
void SaveListWheel(void *window);
int SaveListLineShift(void *window, int line);
int SaveListNewLine(void *window);
void DrawSaveListRowOut(void *window);
void FinishSaveListText(void *window);
int SaveListTimeShift(void *window);
/* The game's list scroll bar, as boxes of color linked into a layer of the frame */
void DrawListScrollBar(uint32_t *layer, int x, int top, int height, int rows, int shown, int first_shown, int arrow,
                       int moved);
/* Whether a save slot has a save, and the highest one that does (-1 for none) */
int SaveSlotUsed(int slot);
int HighestSaveSlot(void);
/* Takes the save thread's latest look through the saves folder for SaveSlotUsed and HighestSaveSlot */
void RefreshSaveSlots(void);
/* 1 when the save was read */
int ReadSaveSlot(int slot, void *buffer, uint32_t size);
#ifdef __cplusplus
}
#endif

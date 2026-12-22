/* The save slot lists of Load Game, Data's save and the clear data save, which scroll past the game's 5 slots. */
#include <stdlib.h>
#include <string.h>
#include "controller.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "load_game_card_scan.h"
#include "main_video.h"
#include "menu_drawing_data.h"
#include "message_callback_tables.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_script_encoding.h"
#include "message_window.h"
#include "packet_tags.h"
#include "save_data_functions.h"
#include "sound_names.h"
#include "ps1_libgpu.h"

#define VIEW_ROWS 5
#define ROW_OUT_SUMMARY 7 /* the summary the row sliding out reads */
/* The place names for a slot without a save and one with a damaged save (LoadGameMenu_ChooseCard, US 0x800B0288) */
#define NO_SAVE_PLACE 0x1A
#define DAMAGED_SAVE_PLACE 0x1B

static struct {
    const uint8_t *table;  /* the list's message table, which its detail box reads too */
    const uint8_t *page;   /* where the list's message starts */
    SaveSlotSummary *summaries;
    int count;             /* the saves in use and one more, at least 5 */
    int first;             /* the save on the first row */
    int slide;             /* 3 as the rows start sliding, then counted down a frame; the rows lie slide - 1 thirds of
                              a row away */
    int direction;         /* 1 when they move up (the list went down), -1 down */
    int shift_before;      /* how much lower the rows lay in the frame before, numbered as they are now */
    int out_slot;        /* the save slot sliding out */
    uint8_t row[64];       /* a save row's text as the list message has it, reading ROW_OUT_SUMMARY */
    int row_length;        /* 0 until found, -1 when the message has none */
} g_list;

static void show_view(void)
{
    int row;
    for (row = 0; row < VIEW_ROWS; ++row) {
        g_saveSlotSummaries[row] = g_list.summaries[g_list.first + row];
    }
}

/* Box 2 showing the list, also once a row is chosen and the box stays until the next message */
static int shows_list(const MessageWindow *window)
{
    return g_list.table && window == &g_messageBoxes[2] && window->textTable == g_list.table &&
           window->pageStart == g_list.page;
}

/* The list waiting for one of its 6 choices (the 5 rows and Cancel) */
static int is_choosing(const MessageWindow *window)
{
    return shows_list(window) && (window->flags & MSGWIN_CHOICE) && window->script[2] == VIEW_ROWS + 1;
}

static int row_height(MessageWindow *window)
{
    return GetMessageLineY(window, 1) - GetMessageLineY(window, 0);
}

/* As the game's list reads it from the save's first 384 bytes (LoadGameMenu_ChooseCard) */
int ReadSaveSummary(int slot, SaveSlotSummary *summary)
{
    static SaveData save;
    summary->info.word = 0;
    summary->playTime = 0xFFFFFFFF;
    if (!SaveSlotUsed(slot)) {
        summary->info.fields.location = NO_SAVE_PLACE;
        return 0;
    }
    if (!ReadSaveSlot(slot, &save, 384) || VerifySaveChecksum(&save, 1) != 0) {
        summary->info.fields.location = DAMAGED_SAVE_PLACE;
        return 0;
    }
    summary->info.fields.stage = save.stage;
    summary->info.fields.area = save.area;
    summary->info.fields.difficulty = save.difficulty;
    summary->info.fields.location = save.location;
    summary->playTime = save.playTime;
    return 1;
}

void OpenSaveList(void)
{
    const int highest = HighestSaveSlot();
    int slot;
    g_list.count = highest + 2 < VIEW_ROWS ? VIEW_ROWS : highest + 2;
    g_list.summaries = (SaveSlotSummary *)realloc(g_list.summaries, (size_t)g_list.count * sizeof(SaveSlotSummary));
    for (slot = 0; slot < g_list.count; ++slot) {
        ReadSaveSummary(slot, &g_list.summaries[slot]);
    }
    g_list.table = NULL;
    g_list.first = 0;
    g_list.slide = 0;
    g_list.shift_before = 0;
    g_list.row_length = 0;
    show_view();
}

void ShowSaveList(void)
{
    const MessageWindow *window = &g_messageBoxes[2];
    g_list.table = window->textTable;
    g_list.page = window->pageStart;
}

int SaveListSlot(int row)
{
    return g_list.first + row;
}

int SaveListFirstSlot(void *state)
{
    const MessageWindow *window = (const MessageWindow *)state;
    return g_list.table && window->textTable == g_list.table ? g_list.first : 0;
}

int SaveListRowOut(void *state, int slot)
{
    MessageWindow *window = (MessageWindow *)state;
    const SaveSlotSummary *summary;
    if (slot != ROW_OUT_SUMMARY || !g_list.table || window->textTable != g_list.table) {
        return 0;
    }
    summary = &g_list.summaries[g_list.out_slot];
    window->number = (uint32_t)(g_list.out_slot + 1);
    window->destination = summary->info.fields.location;
    window->value = summary->playTime;
    return 1;
}

/* The summary in view while the save shows, since saves past the fifth have none in g_saveSlotSummaries */
void *SaveListSummary(int slot)
{
    static SaveSlotSummary unlisted;
    if (slot >= g_list.first && slot < g_list.first + VIEW_ROWS) {
        return &g_saveSlotSummaries[slot - g_list.first];
    }
    return slot >= 0 && slot < g_list.count ? &g_list.summaries[slot] : &unlisted;
}

static void scroll(int direction, int row)
{
    g_list.out_slot = direction > 0 ? g_list.first : g_list.first + VIEW_ROWS - 1;
    g_list.first += direction;
    g_list.direction = direction;
    g_list.slide = 3;
    g_list.shift_before += direction * row;
    show_view();
    PlaySound(SOUND_MENU_CURSOR);
}

static int jump(int first, int row)
{
    g_list.first = first;
    g_list.slide = 0;
    g_list.shift_before = 0;
    show_view();
    return row;
}

/* Past the first or fifth row the rows scroll and the cursor stays; from Cancel it goes round to the other end */
int SaveListMoveCursor(void *state, int choice, uint32_t buttons)
{
    if (!is_choosing((MessageWindow *)state)) {
        return -1;
    }
    if (buttons & PAD_DOWN) {
        if (choice == VIEW_ROWS - 1 && g_list.first + VIEW_ROWS < g_list.count) {
            scroll(1, row_height((MessageWindow *)state));
            return choice;
        }
        if (choice == VIEW_ROWS && g_list.first > 0) {
            return jump(0, 0);
        }
    } else if (buttons & PAD_UP) {
        if (choice == 0 && g_list.first > 0) {
            scroll(-1, row_height((MessageWindow *)state));
            return choice;
        }
        if (choice == VIEW_ROWS && g_list.first + VIEW_ROWS < g_list.count) {
            return jump(g_list.count - VIEW_ROWS, VIEW_ROWS - 1);
        }
    }
    return -1;
}

/* The wheel scrolls a save a frame per notch, the cursor staying on its row */
void SaveListWheel(void *state)
{
    static int notches;
    if (!is_choosing((MessageWindow *)state)) {
        notches = 0;
        return;
    }
    notches -= PointerWheel();
    if (notches > 0 && g_list.first + VIEW_ROWS < g_list.count) {
        scroll(1, row_height((MessageWindow *)state));
        --notches;
    } else if (notches < 0 && g_list.first > 0) {
        scroll(-1, row_height((MessageWindow *)state));
        ++notches;
    } else {
        notches = 0;
    }
}

int SaveListLineShift(void *state, int line)
{
    MessageWindow *window = (MessageWindow *)state;
    if (g_list.slide == 0 || line >= VIEW_ROWS || !shows_list(window)) {
        return 0;
    }
    return g_list.direction * (g_list.slide - 1) * row_height(window) / 3;
}

/* While the rows slide they are cut off above Cancel, so this area comes after that row's letters in the list */
int SaveListNewLine(void *state)
{
    MessageWindow *window = (MessageWindow *)state;
    ScreenRect rect;
    uint32_t *packet;
    if (g_list.slide == 0 || !shows_list(window)) {
        return 0;
    }
    if (window->renderLine < VIEW_ROWS) {
        return SaveListLineShift(window, window->renderLine);
    }
    if (window->renderLine == VIEW_ROWS) {
        EndScrollSlide();
        rect.x = window->framePos.x + 1;
        rect.y = g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y + window->framePos.y + 3;
        rect.w = window->frameSize.w - 2;
        rect.h = GetMessageLineY(window, VIEW_ROWS) + window->y - (window->framePos.y + 3);
        if (rect.h < 0) {
            rect.h = 0;
        }
        packet = g_nextPacket;
        g_nextPacket += 3;
        SetDrawArea((DR_AREA *)packet, &rect);
        addPrims(&g_currentDrawBuffer->orderingTable[window->layer], packet, packet);
    }
    return 0;
}

/* The first save row's text after its choice marker, up to its line break, reading ROW_OUT_SUMMARY */
static int find_row(const MessageWindow *window)
{
    const uint8_t *text = window->pageStart;
    int start, end, i;
    if (g_list.row_length != 0) {
        return g_list.row_length > 0;
    }
    g_list.row_length = -1;
    for (start = 0; start < 48 && !(text[start] == MESSAGE_COMMAND && text[start + 1] == MSGCMD_HIGHLIGHT_CHOICE &&
                                    text[start + 2] == 0);
         ++start) {
    }
    if (start == 48) {
        return 0;
    }
    start += 3;
    for (end = start; end < start + (int)sizeof(g_list.row) && text[end] != MESSAGE_NEW_LINE; ++end) {
    }
    if (end == start + (int)sizeof(g_list.row)) {
        return 0;
    }
    memcpy(g_list.row, text + start, (size_t)(end - start));
    for (i = 0; i + 2 < end - start; ++i) {
        if (g_list.row[i] == MESSAGE_COMMAND && g_list.row[i + 1] == MSGCMD_SELECT_RECORD_TIME) {
            g_list.row[i + 2] = ROW_OUT_SUMMARY;
            g_list.row_length = end - start;
            return 1;
        }
    }
    return 0;
}

/* The row sliding out, drawn as DrawMessageBoxes draws the text, after the box's own text under the rows' area */
void DrawSaveListRowOut(void *state)
{
    MessageWindow *window = (MessageWindow *)state;
    MessageWindow saved;
    const uint8_t *end;
    uint8_t command;
    int steps;
    if (g_list.slide == 0 || !shows_list(window)) {
        return;
    }
    BeginScrollSlide(&g_currentDrawBuffer->orderingTable[window->layer],
                     (g_list.shift_before - SaveListLineShift(window, 0)) * 16);
    if (!find_row(window)) {
        return;
    }
    saved = *window;
    window->render = g_list.row;
    window->penX = (int16_t)(window->x + 12);
    window->penY = (int16_t)(SaveListLineShift(window, 0) + window->y +
                             (g_list.direction > 0 ? GetMessageLineY(window, 0) - row_height(window)
                                                   : GetMessageLineY(window, VIEW_ROWS)));
    window->color = window->baseColor;
    window->shade = 4;
    end = g_list.row + g_list.row_length;
    for (steps = 0; window->render != end && steps < 512; ++steps) {
        command = *window->render;
        if (command < MESSAGE_COMMAND) {
            window->penX += EmitMessageGlyph(((uint8_t)(window->shade << 4 | window->color) << 19) |
                                                 ((window->penY & 0x1FF) << 10) | (window->penX & 0x3FF),
                                             &window->render, window->flags, window->layer);
        } else if (command == MESSAGE_END) {
            break;
        } else {
            command = command == MESSAGE_COMMAND ? window->render[1] : (uint8_t)(command + 4);
            g_messageDrawCommands[command](window);
        }
    }
    *window = saved;
}

/* How far left a play time goes. Each extra digit of the slot would push it right, and the scroll bar moves
   Japanese 3 pixels left. */
int SaveListTimeShift(void *state)
{
    const MessageWindow *window = (const MessageWindow *)state;
    int number, shift = 0;
    if (!shows_list(window)) {
        return 0;
    }
    for (number = (int)window->number; number >= 10; number /= 10) {
        shift += g_optionFontGlyphWidths[0];
    }
    if (!g_englishVersion && g_list.count > VIEW_ROWS) {
        shift += 3;
    }
    return shift;
}

/* After the box's text, draws the scroll bar beside the rows while there are more saves than fit */
void FinishSaveListText(void *state)
{
    MessageWindow *window = (MessageWindow *)state;
    int top;
    if (!shows_list(window)) {
        return;
    }
    if (g_list.count > VIEW_ROWS && window->openPhase == 3 && window->renderLine >= VIEW_ROWS) {
        top = window->y + GetMessageLineY(window, 0) - 2;
        DrawListScrollBar(&g_currentDrawBuffer->orderingTable[window->layer],
                          window->boxPos.x + window->boxSize.w - 11, top,
                          GetMessageLineY(window, VIEW_ROWS) - GetMessageLineY(window, 0), g_list.count, VIEW_ROWS,
                          g_list.first * 3 - g_list.direction * (g_list.slide > 0 ? g_list.slide - 1 : 0),
                          g_list.slide > 1 ? g_list.direction : 0, g_list.slide > 0 ? g_list.direction : 0);
    }
    g_list.shift_before = SaveListLineShift(window, 0);
    if (g_list.slide > 0) {
        --g_list.slide;
    }
}

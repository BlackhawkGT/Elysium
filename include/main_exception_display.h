#ifndef MML2_MAIN_EXCEPTION_DISPLAY_H
#define MML2_MAIN_EXCEPTION_DISPLAY_H

#include "debug_font.h"
#include "main_debug_dump.h"
#include "main_debug_memory.h"
#include "main_draw_commands.h"
#include "main_game_loop.h"
#include "screen_fades.h"

#define EXCEPTION_PACKET_BASE FILE_MEMORY(0x801AE800u)
#define EXCEPTION_PACKET_AREA_SIZE 0x22000
#define EXCEPTION_BREAK_DIVIDE_BY_ZERO 0x1C00
#define EXCEPTION_BREAK_DIVIDE_OVERFLOW 0x1800
#define EXCEPTION_CAUSE_BREAK 9
#define EXCEPTION_SAVED_EPC 32
#define EXCEPTION_SAVED_CAUSE 36
#define EXCEPTION_EPC_POSITION 0x20B0
#define EXCEPTION_BREAK_POSITION 0x3010

typedef struct ExceptionNameTable {
    const char *names[16];
} ExceptionNameTable;

typedef struct ExceptionDisplayLabel {
    uint8_t x;
    uint8_t y;
    uint8_t color;
    uint8_t unused;
    const char *text;
} ExceptionDisplayLabel;

extern ExceptionNameTable g_exceptionNames;
extern ExceptionDisplayLabel g_exceptionDisplayLabels[40];

#define EXCEPTION_TEXT_POSITION(label) ((label).x * 8 | ((label).y << 12) | ((label).color << 18))

#endif

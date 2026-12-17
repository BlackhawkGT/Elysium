#include "main_debug_memory.h"

/* 0x80012350 */
void ScrollDebugMemoryAddress(uint32_t *address)
{
    uint16_t buttons = g_controller1.held;
    uint32_t originalAddress = *address;
    uint32_t step = 1;
    uint32_t value;

    if (buttons & PAD_SQUARE) {
        step = 0x10;
    }
    if (buttons & PAD_CROSS) {
        step = 0x100;
    }
    if (buttons & PAD_CIRCLE) {
        step = 0x1000;
    }
    if (buttons & PAD_UP) {
        *address = originalAddress - step * 8;
    }
    if (g_controller1.held & PAD_DOWN) {
        *address += step * 8;
    }
    if ((int32_t)originalAddress < 0) {
        value = *address;
        if ((int32_t)value < 0) {
            if (value > MAIN_RAM_LAST_VIEW_ADDRESS) {
                *address = originalAddress;
            }
        } else {
            *address = originalAddress;
        }
    } else if (*address + MAIN_FAST_MEMORY_VIEW_OFFSET >= MAIN_FAST_MEMORY_VIEW_SIZE) {
        *address = originalAddress;
    }
}

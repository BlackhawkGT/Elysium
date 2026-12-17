#include "ps1_libapi.h"
#include "main_memory_card_operation.h"
#include "main_memory_card_status.h"
#include "main_memory_card_io.h"

/* 0x80047674 */
uint32_t CheckMemoryCard(MainMemoryCardState *object)
{
    MainMemoryCardControl *state = (MainMemoryCardControl *)object;
    uint32_t result;

    switch (state->control.phase) {
        case 0:
            state->control.phase++;
            g_memoryCardStatus = 0;
            ClearMemoryCardEvents();
        case 1:
            if (_card_info(state->object.slot << 4))
                state->control.phase++;
            break;
        case 2:
            result = GetMemoryCardSoftwareStatus();
            switch (result) {
                case 1:
                    state->control.phase = 3;
                    break;
                case 2:
                case 4:
                    g_memoryCardStatus = result;
                    state->control.phase = 12;
                    state->control.cardInfoFailed = 1;
                    break;
                case 8:
                    state->control.phase = 6;
                    break;
            }
            break;
        case 3:
            state->control.phase++;
            ClearMemoryCardEvents();
        case 4:
            if (_card_load(state->object.slot << 4))
                state->control.phase++;
            break;
        case 5:
            result = GetMemoryCardSoftwareStatus();
            if (result) {
                if (result != 8) {
                    g_memoryCardStatus = result;
                    state->control.phase = 12;
                    break;
                }
                state->control.phase = 6;
            }
            break;
        case 6:
            state->control.phase++;
            ClearMemoryCardHardwareEvents();
        case 7:
            if (_card_clear(state->object.slot << 4))
                state->control.phase++;
            break;
        case 8:
            result = GetMemoryCardHardwareStatus();
            if (result) {
                if (result == 1)
                    state->control.phase = 9;
                else {
                    g_memoryCardStatus = result | 0x80000000;
                    state->control.phase = 12;
                }
            }
            break;
        case 9:
            state->control.phase++;
            ClearMemoryCardEvents();
        case 10:
            if (_card_load(state->object.slot << 4))
                state->control.phase = 11;
            break;
        case 11:
            result = GetMemoryCardSoftwareStatus();
            if (result) {
                if (result == 8)
                    g_memoryCardStatus = 0x80000010;
                else
                    g_memoryCardStatus = result | 0x80000000;
                state->control.phase = 12;
            }
            break;
        case 12:
            break;
    }
    return g_memoryCardStatus;
}

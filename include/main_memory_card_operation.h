#ifndef MML2_MAIN_MEMORY_CARD_OPERATION_H
#define MML2_MAIN_MEMORY_CARD_OPERATION_H

#include "main_memory_card.h"

typedef union MainMemoryCardControl {
    MainMemoryCardState object;
    struct {
        uint8_t _00;
        uint8_t phase;
        uint8_t _02[8];
        uint16_t cardInfoFailed;
    } control;
} MainMemoryCardControl;

uint32_t CheckMemoryCard(MainMemoryCardState *state);

#endif

#ifndef MML2_TREASURE_CHEST_CONTENTS_H
#define MML2_TREASURE_CHEST_CONTENTS_H

#include "scalar_types.h"

typedef struct TreasureChestContents {
    uint16_t openedFlag;
    uint16_t messageId;
    uint32_t item;
} TreasureChestContents;

#endif

#ifndef MML2_STAGE_52_EFFECTS_H
#define MML2_STAGE_52_EFFECTS_H

#include "entity.h"
#include "struct_copies.h"

typedef union Rgb4 {
    struct {
        uint8_t r, g, b, code;
    } channels;
    uint32_t value;
} Rgb4;

typedef struct TrailingRibbonUnitData {
    int16_t heights[8];
} TrailingRibbonUnitData;

/* What the trailing ribbon keeps in fast memory, from 0x1F8000C0. */
typedef struct TrailingRibbonWork {
    PaddedShortVector point;
    uint8_t _08[0x70];
    Rgb4 colors[8];
} TrailingRibbonWork;

#define TRAILING_RIBBON_UNIT_DATA(unit) ((TrailingRibbonUnitData *)&(unit)->data)
#define g_trailingRibbonWork (*(TrailingRibbonWork *)FAST_MEMORY(0x1F8000C0))

#endif

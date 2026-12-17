#ifndef MML2_AUTO_NAV_ARROW_DRAWING_H
#define MML2_AUTO_NAV_ARROW_DRAWING_H

#include "libgte.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "struct_copies.h"

typedef union AutoNavArrowColor {
    uint32_t word;
    struct {
        uint8_t red, green, blue, code;
    } components;
} AutoNavArrowColor;

typedef union AutoNavArrowScreenPoint {
    ScreenPoint point;
    uint32_t word;
} AutoNavArrowScreenPoint;

/* What the auto-nav arrow drawing keeps in fast memory. */
typedef struct AutoNavArrowDrawing {
    union {
        MATRIX value;
        MatrixCopy words;
    } matrix;
    VECTOR rotatedCorner;
    SVECTOR corners[3];
    uint8_t _48[0x18];
    AutoNavArrowScreenPoint leftScreen, rightScreen, tipScreen; /* 0x1F800120 */
    AutoNavArrowScreenPoint leftMiddle, rightMiddle;
    uint32_t _74;
    int32_t leftDepth, rightDepth, tipDepth;
    AutoNavArrowColor backColorWord, middleColorWord, tipColorWord;
} AutoNavArrowDrawing;

#define g_autoNavArrowDrawing (*(AutoNavArrowDrawing *)FAST_MEMORY(0x1F8000C0))

#endif

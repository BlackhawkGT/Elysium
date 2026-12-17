#ifndef MML2_YOSYONKE_PROP_DRAWING_H
#define MML2_YOSYONKE_PROP_DRAWING_H

#include "scalar_types.h"

typedef struct LineSegment {
    int16_t x0, y0, x1, y1;
} LineSegment;

extern LineSegment g_yosyonkeCityPropStrokes[22];
extern uint32_t g_yosyonkeCityPropFogColors[8][3];
extern uint8_t g_yosyonkeCityPropBarFaces[8][4];

#define YOSYONKE_PROP_BASE_COLOR 0x70a0a0
#define YOSYONKE_PROP_LIGHT_COLOR 0x00a0e0e0

#endif

#ifndef MML2_FINGERII_CHARGE_ARCS_H
#define MML2_FINGERII_CHARGE_ARCS_H

#include "libgte.h"
#include "scalar_types.h"
#include "struct_copies.h"

typedef struct ChargeArcRgb {
    uint8_t r, g, b, code;
} ChargeArcRgb;

typedef union ChargeArcColor {
    uint32_t word;
    ChargeArcRgb rgb;
} ChargeArcColor;

/* What the charge arcs keep in fast memory, from 0x1F8000C0. */
typedef struct FingeriiArcDrawing {
    union {
        PaddedShortVector vertices[10];
        struct {
            uint8_t _00[0x20];
            WorldPoint viewCenter;
        } view;
    } points;
    uint32_t screenPoints[10];
    union {
        MATRIX matrix;
        uint32_t words[8];
    } matrix;
    WorldPoint workVector;
    uint8_t _A4[4];
    PaddedShortVector boltAngles;
    PaddedShortVector segmentAngles;
    PaddedShortVector firstRingVertex;
    uint8_t _C0[8];
    PaddedShortVector nextRingVertex;
    uint8_t _D0[8];
    int32_t previousDepth;
    int32_t segmentDepth;
    int32_t averageDepth;
    ChargeArcColor baseColor;
    ChargeArcColor firstColor;
    ChargeArcColor secondColor;
    ChargeArcColor glowColor;
} FingeriiArcDrawing;

#define g_fingeriiArcDrawing (*(FingeriiArcDrawing *)FAST_MEMORY(0x1F8000C0))

/* x and y of the projected points, read straight from fast memory. */
#define g_chargeArcScreenCoords ((int16_t *)FAST_MEMORY(0x1F800110))
#define CHARGE_ARC_SCREEN_X(n) g_chargeArcScreenCoords[(n) * 2]
#define CHARGE_ARC_SCREEN_Y(n) g_chargeArcScreenCoords[(n) * 2 + 1]

#endif

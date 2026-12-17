#ifndef MML2_FINGERII_ENERGY_RING_H
#define MML2_FINGERII_ENERGY_RING_H

#include "libgte.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "units.h"

typedef struct FadeColor {
    uint8_t r, g, b, cd;
} FadeColor;

typedef union EnergyRingFadeColor {
    FadeColor color;
    uint32_t word;
} EnergyRingFadeColor;

/* The ring's rotation matrix, cleared as packed words before RotMatrixZXY/YXZ fill in the rotation. */
typedef union EnergyRingMatrix {
    MATRIX matrix;
    struct {
        int32_t m00m01;
        int32_t m02m10;
        int32_t m11m12;
        int32_t m20m21;
        int32_t m22;
        WorldPoint translation;
    } packed;
} EnergyRingMatrix;

/* A projected point as the GTE stores it, with x in the low half and y in the high half. */
typedef union EnergyRingScreenPoint {
    uint32_t xy;
    struct {
        int16_t x, y;
    } coords;
} EnergyRingScreenPoint;

/* What the energy ring keeps in fast memory at 0x1F8000C0, shared with the ring drawing functions. */
typedef struct EnergyRingDrawing {
    union {
        ShortVector rotation;
        PaddedShortVector corners[4];
    } modelData;
    WorldPoint viewPosition;
    uint8_t _2C[0x24];
    EnergyRingScreenPoint screenCorners[4];
    EnergyRingScreenPoint blendPoints[2];
    uint8_t _68[0x4C];
    int32_t segmentDepth;
    uint8_t _B8[0x10];
    EnergyRingMatrix matrix;
    WorldPoint rotatedCorner;
    uint8_t _F4[4];
    uint32_t segment;
    uint32_t corner;
    PaddedShortVector localCorners[4];
    EnergyRingFadeColor segmentColors[4];
    EnergyRingFadeColor fade;
} EnergyRingDrawing;

#define g_energyRingDrawing (*(EnergyRingDrawing *)FAST_MEMORY(0x1F8000C0))

/* Fixed views of parts of that fast memory. They show the corners before rotation, and x, y of the four projected
   corners and of the two points blended between them. */
#define g_ringLocalCorners ((PaddedShortVector *)FAST_MEMORY(0x1F8001C0))
#define g_ringScreenCoords ((int16_t *)FAST_MEMORY(0x1F800110))
#define g_ringBlendCoords ((int16_t *)FAST_MEMORY(0x1F800120))

/* Sine and cosine from the {sin, cos} pairs of rcossin_tbl (angle in 4096ths of a turn). */
#define RING_SIN(angle) rcossin_tbl[(angle) * 2]
#define RING_COS(angle) (rcossin_tbl + 1)[(angle) * 2]

#define FINGERII_ENERGY_RING_DATA(e) ((RingAndPuffEffectData *)&(e)->data)

extern UnitFunc g_fingeriiEnergyRingVariants[8];

#endif

#ifndef MML2_STAGE_SPARKS_H
#define MML2_STAGE_SPARKS_H

#include "entity.h"
#include "struct_copies.h"
#include "game_globals.h"
#include "random.h"
typedef struct RisingSparkWork {
    PaddedShortVector point;
    ShortVector movement;
} RisingSparkWork;
#define g_risingSparkWork ((RisingSparkWork *)FAST_MEMORY(0x1F8000C0))
typedef PaddedShortVector QuadCorner;
typedef union SparkUnitData {
    Unit object;
    struct {
        uint8_t prefix[offsetof(Unit, position)];
        ShortVector points[4];
    } sparks;
    struct {
        uint8_t prefix[offsetof(Unit, position)];
        short coordinates[12];
    } pointArray;
    /* Each spark of a spinning ring: bit 7 while it shows, bits 4-6 pick its distance and angle, bits 0-3 its age. */
    struct {
        uint8_t prefix[offsetof(Unit, data.words)];
        uint8_t sparks[16];
    } spinningRing;
} SparkUnitData;
#define SPARK_UNIT_DATA(unit) ((SparkUnitData *)(unit))
#define g_squareCorners ((QuadCorner *)FAST_MEMORY(0x1F8000C0))
#define SIN(angle) (rcossin_tbl[((angle) & 0xfff) * 2])

#endif

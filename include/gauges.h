#ifndef MML2_GAUGES_H
#define MML2_GAUGES_H

#include "scalar_types.h"

typedef struct Gauge {
    uint8_t flags;
    uint8_t kind;
    uint8_t stackIndex;
    uint8_t frameStyle;
    uint8_t slide;
    uint8_t _05;
    uint16_t drainDelay;
    union {
        struct {
            uint8_t red;
            uint8_t green;
            uint8_t blue;
            uint8_t lifeShift;
        } bytes;
        uint32_t color;
    } colorData;
    int16_t x;
    uint16_t clut;
    int16_t lastLife;
    uint16_t lifeLength;
    uint16_t drainLength;
    uint16_t maxLength;
    struct EntityBody *owner;
} Gauge;

typedef struct {
    uint8_t kind, pad;
    signed char dx;
    uint8_t dy;
    uint8_t u, v, w, h;
} GaugeFramePart;

typedef struct {
    uint8_t mode, sub, firstPart, partCount;
} GaugeFrameStyle;

extern GaugeFrameStyle g_gaugeFrameStyles[];

extern GaugeFramePart g_gaugeFrameParts[];

#define GAUGE_COUNT 6
#define GAUGE_UPDATE 0x01
#define GAUGE_DRAW 0x02
#define GAUGE_HIDDEN 0
#define GAUGE_SLIDING_IN 1
#define GAUGE_SHOWN 2
#define GAUGE_SLIDING_OUT 3

typedef union GaugeFlags {
    Gauge gauge;
    struct {
        signed char flags;
    } signedFlags;
} GaugeFlags;

#define GAUGE_DATA(gauge) ((GaugeFlags *)(gauge))

extern Gauge g_gauges[GAUGE_COUNT];
#define g_lifeGauges (g_gauges + 3)
extern uint16_t g_gaugeFrameCluts[4];
#define g_topGaugeFrameStyle (g_gaugeFrameParts[12].pad)
void UpdateGauges(void);
void DrawGauges(void);

#endif

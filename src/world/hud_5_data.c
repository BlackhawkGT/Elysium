#include "gauges.h"
#include "state_tables.h"

/* 0x800DC1C4 */
GaugeFrameStyle g_gaugeFrameStyles[12] = {
    { 0, 18, 0, 5 }, { 0, 0, 5, 3 },  { 0, 3, 8, 4 }, { 1, 4, 12, 3 }, { 1, 4, 15, 3 }, { 1, 4, 18, 3 },
    { 1, 4, 21, 3 }, { 2, 8, 24, 3 }, { 0, 0, 0, 4 }, { 0, 0, 0, 8 },  { 0, 0, 0, 16 }, { 0, 0, 0, 32 },
};

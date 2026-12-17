#ifndef MML2_GAUGE_UPDATES_H
#define MML2_GAUGE_UPDATES_H

#include "gauges.h"

typedef struct GaugeSlide {
    int16_t flag;
    int16_t speed;
    int16_t max;
    int16_t min;
} GaugeSlide;

extern GaugeSlide g_gaugeSlides[];

void UpdateTopLifeGauge(Gauge *gauge);
void UpdateBottomLifeGauge(Gauge *gauge);

#endif

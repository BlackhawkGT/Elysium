#include "gauges.h"
#include "state_tables.h"

void UpdateLifeGauge(Gauge *gauge);
void UpdateGauge1(struct Gauge *gauge);
void UpdateSpecialWeaponGauge(Gauge *gauge);
void UpdateTopLifeGauge(Gauge *gauge);
void UpdateBottomLifeGauge(Gauge *gauge);
void DrawLifeGauge(Gauge *gauge);
void DrawGauge1(Gauge *gauge);
void DrawSpecialWeaponGauge(Gauge *gauge);
void DrawTopLifeGauge(Gauge *gauge);
void DrawBottomLifeGauge(Gauge *gauge);

/* 0x800DC174 - update function of each gauge kind */
void (*GaugeUpdaters[])(Gauge *) = {
    UpdateLifeGauge, UpdateGauge1, UpdateSpecialWeaponGauge, UpdateTopLifeGauge, UpdateBottomLifeGauge,
};

/* 0x800DC188 - draw function of each gauge kind */
void (*GaugeDrawers[])(Gauge *gauge) = {
    DrawLifeGauge, DrawGauge1, DrawSpecialWeaponGauge, DrawTopLifeGauge, DrawBottomLifeGauge,
};

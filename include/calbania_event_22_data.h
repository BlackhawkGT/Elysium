#ifndef MML2_CALBANIA_EVENT_22_DATA_H
#define MML2_CALBANIA_EVENT_22_DATA_H

#include "scalar_types.h"

/* Each step holds the frame, the kind (0-3) and the spot index. */
extern uint16_t g_calbaniaEvent22Schedule[]; /* 0x80102F5C */
/* Each item pickup holds x, y, z, a spawn value and spawn value 2. */
extern int16_t g_calbaniaEvent22ItemPickupSpots[]; /* 0x80103024 */
/* Each explosion holds x, y, z, a spawn value, a heading and spawn value 2. */
extern int16_t g_calbaniaEvent22ExplosionSpots[]; /* 0x80103058 */
/* Each stage model holds a variant, x, y, z, a setting, setting 2 and spawn value 2. */
extern int16_t g_calbaniaEvent22StageModelSpots[]; /* 0x801030D0 */
extern int16_t g_calbaniaEvent22Timer;
extern int16_t g_calbaniaEvent22ScheduleStep;

#endif

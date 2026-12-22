#include "shoebafun_sparkle.h"

void SeraChargeSparkle_MotherZoneD_Init(Unit *self, CounterUnitData *data);
void SeraChargeSparkle_MotherZoneD_RiseAndGlow(Unit *self, CounterUnitData *data);

/* 0x800FB684 */
CounterUnitFunc g_seraChargeSparkleMotherZoneDStates[] = {
    SeraChargeSparkle_MotherZoneD_Init,
    SeraChargeSparkle_MotherZoneD_RiseAndGlow,
};

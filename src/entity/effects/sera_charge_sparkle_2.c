#include "game_functions.h"
#include "sera_charge_sparkle.h"

/* 0x800F3348 */
void SeraChargeSparkle_MotherZoneD_RiseAndGlow(Unit *self, CounterUnitData *data)
{
    if (--*(int16_t *)&data->timer) {
        self->position.y -= 64;
        QueueDoubleGlowSprite(self, data);
        return;
    }
    RemoveUnit(self);
}

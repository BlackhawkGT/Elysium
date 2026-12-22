#include "angles.h"
#include "effect_sprite.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "random.h"
#include "sera_charge_sparkle.h"
#include "unit_sprite_animation.h"

/* 0x800F32D4 */
void SeraChargeSparkle_MotherZoneD_Init(Unit *self, CounterUnitData *data)
{
    data->timer = 12;
    data->valueData.value = (NEXT_RANDOM2() & 0x1f) + 8;
    QueueDoubleGlowSprite(self, data);
    self->state++;
}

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

extern CounterUnitFunc g_seraChargeSparkleMotherZoneDStates[];

/* 0x800F3298 */
void UpdateSeraChargeSparkle_MotherZoneD(Unit *self)
{
    g_seraChargeSparkleMotherZoneDStates[self->state](self, COUNTER_UNIT_DATA(self));
}

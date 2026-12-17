#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "reaverbot_functions.h"
#include "state_tables.h"

extern ModelFunc g_wojigaironFireBreathStates[];

/* 0x800ED0F8 */
void UpdateWojigaironFireBreath(Model *self)
{
    g_wojigaironFireBreathStates[self->state](self);
}

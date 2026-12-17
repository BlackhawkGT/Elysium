#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "servbot_mole.h"
#include "servbot_mole_states.h"

/* 0x800F6274 */
void ServbotMole_SetHitSphere(Actor *self, int harmless)
{
    uint32_t hi;
    uint32_t lo;
    uint32_t mid;
    g_servbotMoleData->hit.x = self->previousPosition.x.parts.units;
    g_servbotMoleData->hit.z = self->previousPosition.z.parts.units;
    g_servbotMoleData->hit.flags = 0;
    if (harmless == 0) {
        mid = 0xa0000;
        lo = g_entityStats[self->type][self->statsRow].contactDamage;
        hi = 0;
    } else {
        mid = 0x10000;
        lo = 0;
        hi = 0xff000000;
    }
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units - 64;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts.x, &g_servbotMoleData->hit, (uint32_t)self->index << 24 | 0x400014, hi | mid | lo);
}

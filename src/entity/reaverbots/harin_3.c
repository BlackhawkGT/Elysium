#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "main_tables.h"
#include "puurian_harin_miroc.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F1A50 */
uint32_t Harin_TakeHit(Actor *self)
{
    int lifeLost;
    uint32_t damage;
    HarinData *data = HARIN_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        lifeLost = damage;
        AddEntityLife(self, -lifeLost);
        data->damageUntilRetreat -= lifeLost;
        if ((data->damageUntilRetreat <= 0) || (self->life < 0)) {
            data->damageUntilRetreat = 800;
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                ENTITY_START_STATE(self, 0x501);
            } else {
                ENTITY_START_STATE(self, 0x401);
            }
        }
    }
    return 0;
}

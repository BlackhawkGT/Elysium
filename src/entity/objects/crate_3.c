#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_misc.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F77E0 */
uint32_t Crate_TakeDamage(Model *self)
{
    uint32_t result;
    uint32_t hit;
    uint32_t kind;
    int damage;
    EntityStats *stats;
    result = 0;
    kind = self->variant & 0x7f;
    hit = CRATE_DATA(self)->hit.flags;
    stats = &g_entityVariantStats[self->type][kind];
    damage = hit & HIT_DAMAGE;
    if (damage != 0 && (hit & (HIT_ATTACK | HIT_FROM_PLAYER)) != 0) {
        if ((kind == 1 || kind == 2) && (damage >= stats->stunDamage || (hit & HIT_HEAVY) != 0)) {
            result = 2;
        }
        switch (kind) {
            case 0:
            case 2:
                self->tint = ENTITY_TINT_FLASH;
                if (AddEntityLife(self, -damage) != 0) {
                    result = 1;
                }
        }
    }
    return result;
}

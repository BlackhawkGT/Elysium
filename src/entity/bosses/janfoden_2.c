#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "gemeinschaft_janfoden.h"
#include "janfoden_combat.h"

/* 0x800F49EC */
void Janfoden_RunStep(Actor *self)
{
    uint16_t entityFloorHeight;
    JanfodenData *data = JANFODEN_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    g_janfodenSteps[self->step](self);
    entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
    self->position.components.y.parts.units = entityFloorHeight;
    if ((data->status & 2) == 0) {
        Janfoden_TakeHit(self);
    }
}

/* 0x800F53C0 */
uint32_t Janfoden_TakeHit(Actor *self)
{
    int lifeLost;
    int died;
    uint32_t damage;
    damage = JANFODEN_DATA(self)->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((JANFODEN_DATA(self)->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK | HIT_STRENGTH_RESULT)) !=
            0) {
            self->tint = ENTITY_TINT_FLASH;
            lifeLost = damage;
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x80106CD4 */
ActorFunc g_janfodenSteps[5] = {
    Janfoden_WaitForPlayer,    Janfoden_AimAtPlayer,    Janfoden_FireAtPlayer,
    Janfoden_WalkTowardPlayer, Janfoden_ChargeAtPlayer,
};

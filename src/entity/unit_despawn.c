#include "drill_bon_bomb_tether.h"
#include "entity.h"
#include "game_functions.h"

/* 0x800F9760 */
void DespawnUnit(struct Unit *unit)
{
    RemoveUnit(unit);
}

/* 0x800FF134 */
void DespawnUnit2(struct Unit *unit)
{
    RemoveUnit(unit);
}

/* 0x80052FFC */
void DespawnSmallEntity(SmallEntity *self)
{
    RemoveSmallEntity(self);
}

/* 0x80100A14 */
void DespawnSmallEntity2(SmallEntity *self)
{
    RemoveSmallEntity(self);
}

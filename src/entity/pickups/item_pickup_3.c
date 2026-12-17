#include "entity.h"
#include "game_functions.h"
#include "item_pickup_states.h"
#include "player.h"
#include "struct_copies.h"

/* 0x800ED2D4 */
void UpdateItemPickup(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_itemPickupStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE)
        AddShadow((struct EntityBody *)self, 32, 256, 0);
}

/* 0x800F3F70 in DAT/ST2BT.BIN, 0x800FE924 in DAT/ST3BT.BIN */
void (*g_itemPickupStates[2])(Model *self) = { ItemPickup_Init, ItemPickup_WaitForPickup };

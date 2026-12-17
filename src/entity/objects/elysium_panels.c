#include "entity.h"
#include "game_functions.h"
#include "player.h"
#include "common_entity_dispatchers.h"
#include "entity_dispatch.h"

/* 0x800EB254 */
void ElysiumPanels_Init(Model *self)
{
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->state++;
}

extern ModelFunc g_elysiumPanelsStates[];

/* 0x800EB218 */
void UpdateElysiumPanels(Model *self)
{
    ENTITY_HANDLER(self, g_elysiumPanelsStates, state)(self);
}

#include "entity.h"
#include "game_functions.h"
#include "gas_cloud_states.h"

/* 0x800FD2F8 */
void UpdateGasCloud(SceneObject *self)
{
    if (!g_gasCloudStates[self->state](self, (GasCloudData *)&self->data)) {
        if (TestEntityMapCollision((EntityBody *)self) < 0)
            MoveEntityWithMapCollision((EntityBody *)self);
    } else
        RemoveObject(self);
}

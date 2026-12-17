#include "common_entity_dispatchers.h"
#include "entity.h"
#include "scalar_types.h"
#include "game_functions.h"

extern void (*g_explosionFlashStates[])(Unit *self, uint8_t *data);

/* 0x800EEBA0 */
void UpdateExplosionFlash(Unit *self)
{
    g_explosionFlashStates[self->state](self, self->data.bytes);
}

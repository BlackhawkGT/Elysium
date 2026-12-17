#include "entity.h"
#include "galgalfummi_arena_controller.h"
#include "game_functions.h"

/* 0x800FFEE0 */
void GalgalfummiArenaController_RemoveWhenIdle(SmallEntity *self)
{
    if (!(*(signed char *)&self->spawn.settings.spawnSetting & 0xF1))
        RemoveSmallEntity(self);
}

#include "fog_fader.h"
#include "compact_scene_work.h"
#include "entity.h"

/* 0x800F68E4 */
void InitFogFader(Unit *self, FogFaderWork *data)
{
    data->source = (Actor *)self->spawn.owner;
    data->level = 0;
    ++self->state;
}

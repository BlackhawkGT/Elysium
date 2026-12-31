#include "compact_scene_work.h"
#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "fog_fader.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "ps1_libgte.h"

extern void (*g_fogFaderStates[])(Unit *self, FogFaderWork *data);

/* 0x800F6904 */
void FadeInFogColor(Unit *self, FogFaderWork *data)
{
    int level;
    if (data->source->subPhase) {
        if (data->level < 63)
            ++data->level;
        level = data->level;
        SetFarColor(level * 2, level, level);
        SetFogNear((int)data->level * 16 + 80 * 16, 384);
        g_player.drag = (uint8_t)(data->level >> 1);
    } else
        ++self->state;
}

/* 0x800F69A0 */
void FadeOutFogColor(Unit *self, FogFaderWork *data)
{
    int level;
    --data->level;
    if (data->level) {
        level = data->level;
        SetFarColor(level * 2, level, level);
        SetFogNear((int)data->level * 16 + 80 * 16, 384);
        g_player.drag = (uint8_t)(data->level >> 1);
    } else
        RemoveSmallEntity(self);
}

/* 0x800F68E4 */
void InitFogFader(Unit *self, FogFaderWork *data)
{
    data->source = (Actor *)self->spawn.owner;
    data->level = 0;
    ++self->state;
}

/* 0x800F68A8 */
void UpdateFogFader(Unit *self)
{
    g_fogFaderStates[self->state](self, (FogFaderWork *)&self->data);
}

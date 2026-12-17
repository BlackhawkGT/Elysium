#include "callbacks.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "models_misc.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "world_functions.h"

/* 0x800EF1D0 */
void Stalactite_Variant1_RunStep(Model *self)
{
    StalactiteData *data = STALACTITE_DATA(self);
    EntityStats *stats;
    uint32_t flags = 0;
    int hitFlags;
    int16_t center[3];
    uint32_t actorIndex;
    stats = g_entityVariantStats[self->type] + self->subtype;
    if (!*(signed char *)&self->spawn.settings.spawnSetting) {
        flags = stats->contactDamage;
    }
    if (data->hit.flags & (HIT_TOUCH | HIT_DAMAGE)) {
        SpawnFourStalactitePieces(self);
        self->state = 2;
        return;
    }
    g_stalactiteVariant1Steps[self->step](self);
    if (!*(signed char *)&self->spawn.settings.spawnSetting) {
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        center[0] = self->position.components.x.parts.units;
        center[1] = self->position.components.y.parts.units;
        center[2] = self->position.components.z.parts.units;
        actorIndex = (uint32_t)self->index << 24;
        hitFlags = HIT_CLASS_OBJECT | HIT_NO_LOCK_ON;
        AddHitSphere(center, &data->hit,
                     actorIndex | (((uint32_t)stats->hitStrength << 9) | hitFlags) |
                         (g_stalactiteHitRadii[*(signed char *)&self->spawn.settings.spawnSetting] >> 2),
                     flags | HIT_BODY);
    }
}

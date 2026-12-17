#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800F6B7C */
void Stalactite_RunStep(Model *self)
{
    StalactiteData *data = STALACTITE_DATA(self);
    EntityStats *stats;
    short lifeBefore;
    short bottom[3];
    short top[3];
    stats = g_entityVariantStats[self->type];
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        if ((data->hit.flags & HIT_KNOCKDOWN) != 0) {
            lifeBefore = self->life;
            AddEntityLife(self, -(data->hit.flags & HIT_DAMAGE));
            data->damageTaken -= (uint8_t)lifeBefore - (uint8_t)self->life;
            self->life = lifeBefore;
            data->flags |= 1;
            self->phase = 0;
            while ((signed char)data->damageTaken < 0) {
                self->life--;
                data->damageTaken += 4;
                if (self->life < 0) {
                    self->life = -1;
                    self->step = 1;
                    self->phase = 0;
                }
            }
        } else {
            lifeBefore = self->life;
            AddEntityLife(self, -(data->hit.flags & HIT_DAMAGE));
            data->damageTaken -= (uint8_t)lifeBefore - (uint8_t)self->life;
            self->life = lifeBefore;
            if ((signed char)data->damageTaken < 0) {
                self->life = lifeBefore - 1;
                data->damageTaken += 79;
                if (self->life < 0) {
                    self->life = -1;
                    self->step = 1;
                    self->phase = 0;
                }
            }
        }
    }
    g_stalactiteSteps[self->step](self);
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    bottom[0] = self->position.components.x.parts.units;
    bottom[1] = self->position.components.y.parts.units - 64;
    bottom[2] = self->position.components.z.parts.units;
    top[0] = self->position.components.x.parts.units;
    top[1] = self->position.components.y.parts.units - 384;
    top[2] = self->position.components.z.parts.units;
    AddHitCapsule(bottom, 24, top, 75, &data->hit,
                  ((uint32_t)self->index << 24) | ((((uint32_t)stats->hitStrength << 9) | 0x401000) & 0x00ffffff),
                  stats->contactDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
}

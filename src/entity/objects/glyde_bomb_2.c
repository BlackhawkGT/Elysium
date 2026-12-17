#include "scene_entity_functions.h"
#include "common_unit_work.h"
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
#include "player.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "sound_names.h"

/* 0x800F6AA8 */
void UpdateGlydeBomb(Model *self)
{
    EntityStats *stats;
    GlydeBombData *data;
    RecoveredShortVector3 center;
    stats = g_entityVariantStats[self->type] + self->variant;
    data = GLYDE_BOMB_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeBombStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((data->status & 8) != 0) {
            if (GetDistance3D(&self->position.coordinates, &g_player.position.coordinates) > g_drawDistance * 4) {
                RemoveModel(self);
                return;
            }
        }
        if (self->position.components.y.parts.units > g_drawDistance * 4) {
            RemoveModel(self);
            return;
        }
        if (data->landed != 0) {
            if (--data->fuse < 90 && (data->fuse & 1) != 0) {
                self->tint = 0x1f;
                if (data->fuse % 3 == 0) {
                    PlaySoundAt(SOUND_GLYDE_BOMB_FUSE_TICK, &self->position.coordinates);
                }
            }
            if (data->fuse < 0) {
                data->landed = 0;
                ENTITY_START_STATE(self, 4);
            }
        }
        if ((data->flags & GLYDE_BOMB_NO_HIT_SPHERE) == 0) {
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units;
            center.z = self->position.components.z.parts.units;
            data->hit.flags = 0;
            data->hit.x = self->previousPosition.x.parts.units;
            data->hit.z = self->previousPosition.z.parts.units;
            if ((data->flags & GLYDE_BOMB_THROWN) == 0) {
                AddHitSphere(&center.x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x40000a),
                             stats->contactDamage | (HIT_ATTACK | HIT_NO_DANGER_WARNING));
            } else {
                AddHitSphere(&center.x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x20000a),
                             stats->contactDamage | HIT_FROM_PLAYER);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 32, 256, 0);
        }
    }
}

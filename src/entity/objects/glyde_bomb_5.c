#include "collision_shape.h"
#include "entity_stats.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"

extern CollisionShape g_glydeBombCollisionShape;

/* 0x800F700C */
void GlydeBomb_RestAndStartFuse(Model *self)
{
    GlydeBombData *data = GLYDE_BOMB_DATA(self);
    uint32_t hit;
    unsigned damage;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0 && (hit & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -(int)damage) != 0) {
            ENTITY_START_STATE(self, 4);
            GlydeBomb_Explode(self);
            return;
        }
    }
    if (self->phase == 0) {
        data->flags = 4;
        if (data->landed == 0) {
            data->landed = 1;
            data->fuse = 150;
        }
        ENTITY_START_PHASE(self, 1);
    }
}

/* 0x800F6D64 */
void GlydeBomb_Init(Model *self)
{
    EntityStats *stats;
    unsigned life;
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;

    stats = g_entityVariantStats[self->type];
    life = stats[self->variant].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_glydeBombCollisionShape;
    self->extraCollisionShapes = g_glydeBombExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->acceleration.y = 64;
    if (self->variant == 0) {
        ENTITY_START_STATE(self, 1);
    } else {
        ENTITY_START_STATE(self, 3);
    }
}

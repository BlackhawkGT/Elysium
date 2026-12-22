#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "entity_state_dispatch.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera_missile_blast.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"

extern SceneObjectFunc g_seraMissileBlastStates[];

/* 0x800F15C0 */
void UpdateSeraMissileBlast(SceneObject *self)
{
    ENTITY_HANDLER(self, g_seraMissileBlastStates, state)(self);
}

/* 0x800F15FC */
void SeraMissileBlast_Init(SceneObject *self)
{
    ExpandingBlastData *data = EXPANDING_BLAST_DATA(self);
    Unit *glow;
    data->size = 128;
    DrawPulsingColumn(self, 128);
    glow = CreateStageUnit();
    if (glow != 0) {
        glow->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        *(uint16_t *)&glow->type = 2;
        glow->spawnFlags |= 1;
        *(uint16_t *)&glow->variant = 0;
        glow->spawn.spawnSettings = 0xcf00c00;
        glow->subPhase = data->size >> 4;
        glow->position.x = self->position.components.x.parts.units;
        glow->position.y = self->position.components.y.parts.units;
        glow->position.z = self->position.components.z.parts.units;
    }
    {
        EntityBody *owner = self->spawn.owner;
        self->collisionShape = &g_seraMissileBlastCollisionShape;
        data->glow = glow;
        data->spawnSettingsData.owner = owner;
    }
    self->step = 0;
    self->state++;
}

/* 0x800F16D0 */
void SeraMissileBlast_ExpandAndPushPlayer(SceneObject *self)
{
    Player *player = &g_player;
    ExpandingBlastData *data = EXPANDING_BLAST_DATA(self);
    SmallEntity *particle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    PaddedShortVector center;

    switch (self->step) {
        case 0:
            data->size += 128;
            if (data->size > 768) {
                data->timer = 192;
                self->step++;
            } else if (data->spawnSettingsData.owner->life < 0) {
                self->step += 2;
            }
            break;
        case 1:
            data->timer--;
            if (data->timer == 0) {
                data->timer = 64;
                self->step++;
            } else if (data->spawnSettingsData.owner->life < 0) {
                self->step++;
            }
            break;
        case 2:
            data->size -= 16;
            if (data->size == 0) {
                data->glow->subPhase = 0;
                RemoveObject(self);
                return;
            }
            break;
    }
    DrawPulsingColumn(self, data->size);
    data->glow->subPhase = data->size >> 4;
    if (g_seraMissileBlastParticleFrames[g_frameCounter & 0x1f] != 0) {
        particle = CreateSmallEntity();
        if (particle != 0) {
            particle->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
            particle->type = 6;
            particle->spawn.owner = (void *)&data->size;
            particle->position.x = self->position.components.x.parts.units;
            particle->position.y = self->position.components.y.parts.units;
            particle->position.z = self->position.components.z.parts.units;
        }
    }
    /* Dead code - filled but never read. */
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    data->hit = 0;
    data->hitX = self->position.components.x.parts.units;
    data->hitZ = self->position.components.z.parts.units;
    if (GetDistanceXZ(&player->position.coordinates, &self->position.coordinates) < data->size * 4) {
        player->beingPulled = 1;
        player->pullCenter.x = self->position.components.x.parts.units;
        player->pullCenter.y = self->position.components.y.parts.units;
        player->pullCenter.z = self->position.components.z.parts.units;
        player->pullStrength = 512;
        player->pullRadius = data->size << 2;
    }
}

#include "drache_ships.h"
#include "effect_functions.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "main_resource_sound_dispatch.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player_views.h"
#include "save_data.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "world_functions.h"
#include "entity_allocators.h"

typedef struct {
    short x, y, z, pad;
} PaddedPoint;

/* 0x800F1C90 */
void BazookaRocket_FlyAndHit(SceneObject *self)
{
    EntityStats *stats;
    BazookaRocketData *data;
    Unit *smoke;
    int hit, texU, texRight;
    uint32_t *packet;
    PaddedPoint a, b;
    data = BAZOOKA_ROCKET_DATA(self);
    stats = &g_entityStats[0x2d][1];
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, -768);
    self->velocity.y += 4;
    hit = TestEntityMapCollision(self);
    if (hit < 0 || --data->lifetime == 0 || (data->hit.flags & (HIT_TOUCH | HIT_BODY))) {
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units, self->position.components.y.parts.units,
                                 self->position.components.z.parts.units);
        if (hit < 0)
            QueueMapPieceHit(hit, stats->attackDamage);
        RemoveObject(self);
        return;
    }
    a.x = self->position.components.x.parts.units;
    a.y = self->position.components.y.parts.units;
    a.z = self->position.components.z.parts.units;
    b.x = self->previousPosition.x.parts.units;
    b.y = self->previousPosition.y.parts.units;
    b.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    AddHitCapsule(&a.x, 5, &b.x, 5, &data->hit, (uint32_t)self->index << 24 | 0x601000, stats->attackDamage | 0x180000);
    packet = g_nextEffectPacket;
    packet[1] = 0x2c808080;
    packet[2] = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                (self->position.components.x.parts.units & 0xffff);
    packet[4] = self->position.components.z.parts.units & 0xffff;
    packet[3] = 0x7c1180e0;
    packet[5] = 0x2f80ff;
    packet[7] = 0x9fe0;
    packet[9] = 0x9fff;
    packet[6] = 0x10;
    packet[8] = 0;
    packet += 10;
    texU = data->frame << 5;
    texRight = texU + 0x9f;
    a.x = (self->previousPosition.x.parts.units - self->position.components.x.parts.units) >> 1;
    a.y = (self->previousPosition.y.parts.units - self->position.components.y.parts.units) >> 1;
    a.z = (self->previousPosition.z.parts.units - self->position.components.z.parts.units) >> 1;
    b.x = self->position.components.x.parts.units + a.x;
    b.y = self->position.components.y.parts.units + a.y;
    b.z = self->position.components.z.parts.units + a.z;
    packet[1] = 0x2e808080;
    packet[2] = ((uint32_t)(uint16_t)b.y << 16) | (b.x & 0xffff);
    packet[4] = b.z & 0xffff;
    packet[3] = (texU + 0x80) | 0x7d13e000;
    packet[5] = texRight | 0x2fe000;
    packet[7] = (texU + 0x80) | 0xff00;
    packet[9] = texRight | 0xff00;
    packet[6] = 0x20;
    packet[8] = 0;
    data->frame = (data->frame + 1) & 3;
    g_nextEffectPacket = packet + 10;

    smoke = CreateCommonUnit();
    if (smoke != 0) {
        smoke->flags = 3;
        smoke->type = 0;
        smoke->variant = 8;
        smoke->spawnFlags |= 2;
        *(PaddedPoint *)&smoke->position = b;
        smoke->spawn.values.spawnValue = 40;
    }
}

#include "struct_copies.h"
#include "effect_sprite.h"
#include "state_tables.h"
#include "scene_objects.h"
#include "scalar_types.h"
#include "player_views.h"
#include "packet_tags.h"
#include "geetz_wingtip_trail_work.h"
#include "game_macros.h"
#include "game_globals.h"
#include "game_functions.h"
#include "fixed_point.h"
#include "entity.h"
#include "drache_ships.h"

/* 0x800F80F4 */
void DrawScrollingSegmentStrip(SceneObject *self)
{
    int speed = -(self->velocity.z >> 2);
    EntityPosition saved;
    SegmentTrailData *data = SEGMENT_TRAIL_DATA(self);
    signed char count;
    uint16_t size;
    uint16_t offset;
    unsigned left;
    unsigned right;
    EffectSprite *packet;
    saved.x.parts.units = self->position.components.x.parts.units;
    saved.y.parts.units = self->position.components.y.parts.units;
    saved.z.parts.units = self->position.components.z.parts.units;
    count = 0;
    do {
        MoveEntityByRotation((struct EntityBody *)self, self->velocity.x, self->velocity.y, speed);
        if (self->variant == 0) {
            size = 64 - ((count << 1) * (count << 1) >> 4);
        } else {
            size = (34 - (count << 1)) << 1;
        }
        offset = count % 3 * 32 + data->distanceData.scrolling.scroll;
        if (offset > 64) {
            offset = 0;
        }
        left = offset;
        right = left + 31;
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = 0x2e606060;
        g_nextEffectPacket = (uint32_t *)(packet + 1);
        packet->xy = ((uint32_t)self->position.components.y.parts.units << 16) |
                     (uint16_t)self->position.components.x.parts.units;
        packet->z = (uint16_t)self->position.components.z.parts.units;
        packet->uv0Clut = 0x7cd24000 | left;
        packet->uv1Tpage = right | 0x2f4000;
        packet->uv2 = left | 0x5f00;
        packet->uv3 = right | 0x5f00;
        packet->sizeAngle = size;
        packet->x3y3 = 0;
        count++;
    } while (count < 16);
    data->distanceData.scrolling.scroll += 32;
    if (data->distanceData.scrolling.scroll > 64) {
        data->distanceData.scrolling.scroll = 0;
    }
    self->position.components.x.parts.units = saved.x.parts.units;
    self->position.components.y.parts.units = saved.y.parts.units;
    self->position.components.z.parts.units = saved.z.parts.units;
}

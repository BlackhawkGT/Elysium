#include "entity_helpers.h"
#include "game_functions.h"
#include "packet_tags.h"
#include "scene_objects.h"
#include "electric_ball.h"

/* 0x800FB5F8 */
void HoverGustaffLockOn_DrawSpinningSprites(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    PaddedShortVector spot;
    LongVector fromOwner;
    EffectPacket *packet;
    HoverGustaffLockOnData *data = HOVER_GUSTAFF_LOCK_ON_DATA(self);
    int i;
    int color = 0xc0;
    packet = (EffectPacket *)g_nextEffectPacket;
    if (++data->frame >= 8) {
        data->frame = 0;
    }
    for (i = 0; i < 8; i++) {
        fromOwner = RotateVectorYXZ(&data->owner->rotation, 0, 0, -(data->frame << 10) - (i << 13));
        spot.x = (short)(fromOwner.x >> 16) + data->owner->position.components.x.parts.units;
        spot.y = (short)(fromOwner.y >> 16) + data->owner->position.components.y.parts.units;
        spot.z = (short)(fromOwner.z >> 16) + data->owner->position.components.z.parts.units;
        packet->c = color | 0xf0000000;
        packet->mode = color;
        packet->xy = *(uint32_t *)&spot.x;
        packet->z = (uint16_t)spot.z;
        packet->tex = 0x80000;
        packet->tag = 0x4000;
        packet++;
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

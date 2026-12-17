#include "entity.h"
#include "flag_names.h"
#include "world_map_marker_data.h"
#include "game_globals.h"
#include "game_functions.h"
#include "game_macros.h"
#include "libgpu.h"
#include "libgte.h"
#include "packet_tags.h"
#include "scaled_sprite.h"
#include "rotating_ice_blade_functions.h"
#include "sky_effects.h"
#include "struct_copies.h"
#include "angles.h"
#include "hunter_seeker_updates.h"
#include <INLINE_C.H>
#include "position_math_functions.h"

/* 0x8010B1B4 */
signed char g_hunterSeekerShotSizes[4] = { 4, 7, 10, 13 };

/* 0x8010A878 */
uint32_t HunterSeekerShot_FlyAndDraw(Model *self, PlayerWeaponData *data)
{
    int viewPosition[4];
    PaddedShortVector points[6];
    MapPoint screen[7];
    TexturePageAndGouraudTriangleBlock *packet;
    uint32_t *layer;
    int mapHit;
    int size;
    int i;
    if (data->work.hit.flags & HIT_BODY) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        return 1;
    }
    if (self->entityCollision != 0) {
        return 2;
    }
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (--data->range != 0) {
        for (i = 0; i < 2; i++) {
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
            points[i].x = self->position.components.x.parts.units;
            points[i].y = self->position.components.y.parts.units;
            points[i].z = self->position.components.z.parts.units;
            mapHit = TestEntityMapCollision((EntityBody *)self);
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, data->attack);
                MoveEntityWithMapCollision((EntityBody *)self);
                return 2;
            }
        }
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        packet = (TexturePageAndGouraudTriangleBlock *)g_nextPacket;
        size = g_hunterSeekerShotSizes[data->level];
        points[2].z = (size * g_sinCosPairs[self->rotation.pitch & ANGLE_MASK][0]) >> 12;
        points[2].y = (size * g_sinCosPairs[self->rotation.pitch & ANGLE_MASK][1]) >> 12;
        points[2].x = (points[2].z * g_sinCosPairs[self->rotation.heading & ANGLE_MASK][0]) >> 12;
        points[2].z = (points[2].z * g_sinCosPairs[self->rotation.heading & ANGLE_MASK][1]) >> 12;
        points[3].x = (size * g_sinCosPairs[(self->rotation.heading + ANGLE_90) & ANGLE_MASK][0]) >> 12;
        points[3].z = (size * g_sinCosPairs[(self->rotation.heading + ANGLE_90) & ANGLE_MASK][1]) >> 12;
        points[3].y = 0;
        points[4].x = (points[0].x + points[1].x) >> 1;
        points[4].y = (points[0].y + points[1].y) >> 1;
        points[4].z = (points[0].z + points[1].z) >> 1;
        points[5].x = points[0].x - points[1].x;
        points[5].x += points[5].x;
        points[5].y = points[0].y - points[1].y;
        points[5].y += points[5].y;
        points[5].z = points[0].z - points[1].z;
        points[5].z += points[5].z;
        points[0].x = points[4].x + points[5].x;
        points[0].y = points[4].y + points[5].y;
        points[0].z = points[4].z + points[5].z;
        points[1].x = points[4].x - points[5].x;
        points[1].y = points[4].y - points[5].y;
        points[1].z = points[4].z - points[5].z;
        gte_ldv0(&points[0]);
        gte_rt();
        gte_stlvnl(viewPosition);
        if (viewPosition[2] > g_pointDrawDistance * 4 || viewPosition[2] < 48) {
            return 0;
        }
        gte_rtps();
        gte_stsxy(&screen[0]);
        gte_ldv0(&points[1]);
        gte_rtps();
        gte_stsxy(&screen[1]);
        points[5].x = points[4].x + points[2].x;
        points[5].y = points[4].y + points[2].y;
        points[5].z = points[4].z + points[2].z;
        gte_ldv0(&points[5]);
        gte_rtps();
        gte_stsxy(&screen[2]);
        points[5].x = points[4].x + points[3].x;
        points[5].y = points[4].y + points[3].y;
        points[5].z = points[4].z + points[3].z;
        gte_ldv0(&points[5]);
        gte_rtps();
        gte_stsxy(&screen[3]);
        points[5].x = points[4].x - points[2].x;
        points[5].y = points[4].y - points[2].y;
        points[5].z = points[4].z - points[2].z;
        gte_ldv0(&points[5]);
        gte_rtps();
        gte_stsxy(&screen[4]);
        points[5].x = points[4].x - points[3].x;
        points[5].y = points[4].y - points[3].y;
        points[5].z = points[4].z - points[3].z;
        gte_ldv0(&points[5]);
        gte_rtps();
        gte_stsxy(&screen[5]);
        CopyScreenPoint(&screen[6], &screen[2]); /* frame interpolation */
        layer = &g_orderingTable[viewPosition[2] >> 2];
        for (i = 0; i < 8; i++) {
            packet->page.code[0] = 0xe1000220;
            packet->page.tag = PACKET_LINK((uint32_t *)&packet->gouraudTriangle) | 0x1000000;
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.r0) = 0x32000000;
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.x0) =
                *(uint32_t *)&screen[i >> 2];
                CopyScreenPoint(&packet->gouraudTriangle.x0, &screen[i >> 2]); /* frame interpolation */
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.x1) =
                *(uint32_t *)&screen[(i & 3) + 2];
                CopyScreenPoint(&packet->gouraudTriangle.x1, &screen[(i & 3) + 2]); /* frame interpolation */
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.x2) =
                *(uint32_t *)&screen[(i & 3) + 3];
                CopyScreenPoint(&packet->gouraudTriangle.x2, &screen[(i & 3) + 3]); /* frame interpolation */
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.r1) =
                GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.r2) =
                    g_pl00r0fScaledSpriteColors[data->level >> 1];
            packet->gouraudTriangle.tag = *layer | 0x6000000;
            *layer = PACKET_ADDRESS(packet);
            packet++;
        }
        g_nextPacket = (uint32_t *)packet;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 3;
}

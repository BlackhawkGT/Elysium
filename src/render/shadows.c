#include "angles.h"
#include "camera_orbit.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_render_list.h"
#include "libgpu.h"
#include "map_render_state.h"
#include "map_tile_work.h"
#include "packet_tags.h"
#include "player.h"
#include "player_struct.h"
#include "scene_geometry_packets.h"
#include "shadow_queue.h"
#include "sine_cosine_table.h"
#include <INLINE_C.H>
#include "main_draw_commands.h"

/* 0x8003B264 */
void AddShadow(EntityBody *entity, int radius, int scale, int mode)
{
    int y;
    if (g_queuedShadowsEnd < &g_queuedShadows[QUEUED_SHADOW_COUNT]) {
        if (entity->onEntity != 0) {
            y = entity->position.components.y.parts.units;
            g_queuedShadowsEnd->y = y;
        } else {
            y = GetEntityFloorHeight(entity);
            if (y < entity->position.components.y.parts.units) {
                y = entity->position.components.y.parts.units;
            }
            g_queuedShadowsEnd->y = y;
        }
        g_queuedShadowsEnd->height = y - entity->position.components.y.parts.units;
        g_queuedShadowsEnd->radiusAndShape = (radius & 0x7fff) | ((uint32_t)(mode & 1) << 15);
        if (entity->index == 0) {
            g_queuedShadowsEnd->x = ((Player *)entity)->partPositions[8].x >> g_mapScaleShift;
            g_queuedShadowsEnd->z = ((Player *)entity)->partPositions[8].z >> g_mapScaleShift;
            g_queuedShadowsEnd->angle =
                ((entity->rotation.heading - ((Player *)entity)->rotationOffset.heading) & ANGLE_MASK) |
                ((uint32_t)(scale >> 5) << 12);
        } else {
            g_queuedShadowsEnd->x = entity->position.components.x.parts.units;
            g_queuedShadowsEnd->z = entity->position.components.z.parts.units;
            g_queuedShadowsEnd->angle = (entity->rotation.heading & ANGLE_MASK) | ((uint32_t)(scale >> 5) << 12);
        }
        HookShadowCaster(g_queuedShadowsEnd, entity); /* frame interpolation */
        g_queuedShadowsEnd++;
    }
}

/* 0x8003B3E0 */
void AddShadowAt(EntityBody *entity, short *position, int radius, int scale, int mode)
{
    int y;
    QueuedShadow *shadow;
    if ((uintptr_t)g_queuedShadowsEnd < (uintptr_t)&g_queuedShadows[QUEUED_SHADOW_COUNT]) {
        if (entity->onEntity != 0) {
            y = position[1];
            g_queuedShadowsEnd->y = (uint16_t)y;
        } else {
            y = GetEntityFloorHeight(entity);
            if (y < position[1]) {
                y = position[1];
            }
            g_queuedShadowsEnd->y = (uint16_t)y;
        }
        shadow = g_queuedShadowsEnd;
        shadow->height = (uint16_t)(y - position[1]);
        shadow->radiusAndShape = (uint16_t)(radius & 0x7fff | ((uint32_t)mode & 1) << 15);
        shadow->x = position[0];
        shadow->z = position[2];
        shadow->angle = (uint16_t)(entity->rotation.heading & ANGLE_MASK | (uint32_t)(scale >> 5) << 12);
        HookShadowCaster(shadow, entity); /* frame interpolation */
        g_queuedShadowsEnd = shadow + 1;
    }
}

/* 0x8003B4F8 */
void DrawShadows(void)
{
    int z;
    int angle;
    int centerX;
    QueuedShadow *shadow;
    int spread;
    int signedRadius;
    SVECTOR corners[3];
    POLY_FT4 *packet;
    uint32_t distance;
    uint32_t brightness;
    uint32_t radius;
    int centerY;
    int centerZ;
    int shift;
    uint16_t angleIndex;
    uint32_t tx, tz;
    uint32_t *ot;

    if (g_screenWipeActive != 0) {
        g_queuedShadowsEnd = g_queuedShadows;
        return;
    }
    packet = (POLY_FT4 *)g_nextPacket;
    gte_SetRotMatrix(&g_viewMatrix);
    for (shadow = g_queuedShadows; shadow < g_queuedShadowsEnd; shadow++) {
        gte_SetTransVector(g_mapViewTranslation);
        gte_ldv0(&shadow->x);
        gte_rtps();
        distance = shadow->height;
        gte_stszotz(&z);
        if (z > ViewDistance(g_drawDistance) || z < g_nearDrawDistance || HookShadowTooHigh(shadow, distance > 576)) { /* frame interpolation */ /* farther view */
            continue;
        }
        if (distance < 64) {
            *(uint32_t *)&packet->r0 = 0x2e808080;
        } else {
            brightness = (576 - distance) >> 2;
            *(uint32_t *)&packet->r0 = 0x2e000000 | brightness << 16 | brightness << 8 | brightness;
        }
        centerX = shadow->x << g_mapScaleShift;
        centerZ = shadow->z << g_mapScaleShift;
        signedRadius = shadow->radiusAndShape;
        centerY = shadow->y << g_mapScaleShift;
        angle = shadow->angle;
        spread = (uint32_t)(angle & 0xf000) >> 6;
        radius = signedRadius & 0x7fff;
        angle &= ANGLE_MASK;
        shift = 12 - g_mapScaleShift;
        angleIndex = (angle - spread) & ANGLE_MASK;
        tx = g_sinCosPairs[angleIndex][0] * radius;
        corners[0].y = centerY;
        corners[0].x = (tx >> shift) + centerX;
        tz = g_sinCosPairs[angleIndex][1] * radius;
        corners[0].z = (tz >> shift) + centerZ;
        angleIndex = (angle + spread) & ANGLE_MASK;
        tx = g_sinCosPairs[angleIndex][0] * radius;
        corners[1].x = (tx >> shift) + centerX;
        corners[1].y = centerY;
        tz = g_sinCosPairs[angleIndex][1] * radius;
        corners[1].z = (tz >> shift) + centerZ;
        centerX = centerX * 2;
        centerZ = centerZ * 2;
        corners[2].x = centerX - corners[1].x;
        corners[2].y = centerY * 2 - corners[1].y;
        corners[2].z = centerZ - corners[1].z;
        gte_SetTransMatrix(&g_viewMatrix);
        gte_ldv3c(corners);
        gte_rtpt();
        corners[0].x = centerX - corners[0].x;
        corners[0].y = centerY * 2 - corners[0].y;
        corners[0].z = centerZ - corners[0].z;
        setClut(packet, 256, 497);
        setTPage(packet, 0, 2, 960, 0);
        gte_stsxy3_ft4(packet);
        gte_ldv0(corners);
        gte_rtps();
        if (signedRadius > 0) {
            setUVWH(packet, 32, 32, 31, 31);
        } else {
            setUVWH(packet, 64, 32, 31, 31);
        }
        gte_stsxy(&packet->x3);
        gte_avsz4();
        gte_stotz(&z);
        if (z < 1) {
            z = 1;
        }
        ot = g_orderingTable + z;
        packet->tag = *ot | 0x9000000;
        *ot = PACKET_ADDRESS(packet);
        HookShadowPacket(packet, shadow); /* frame interpolation */
        packet++;
    }
    g_nextPacket = (uint32_t *)packet;
    g_queuedShadowsEnd = g_queuedShadows;
}

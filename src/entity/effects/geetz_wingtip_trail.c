#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_states.h"
#include "geetz_wingtip_trail_work.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "world_map_marker_data.h"

/* 0x800F0630 */
void GeetzWingtipTrail_Init(Model *self, GeetzWingtipTrailWork *trail)
{
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->position.components.x.value = 0;
    self->position.components.y.value = 0;
    self->position.components.z.value = 0;
    trail->head = 0;
    trail->count = 0;
    trail->x[0] = self->spawn.wingtip->position.x;
    trail->y[0] = self->spawn.wingtip->position.y;
    trail->z[0] = self->spawn.wingtip->position.z;
    ++self->state;
}

/* 0x800F06A0 */
void GeetzWingtipTrail_TrackAndDraw(Model *self, GeetzWingtipTrailWork *trail)
{
    int i, remaining, radius;
    unsigned side;
    int nearerDepth;
    uint32_t color, previousColor;
    GeetzWingtipTrailPacket *packet;
    uint32_t *orderingTable;
    short point[3];
    MapPoint screen[2];
    MapPoint corners[8];
    short prevZ = (short)ReadOriginalStack(0x1F800368), z = (short)(ReadOriginalStack(0x1F800368) >> 16); /* original stack */
    unsigned k, k2;

    if (++trail->count > 26) {
        trail->count = 26;
    }
    if (self->position.components.x.value != 0 || self->position.components.z.value != 0) {
        for (i = 0; i < trail->count; i++) {
            trail->x[i] += self->position.components.x.parts.units;
            trail->z[i] += self->position.components.z.parts.units;
        }
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.x.value = 0;
        self->position.components.z.value = 0;
    }
    i = trail->head = (trail->head + 1) % 26;
    side = 0;
    point[0] = trail->x[i] = self->spawn.wingtip->position.x;
    point[1] = trail->y[i] = self->spawn.wingtip->position.y;
    point[2] = trail->z[i] = self->spawn.wingtip->position.z;
    TransformPlayerRenderVector(point, &screen[side].x);
    radius = ProjectRenderVector(point, 64, &prevZ);
    if (FixingOriginalBugs()) z = prevZ; /* bug fix */
    BeginFIRibbonTrail(self, trail->x, trail->y, trail->z, trail->head, trail->count, prevZ, z, 8); /* frame interpolation */
    k = side << 2;
    corners[k].x = screen[side].x - radius;
    corners[k].y = screen[side].y - radius;
    corners[k + 1].x = screen[side].x + radius + 1;
    corners[k + 1].y = screen[side].y - radius;
    corners[k + 2].x = screen[side].x + radius + 1;
    corners[k + 2].y = screen[side].y + radius + 1;
    corners[k + 3].x = screen[side].x - radius;
    corners[k + 3].y = screen[side].y + radius + 1;
    packet = (GeetzWingtipTrailPacket *)g_nextPacket;
    color = 0x3a343434;
    previousColor = 0x3a363636;
    remaining = trail->count;
    while (remaining > 1) {
        i = (i + 25) % 26;
        side ^= 1;
        point[0] = trail->x[i];
        point[1] = trail->y[i];
        point[2] = trail->z[i];
        TransformPlayerRenderVector(point, &screen[side].x);
        k = side << 2;
        radius = ProjectRenderVector(point, (16 - (remaining >> 1)) * 8, &z);
        corners[k].x = screen[side].x - radius;
        corners[k].y = screen[side].y - radius;
        corners[k + 1].x = screen[side].x + radius + 1;
        corners[k + 1].y = screen[side].y - radius;
        corners[k + 2].x = screen[side].x + radius + 1;
        corners[k + 2].y = screen[side].y + radius + 1;
        corners[k + 3].x = screen[side].x - radius;
        corners[k + 3].y = screen[side].y + radius + 1;
        if (radius != 0) {
            nearerDepth = prevZ < z ? prevZ : z;
            if (nearerDepth >= 48 && *(uint32_t *)&screen[side] != 0x80008000) {
                k2 = k ^ 4;
                packet->mode.code[0] = 0xe1000220;
                packet->mode.code[1] = 0;
                packet->mode.tag = PACKET_TAG(&packet->polygons[0], 2);
                PRIM_RGBC(&packet->polygons[0]) = PRIM_VERTEX_COLOR(&packet->polygons[0], 2) =
                    PRIM_VERTEX_COLOR(&packet->polygons[1], 1) = PRIM_VERTEX_COLOR(&packet->polygons[1], 3) =
                        0x3a000000;
                PRIM_VERTEX_COLOR(&packet->polygons[0], 1) = PRIM_RGBC(&packet->polygons[1]) = color;
                PRIM_VERTEX_COLOR(&packet->polygons[0], 3) = PRIM_VERTEX_COLOR(&packet->polygons[1], 2) = previousColor;
                PRIM_RGBC(&packet->polygons[2]) = PRIM_VERTEX_COLOR(&packet->polygons[2], 2) =
                    PRIM_VERTEX_COLOR(&packet->polygons[3], 1) = PRIM_VERTEX_COLOR(&packet->polygons[3], 3) =
                        0x3a000000;
                PRIM_VERTEX_COLOR(&packet->polygons[2], 1) = PRIM_RGBC(&packet->polygons[3]) = color;
                PRIM_VERTEX_COLOR(&packet->polygons[2], 3) = PRIM_VERTEX_COLOR(&packet->polygons[3], 2) = previousColor;
                PRIM_XY(&packet->polygons[0], 0) = *(uint32_t *)&corners[k];
                PRIM_XY(&packet->polygons[0], 2) = *(uint32_t *)&corners[k2];
                PRIM_XY(&packet->polygons[1], 1) = *(uint32_t *)&corners[k + 2];
                PRIM_XY(&packet->polygons[1], 3) = *(uint32_t *)&corners[k2 + 2];
                PRIM_XY(&packet->polygons[2], 0) = *(uint32_t *)&corners[k + 1];
                PRIM_XY(&packet->polygons[2], 2) = *(uint32_t *)&corners[k2 + 1];
                PRIM_XY(&packet->polygons[3], 1) = *(uint32_t *)&corners[k + 3];
                PRIM_XY(&packet->polygons[3], 3) = *(uint32_t *)&corners[k2 + 3];
                PRIM_XY(&packet->polygons[0], 1) = PRIM_XY(&packet->polygons[1], 0) = PRIM_XY(&packet->polygons[2], 1) =
                    PRIM_XY(&packet->polygons[3], 0) = *(uint32_t *)&screen[side];
                PRIM_XY(&packet->polygons[0], 3) = PRIM_XY(&packet->polygons[1], 2) = PRIM_XY(&packet->polygons[2], 3) =
                    PRIM_XY(&packet->polygons[3], 2) = *(uint32_t *)&screen[side ^ 1];
                HOOK_QUAD_MADE_FROM(&packet->polygons[0], &screen[side], &screen[side ^ 1]); /* frame interpolation */
                HOOK_QUAD_MADE_FROM(&packet->polygons[1], &screen[side], &screen[side ^ 1]); /* frame interpolation */
                HOOK_QUAD_MADE_FROM(&packet->polygons[2], &screen[side], &screen[side ^ 1]); /* frame interpolation */
                HOOK_QUAD_MADE_FROM(&packet->polygons[3], &screen[side], &screen[side ^ 1]); /* frame interpolation */
                packet->polygons[0].tag = PACKET_TAG(&packet->polygons[1], 8);
                packet->polygons[1].tag = PACKET_TAG(&packet->polygons[2], 8);
                packet->polygons[2].tag = PACKET_TAG(&packet->polygons[3], 8);
                orderingTable = g_orderingTable + z;
                packet->polygons[3].tag = *orderingTable | 0x8000000;
                *orderingTable = PACKET_ADDRESS(packet);
                packet++;
            }
        }
        remaining--;
        color -= 0x20202;
        previousColor -= 0x20202;
        prevZ = z;
    }
    g_nextPacket = (uint32_t *)packet;
    EndFIRibbonTrail(); /* frame interpolation */
    ORIGINAL_STACK(0x1F800368) = ORIGINAL_STACK_HALVES(z, prevZ); /* original stack */
}

/* 0x800F05CC */
void UpdateGeetzWingtipTrail(Model *self)
{
    g_geetzWingtipTrailStates[self->state](self, (GeetzWingtipTrailWork *)&self->rotation);
    if (self->spawn.wingtip->removeTrail)
        RemoveModel(self);
}

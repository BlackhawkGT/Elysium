#include "effect_functions.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "flickering_barrier.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "map_piece.h"
#include "map_render_state.h"
#include "packet_tags.h"
#include "random.h"
#include "sky_effects.h"
#include <INLINE_C.H>

/* 0x800F7968 */
void FlickeringBarrier_Init(Model *self)
{
    FlickeringBarrierData *data = FLICKERING_BARRIER_DATA(self);
    data->cornerX = (uint16_t)self->position.components.x.parts.units & 0xfe00;
    data->cornerY = self->position.components.y.parts.units - 144;
    data->cornerZ = ((uint16_t)self->position.components.z.parts.units & 0xfe00) + 256;
    self->spawnFlags |= SPAWN_LATE_UPDATE;
    SetMapPieceState(
        g_mapCells[(uint32_t)g_mapCellCountX *
                       ((short)((self->position.components.z.parts.units >> 9) + 64) - (uint32_t)g_mapCellMinZ) +
                   ((short)((self->position.components.x.parts.units >> 9) + 64) - (uint32_t)g_mapCellMinX)]
            .attribute,
        1);
    self->state = 1;
    self->step = 0;
}

/* 0x800F7EE0 */
void FlickeringBarrier_OpenAndRemove(Model *self)
{
    SetMapPieceState(
        g_mapCells[(int)g_mapCellCountX *
                       ((int)(short)((self->position.components.z.parts.units >> 9) + 64) - (int)g_mapCellMinZ) +
                   ((int)(short)((self->position.components.x.parts.units >> 9) + 64) - (int)g_mapCellMinX)]
            .attribute,
        0);
    RemoveModel(self);
}

/* 0x800EFD00 */
void FlickeringBarrier_Draw(Model *self)
{
    uint32_t side;
    uint32_t row;
    uint32_t col;
    uint32_t *packet;
    int leftJitter;
    int rightJitter;
    uint32_t brightness;
    struct {
        SVECTOR upper, lower, base;
    } edge;
    FlickeringBarrierWork *work = &g_flickeringBarrierWork;
    FlickeringBarrierData *data = FLICKERING_BARRIER_DATA(self);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    for (side = 0; side < 2; side++) {
        if (side != 0) {
            data->columnWidth = 128;
            data->width = 272;
        } else {
            data->columnWidth = -128;
            data->width = 240;
        }
        for (row = 0; row < 7; row++) {
            for (col = 0; col < 8; col++) {
                leftJitter = NEXT_RANDOM2() & 0x3f;
                if (col == 0) {
                    edge.base.x = data->cornerX + data->width;
                    edge.base.y = data->cornerY - row * 76 - 32;
                    edge.base.z = data->cornerZ;
                    rightJitter = NEXT_RANDOM2() & 0x3f;
                    work->corners[0].x = edge.upper.x = edge.base.x + data->columnWidth;
                    work->corners[0].y = edge.upper.y = edge.base.y + leftJitter;
                    work->corners[0].z = edge.upper.z = edge.base.z;
                    work->corners[1].x = edge.base.x;
                    work->corners[1].y = edge.base.y + rightJitter;
                    work->corners[1].z = edge.base.z;
                    work->corners[2].x = edge.lower.x = edge.base.x + data->columnWidth;
                    work->corners[2].y = edge.lower.y = edge.base.y + leftJitter + 32;
                    work->corners[2].z = edge.lower.z = edge.base.z;
                    gte_ldv3c(work->corners);
                    gte_rtpt();
                    work->corners[3].x = edge.base.x;
                    work->corners[3].y = edge.base.y + rightJitter + 32;
                    work->corners[3].z = edge.base.z;
                    gte_ldv0(&work->corners[3]);
                    gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
                    gte_rtps();
                    gte_stsxy(&work->screenCorners[3]);
                } else {
                    edge.base.x = data->columnWidth * (col + 1) + data->cornerX + data->width;
                    edge.base.y = data->cornerY - row * 76;
                    edge.base.z = data->cornerZ;
                    work->corners[1].x = edge.upper.x;
                    work->corners[1].y = edge.upper.y;
                    work->corners[1].z = edge.upper.z;
                    edge.upper.x = edge.base.x;
                    work->corners[0].x = edge.upper.x;
                    edge.upper.y = edge.base.y + leftJitter;
                    work->corners[0].y = edge.upper.y;
                    work->corners[0].z = edge.upper.z = edge.base.z;
                    work->corners[2].x = edge.base.x;
                    work->corners[2].y = edge.base.y + leftJitter - 32;
                    work->corners[2].z = edge.base.z;
                    gte_ldv3c(work->corners);
                    gte_rtpt();
                    work->corners[3].x = edge.lower.x;
                    work->corners[3].y = edge.lower.y;
                    work->corners[3].z = edge.lower.z;
                    edge.lower.x = work->corners[2].x;
                    edge.lower.y = work->corners[2].y;
                    edge.lower.z = work->corners[2].z;
                    gte_ldv0(&work->corners[3]);
                    gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
                    gte_rtps();
                    gte_stsxy(&work->screenCorners[3]);
                }
                gte_avsz4();
                gte_stotz(&work->depth);
                if (work->depth > g_drawDistance) {
                    return;
                }
                if (work->depth >= 1) {
                    packet = g_nextPacket;
                    g_nextPacket += GPU_PACKET_WORDS(POLY_FT4);
                    brightness = self->spawn.settings.spawnSetting;
                    GPU_PACKET_FIELD(packet, POLY_FT4, r0) =
                        ((brightness << 16) | 0x2e000000) | (brightness << 8) | brightness;
                    CopyScreenPoint(&GPU_PACKET_FIELD(packet, POLY_FT4, x0), &work->screenCorners[0]); /* frame interpolation */
                    CopyScreenPoint(&GPU_PACKET_FIELD(packet, POLY_FT4, x1), &work->screenCorners[1]); /* frame interpolation */
                    CopyScreenPoint(&GPU_PACKET_FIELD(packet, POLY_FT4, x2), &work->screenCorners[2]); /* frame interpolation */
                    CopyScreenPoint(&GPU_PACKET_FIELD(packet, POLY_FT4, x3), &work->screenCorners[3]); /* frame interpolation */
                    GPU_PACKET_FIELD(packet, POLY_FT4, u0) = 0x7dd1809f;
                    GPU_PACKET_FIELD(packet, POLY_FT4, u1) = 0x2e9f9f;
                    GPU_PACKET_FIELD(packet, POLY_FT4, u2) = 0x8080;
                    GPU_PACKET_FIELD(packet, POLY_FT4, u3) = 0x9f80;
                    GPU_PACKET_FIELD(packet, POLY_FT4, tag) = PACKET_TAG(PACKET_AT(g_orderingTable[work->depth]), 9);
                    g_orderingTable[work->depth] = PACKET_ADDRESS(packet);
                }
            }
        }
    }
}

extern ModelFunc g_flickeringBarrierStates[];

/* 0x800EFBE8 */
void UpdateFlickeringBarrier(Model *self)
{
    ENTITY_HANDLER(self, g_flickeringBarrierStates, state)(self);
}

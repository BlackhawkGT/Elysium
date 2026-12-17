#include "colors.h"
#include "electric_ball.h"
#include "fading_flicker_burst.h"
#include "flicker_sprite.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "random.h"
#include "struct_copies.h"

/* 0x800F9444 */
void DrawFadingFlickerBurst(Unit *self)
{
    ElectricBallScreenPoint screenPoint;
    short depth;
    int size;
    short k;
    uint32_t *head;
    uint32_t *packet;
    uint32_t innerLength;
    uint32_t outerLength;
    uint32_t length;
    uint32_t outerDistance;
    uint32_t innerDistance;
    FadingFlickerBurstWork *data = (FadingFlickerBurstWork *)&self->data;

    data->size -= data->decay;
    if (data->size <= 0) {
        data->size = 0;
        ENTITY_START_STATE(self, 2);
        return;
    }
    AddFlickerSprite(self);
    TransformPlayerRenderVector(&self->position.x, &screenPoint.x);
    size = ProjectRenderVector(&self->position.x, 512, &depth);
    if (size != 0 && depth >= 48 && *(uint32_t *)&screenPoint != 0x80008000) {
        head = g_orderingTable + depth;
        k = 0;
        packet = g_nextPacket;
        do {
            NEXT_RANDOM2();
            innerLength = g_randomSeed & 0x1ff;
            outerLength = (g_randomSeed >> 9 & 0x7ff) + 512;
            g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed >> 20, 512);
            length = (uint32_t)(size * data->size) >> 9;
            GPU_PACKET_FIELD(packet, LINE_G2, tag) = 0x4000000;
            GPU_PACKET_FIELD(packet, LINE_G2, r0) = 0x52000000;
            GPU_PACKET_FIELD(packet, LINE_G2, r1) = COLOR_NEUTRAL;
            outerDistance = length * outerLength >> 10;
            innerDistance = length * innerLength >> 10;
            setXY2((LINE_G2 *)packet, ((int)(outerDistance * g_workPoint.parts.x) >> 9) + screenPoint.x,
                   ((int)(outerDistance * g_workPoint.parts.z) >> 9) + screenPoint.y,
                   ((int)(innerDistance * g_workPoint.parts.x) >> 9) + screenPoint.x,
                   ((int)(innerDistance * g_workPoint.parts.z) >> 9) + screenPoint.y);
            addPrims(head, packet, packet);
            HookCornersMadeFrom(packet, 3, &screenPoint); /* frame interpolation */
            packet += GPU_PACKET_WORDS(LINE_G2);
        } while (++k < 16);
        setDrawTPage(packet, 0, 1, 0x20);
        addPrims(head, packet, packet);
        g_nextPacket = packet + GPU_PACKET_WORDS(DR_TPAGE);
    }
}

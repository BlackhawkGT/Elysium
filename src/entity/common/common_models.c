#include "common_model_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "sky_effects.h"
#include <INLINE_C.H>

/* 0x800D5400 */
void DrawHitSparks(Model *self, uint8_t *rays)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    uint32_t brightness;
    LongVector rotated;
    PaddedShortVector start, end;
    EntityRotation ray;
    uint16_t screen[2];
    short depth;
    short leadAngle;
    uint32_t *ot;
    uint32_t *packet;
    int i;
    int x;
    start.x = self->position.components.x.parts.units;
    start.y = self->position.components.y.parts.units;
    start.z = self->position.components.z.parts.units;
    if (TransformPlayerRenderVector(&start.x, screen) < 0) {
        return;
    }
    gte_ldv2(&start);
    brightness = (g_hitSparksVariants[self->variant].brightness * (self->phase << 4)) >> 8;
    if (brightness > 0xff) {
        brightness = 0xff;
    }
    leadAngle = g_hitSparksVariants[self->variant].leadAngle;
    packet = g_nextPacket;
    ray.roll = 0;
    BeginFIHitSparks(self, brightness); /* frame interpolation */
    for (i = 0; i < self->step; i++) {
        x = (rays[i] - 192) & 0xff;
        if ((x < 0 ? -x : x) > 2) {
            if (((rays[i] + 64) & 0xff) <= 128) {
                rays[i] -= 2;
            } else {
                rays[i] += 2;
            }
        } else {
            rays[i] = 192;
        }
        ray.pitch = rays[i] << 4;
        ray.heading = rays[i + 32] << 4;
        rotated = RotateVectorYXZ(&ray, 0, 0, (self->subPhase - self->phase + 1) * rays[i + 64] * 16 + leadAngle);
        start.x = (rotated.x >> 16) + self->position.components.x.parts.units;
        start.y = self->position.components.y.parts.units + (rotated.y >> 16);
        start.z = self->position.components.z.parts.units + (rotated.z >> 16);
        rotated = RotateVectorYXZ(&ray, 0, 0, (self->subPhase - self->phase + 1) * rays[i + 64] * 16);
        end.x = (rotated.x >> 16) + self->position.components.x.parts.units;
        end.y = (rotated.y >> 16) + self->position.components.y.parts.units;
        end.z = self->position.components.z.parts.units + (rotated.z >> 16);
        AddFIHitSparkRay(&start, &end); /* frame interpolation */
        {
            uint32_t green = brightness << 8;
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3(&start, &end, &end);
            packet[3] = green | 0x52000000 | brightness;
            packet[5] = brightness;
            gte_rtpt_b();
            packet[1] = 0xe1000220;
            packet[0] = PACKET_TAG(packet + 2, 1);
            gte_stsxy01(packet + 4, packet + 6);
            gte_stszotz(&depth);
            if (depth <= g_pointDrawDistance && depth >= 48) {
                ot = &g_orderingTable[depth];
                packet[2] = *ot | 0x4000000;
                *ot = PACKET_ADDRESS(packet);
                packet += 7;
            }
        }
    }
    g_nextPacket = packet;
    EndFIHitSparks(); /* frame interpolation */
}

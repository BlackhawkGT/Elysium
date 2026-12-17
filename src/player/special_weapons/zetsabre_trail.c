#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "packet_tags.h"
#include <INLINE_C.H>

/* The Zet Saber's swing trail, with the last eight hilt positions and blade angles, newest at head. */
typedef struct ZetsabreTrail {
    uint16_t length;
    uint16_t _02;
    uint16_t size;
    uint16_t head;
    PaddedShortVector points[8];
    uint16_t pitch[8];
    uint16_t yaw[8];
} ZetsabreTrail;

typedef union ZetsabreScreenPoint {
    uint32_t xy;
    PaddedShortVector point;
} ZetsabreScreenPoint;

extern uint32_t g_zetsabreBeamColors[16];

/* Gouraud-shaded quad, semi-transparent. */
#define BEAM_QUAD 0x3A000000

#define COLOR_RED(color) ((color) & 0xff)
#define COLOR_GREEN(color) (((color) >> 8) & 0xff)
#define COLOR_BLUE(color) (((color) >> 16) & 0xff)

/* One channel of two colors mixed by weight (the weights add up to 4), then scaled by a 0-255 brightness. */
#define MIX_CHANNEL(start, end, startWeight, endWeight, brightness) \
    ((((start) * (startWeight) + (end) * (endWeight)) * (brightness) >> 10) & 0xff)

/* 0x8010A7B0 */
void DrawZetsabreBeam(void *beam, ZetsabreTrail *trail)
{
    LongVector direction;
    LongVector nextDirection;
    PaddedShortVector position;
    PaddedShortVector olderPosition;
    PaddedShortVector edge;
    PaddedShortVector nextEdge;
    ZetsabreScreenPoint screenPoint;
    ZetsabreScreenPoint nextScreenPoint;
    EntityRotation baseAngles;
    int16_t angleDelta[4];
    EntityRotation interpolatedAngles;
    int16_t depth = 0; /* original stack */
    int averageDepth;
    int segment;
    uint32_t trailIndex;
    uint32_t olderIndex;
    uint32_t startColor;
    uint32_t endColor;
    uint32_t *orderingLink;
    uint32_t color;
    int halfWidth;
    int step;
    int advance;
    int band;
    uint32_t brightness;
    uint32_t nextBrightness;
    uint32_t *packet;
    int colorPhase;
    uint32_t fade;
    uint32_t nextFade;

    BeginFIBladeArmBeam(beam, trail->length, trail->size, trail->head, &trail->points[0].x, trail->pitch, trail->yaw); /* frame interpolation */
    packet = g_nextPacket;
    baseAngles.pitch = trail->pitch[trail->head];
    baseAngles.heading = trail->yaw[trail->head];
    baseAngles.roll = 0;
    direction = RotateVectorYXZ(&baseAngles, 0, 0, -trail->length);
    position = trail->points[trail->head];
    TransformPlayerRenderVector(&position.x, &screenPoint);
    halfWidth = ProjectRenderVector(&position.x, (trail->size + 1) * 4, &depth);
    /* The blade in two lengths, each a draw mode and four quads that shade from the center line out to black corners.
       The tip has no width. */
    for (segment = 0; segment < 2; segment++) {
        packet[1] = GPU_DRAW_MODE(0x20, 1, 0);
        packet[2] = 0;
        packet[0] = PACKET_TAG(packet + 3, 2);
        /* step holds the color cycle position here. */
        step = segment - g_frameCounter;
        packet[19] = BEAM_QUAD;
        packet[15] = BEAM_QUAD;
        packet[8] = BEAM_QUAD;
        packet[4] = BEAM_QUAD;
        color = g_zetsabreBeamColors[step & 0xf] | BEAM_QUAD;
        packet[13] = color;
        packet[6] = color;
        color = g_zetsabreBeamColors[(step + 1) & 0xf];
        packet[37] = BEAM_QUAD;
        packet[17] = color;
        packet[10] = color;
        packet[33] = BEAM_QUAD;
        packet[26] = BEAM_QUAD;
        packet[22] = BEAM_QUAD;
        color = g_zetsabreBeamColors[step & 0xf] | BEAM_QUAD;
        packet[31] = color;
        packet[24] = color;
        color = g_zetsabreBeamColors[(step + 1) & 0xf];
        packet[35] = color;
        packet[28] = color;
        (CopyScreenPoint(&packet[7], &screenPoint.xy), CopyScreenPoint(&packet[14], &screenPoint.xy), CopyScreenPoint(&packet[25], &screenPoint.xy), CopyScreenPoint(&packet[32], &screenPoint.xy)); /* frame interpolation */
        packet[5] = (uint16_t)(screenPoint.point.x - halfWidth) | ((screenPoint.point.y - halfWidth) << 16);
        packet[16] = (uint16_t)(screenPoint.point.x + halfWidth) | ((screenPoint.point.y + halfWidth) << 16);
        packet[23] = (uint16_t)(screenPoint.point.x + halfWidth) | ((screenPoint.point.y - halfWidth) << 16);
        packet[34] = (uint16_t)(screenPoint.point.x - halfWidth) | ((screenPoint.point.y + halfWidth) << 16);
        position.x += direction.x >> 16;
        position.y += direction.y >> 16;
        position.z += direction.z >> 16;
        TransformPlayerRenderVector(&position.x, &screenPoint);
        if (segment == 1) {
            halfWidth = 0;
        } else {
            halfWidth = ProjectRenderVector(&position.x, (trail->size + 1) * 4, &depth);
        }
        (CopyScreenPoint(&packet[11], &screenPoint.xy), CopyScreenPoint(&packet[18], &screenPoint.xy), CopyScreenPoint(&packet[29], &screenPoint.xy), CopyScreenPoint(&packet[36], &screenPoint.xy)); /* frame interpolation */
        packet[9] = (uint16_t)(screenPoint.point.x - halfWidth) | ((screenPoint.point.y - halfWidth) << 16);
        packet[20] = (uint16_t)(screenPoint.point.x + halfWidth) | ((screenPoint.point.y + halfWidth) << 16);
        packet[27] = (uint16_t)(screenPoint.point.x + halfWidth) | ((screenPoint.point.y - halfWidth) << 16);
        packet[38] = (uint16_t)(screenPoint.point.x - halfWidth) | ((screenPoint.point.y + halfWidth) << 16);
        packet[3] = PACKET_TAG(packet + 12, 8);
        packet[12] = PACKET_TAG(packet + 21, 8);
        packet[21] = PACKET_TAG(packet + 30, 8);
        HOOK_QUAD_MADE_FROM(packet + 3, &packet[7], &packet[11]); /* frame interpolation */
        HOOK_QUAD_MADE_FROM(packet + 12, &packet[14], &packet[18]); /* frame interpolation */
        HOOK_QUAD_MADE_FROM(packet + 21, &packet[25], &packet[29]); /* frame interpolation */
        HOOK_QUAD_MADE_FROM(packet + 30, &packet[32], &packet[36]); /* frame interpolation */
        if (depth < 1) {
            depth = 1;
        }
        orderingLink = &g_orderingTable[depth];
        packet[30] = *orderingLink | 0x8000000;
        *orderingLink = PACKET_LINK(packet);
        packet += 39;
    }
    /* The trail is drawn as seven segments between older blade positions, newest first, each cut into four steps of
       three bands along the blade. Older steps are darker. */
    baseAngles.roll = 0;
    angleDelta[2] = 0;
    interpolatedAngles.roll = 0; /* original stack */
    for (segment = 8; segment >= 2; segment--) {
        trailIndex = (segment + trail->head) & 7;
        baseAngles.pitch = trail->pitch[trailIndex];
        baseAngles.heading = trail->yaw[trailIndex];
        olderIndex = (trailIndex - 1) & 7;
        /* The angle differences wrap at 4096, so they are sign-extended from 12 bits. */
        angleDelta[0] = (trail->pitch[olderIndex] - baseAngles.pitch) << 4;
        angleDelta[1] = (trail->yaw[olderIndex] - baseAngles.heading) << 4;
        angleDelta[0] >>= 4;
        angleDelta[1] >>= 4;
        colorPhase = -segment - g_frameCounter;
        endColor = g_zetsabreBeamColors[(colorPhase + 9) & 0xf];
        startColor = g_zetsabreBeamColors[(colorPhase + 8) & 0xf];
        for (step = 0; step < 4; step++) {
            interpolatedAngles.pitch = baseAngles.pitch + (angleDelta[0] * step >> 2);
            interpolatedAngles.heading = baseAngles.heading + (angleDelta[1] * step >> 2);
            direction = RotateVectorYXZ(&interpolatedAngles, 0, 0, -trail->length);
            interpolatedAngles.pitch = baseAngles.pitch + (angleDelta[0] * (step + 1) >> 2);
            interpolatedAngles.heading = baseAngles.heading + (angleDelta[1] * (step + 1) >> 2);
            nextDirection = RotateVectorYXZ(&interpolatedAngles, 0, 0, -trail->length);
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            position = trail->points[trailIndex];
            olderPosition = trail->points[olderIndex];
            edge.x = position.x + ((olderPosition.x - position.x) * step >> 2);
            edge.y = position.y + ((olderPosition.y - position.y) * step >> 2);
            edge.z = position.z + ((olderPosition.z - position.z) * step >> 2);
            gte_ldv0(&edge);
            gte_rtps();
            nextEdge.x = position.x + ((olderPosition.x - position.x) * (step + 1) >> 2);
            nextEdge.y = position.y + ((olderPosition.y - position.y) * (step + 1) >> 2);
            nextEdge.z = position.z + ((olderPosition.z - position.z) * (step + 1) >> 2);
            gte_stsxy(&screenPoint);
            gte_ldv0(&nextEdge);
            gte_rtps();
            fade = 128 - (8 - segment) * 16 - step * 4;
            nextFade = 128 - (8 - segment) * 16 - (step + 1) * 4;
            gte_stsxy(&nextScreenPoint);
            for (band = 0; band < 3; band++) {
                brightness = fade * (band * 7) >> 4;
                if (brightness > 0xff) {
                    brightness = 0xff;
                }
                nextBrightness = nextFade * (band * 7) >> 4;
                if (nextBrightness > 0xff) {
                    nextBrightness = 0xff;
                }
                packet[4] =
                    BEAM_QUAD |
                    MIX_CHANNEL(COLOR_BLUE(startColor), COLOR_BLUE(endColor), 4 - step, step, brightness) << 16 |
                    MIX_CHANNEL(COLOR_GREEN(startColor), COLOR_GREEN(endColor), 4 - step, step, brightness) << 8 |
                    MIX_CHANNEL(COLOR_RED(startColor), COLOR_RED(endColor), 4 - step, step, brightness);
                packet[6] =
                    MIX_CHANNEL(COLOR_BLUE(startColor), COLOR_BLUE(endColor), 3 - step, step + 1, nextBrightness)
                        << 16 |
                    MIX_CHANNEL(COLOR_GREEN(startColor), COLOR_GREEN(endColor), 3 - step, step + 1, nextBrightness)
                        << 8 |
                    MIX_CHANNEL(COLOR_RED(startColor), COLOR_RED(endColor), 3 - step, step + 1, nextBrightness);
                brightness = fade * ((band + 1) * 7) >> 4;
                if (brightness > 0xff) {
                    brightness = 0xff;
                }
                nextBrightness = nextFade * ((band + 1) * 7) >> 4;
                if (nextBrightness > 0xff) {
                    nextBrightness = 0xff;
                }
                /* The last band ends in black. */
                if (band != 2) {
                    packet[8] =
                        MIX_CHANNEL(COLOR_BLUE(startColor), COLOR_BLUE(endColor), 4 - step, step, brightness) << 16 |
                        MIX_CHANNEL(COLOR_GREEN(startColor), COLOR_GREEN(endColor), 4 - step, step, brightness) << 8 |
                        MIX_CHANNEL(COLOR_RED(startColor), COLOR_RED(endColor), 4 - step, step, brightness);
                    packet[10] =
                        MIX_CHANNEL(COLOR_BLUE(startColor), COLOR_BLUE(endColor), 3 - step, step + 1, nextBrightness)
                            << 16 |
                        MIX_CHANNEL(COLOR_GREEN(startColor), COLOR_GREEN(endColor), 3 - step, step + 1, nextBrightness)
                            << 8 |
                        MIX_CHANNEL(COLOR_RED(startColor), COLOR_RED(endColor), 3 - step, step + 1, nextBrightness);
                } else {
                    packet[8] = 0;
                    packet[10] = 0;
                }
                advance = (band & 1) + 1;
                edge.x += direction.x * advance >> 17;
                edge.y += direction.y * advance >> 17;
                edge.z += direction.z * advance >> 17;
                gte_ldv0(&edge);
                gte_rtps();
                CopyScreenPoint(&packet[5], &screenPoint.xy); /* frame interpolation */
                CopyScreenPoint(&packet[7], &nextScreenPoint.xy); /* frame interpolation */
                gte_stsxy(&screenPoint);
                nextEdge.x += nextDirection.x * advance >> 17;
                nextEdge.y += nextDirection.y * advance >> 17;
                nextEdge.z += nextDirection.z * advance >> 17;
                gte_ldv0(&nextEdge);
                gte_rtps();
                packet[1] = GPU_DRAW_MODE(0x20, 1, 0);
                packet[2] = 0;
                packet[0] = PACKET_TAG(packet + 3, 2);
                gte_stsxy(&nextScreenPoint);
                CopyScreenPoint(&packet[9], &screenPoint.xy); /* frame interpolation */
                CopyScreenPoint(&packet[11], &nextScreenPoint.xy); /* frame interpolation */
                gte_stszotz(&averageDepth);
                if (averageDepth < 1) {
                    averageDepth = 1;
                }
                orderingLink = &g_orderingTable[averageDepth];
                packet[3] = *orderingLink | 0x8000000;
                *orderingLink = PACKET_LINK(packet);
                packet += 12;
            }
        }
    }
    g_nextPacket = packet;
    EndFIBladeArmBeam(); /* frame interpolation */
}

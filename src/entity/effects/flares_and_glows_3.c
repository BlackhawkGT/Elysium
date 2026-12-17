#include "ps1_libgte.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "object_effect_records.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "traveling_pulse_glow.h"
#include "world_functions.h"
#include "effect_sprite.h"
#include "angles.h"
#include "animation_playback.h"
#include "flat_triangle_drawing.h"
#include "libgte.h"

void UpdateTravelingPulseGlow(Unit *self);

/* 0x800EECAC */
void StartAtRandomPosition(Unit *self)
{
    uint32_t roll;
    uint32_t seed;
    g_travelingPulseGlowData = TRAVELING_PULSE_GLOW_DATA(self);
    ZeroWordRange(g_travelingPulseGlowData, &self->data.words[3]);
    self->flags &= ~ENTITY_VISIBLE;
    seed = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = seed;
    g_travelingPulseGlowData->distance = (((uint16_t)seed & 0x1f) + 768) * 16;
    roll = seed >> 5;
    TRAVELING_GLOW_STOP_DISTANCE(self) = (short)((roll & 0x1f) << 4) + 836;
    self->state = 1;
    UpdateTravelingPulseGlow(self);
}

/* 0x800EFDD8 */
void DrawAnimatedQuadFrame(Unit *self)
{
    EffectSprite *packet;
    uint8_t frameLeft;
    uint8_t frameRight;
    frameLeft = self->spawn.settings.spawnSetting << 5;
    frameRight = (self->spawn.settings.spawnSetting + 1) << 5;
    g_workPoint.parts.x = self->position.x << g_mapScaleShift;
    g_workPoint.parts.y = self->position.y << g_mapScaleShift;
    g_workPoint.parts.z = self->position.z << g_mapScaleShift;
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2e808080;
    packet->xy = (uint16_t)g_workPoint.parts.x | (g_workPoint.parts.y << 16);
    packet->z = g_workPoint.parts.z;
    packet->uv0Clut = frameLeft | 0x3c48e000;
    packet->uv1Tpage = frameRight | 0x28e000;
    packet->uv2 = frameLeft | 0xff00;
    packet->uv3 = frameRight | 0xff00;
    packet->sizeAngle = self->extra.size;
    packet->x3y3 = 0;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
    if (--*(signed char *)&self->spawn.settings.spawnSetting2 == 0) {
        self->spawn.settings.spawnSetting2 = 2;
        if (++*(signed char *)&self->spawn.settings.spawnSetting == 5) {
            ENTITY_START_STATE(self, 2);
        }
    }
}

/* The glow's position after the rotation, kept in fast memory. */
#define glowPoint (*(SVECTOR *)FAST_MEMORY(0x1F800128))

/* 0x800EC6B8 */
void UpdateTravelingPulseGlow(Unit *self)
{
    uint32_t brightness;
    int angle;
    uint32_t *packet;

    g_travelingPulseGlowData = TRAVELING_PULSE_GLOW_DATA(self);
    if (TRAVELING_PULSE_GLOW_DATA(self)->distance > TRAVELING_GLOW_STOP_DISTANCE(self)) {
        TRAVELING_PULSE_GLOW_DATA(self)->distance -= 836;
    } else {
        ENTITY_START_STATE(self, 2);
        return;
    }
    g_travelingPulseGlowData->pulsePhase++;
    g_workPoint.point.x = (signed char)self->spawn.settings.spawnSetting << 4;
    g_workPoint.point.y = (signed char)self->spawn.settings.spawnSetting2 << 4;
    g_workPoint.point.z = 0;
    RotMatrixYXZ_gte(&g_workPoint.point, &g_modelViewMatrix);
    g_workVector.x = 256;
    g_workVector.y = 256;
    g_workVector.z = 256;
    ScaleMatrix(&g_modelViewMatrix, &g_workVector);
    g_workPoint.point.x = 0;
    g_workPoint.point.y = 0;
    g_workPoint.point.z = -g_travelingPulseGlowData->distance;
    ApplyMatrixSV(&g_modelViewMatrix, &g_workPoint.point, &glowPoint);
    glowPoint.x += self->position.x;
    glowPoint.y += self->position.y;
    glowPoint.z += self->position.z;
    glowPoint.x <<= g_mapScaleShift;
    glowPoint.y <<= g_mapScaleShift;
    glowPoint.z <<= g_mapScaleShift;
    angle = (g_travelingPulseGlowData->pulsePhase << 8) & ANGLE_MASK;
    brightness = ((rcossin_tbl[angle * 2] >> 7) + 64) & 0xff;
    packet = g_nextEffectPacket;
    packet[3] = 0x22000000;
    packet[2] = *(uint32_t *)&glowPoint;
    packet[4] = *(uint16_t *)&glowPoint.z | 0x20000;
    packet[1] = ((brightness * 2) & 0xff) | 0xf0000000 | brightness << 8 | brightness << 16;
    packet[5] = (uint16_t)(signed char)self->spawn.settings.spawnSetting3 << 17;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}

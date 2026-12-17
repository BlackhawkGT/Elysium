#include "scalar_types.h"
#include "entity.h"
#include "game_macros.h"
#include "effect_light.h"
#include "scene_packed_projection.h"
#include "attached_glow_states.h"
#include "game_globals.h"
#include "main_draw_commands.h"
#include "packet_tags.h"
#include "player.h"
#include "camera.h"
#include "angles.h"
#include "snowstorm_overlay.h"

/* 0x800F4198 */
void DrawAttachedGlowPair(Unit *self)
{
    ScenePackedCoordinates position;
    EffectLight *packet;
    int glowColor;
    int outerGlowColor;
    position = GetAttachedEntityPosition(self);
    packet = (EffectLight *)g_nextEffectPacket;
    glowColor = g_unitGlowColors[7 - self->subPhase] * ATTACHED_GLOW_DATA(self)->brightness << 1;
    outerGlowColor = glowColor << 1;
    packet->color = glowColor | 0xf0000000;
    packet->outerColor = outerGlowColor | 0x42000000;
    *(uint32_t *)&packet->x = (uint16_t)position.x | position.y << 16;
    *(uint32_t *)&packet->z = (uint16_t)position.z | 0x30000;
    *(uint32_t *)&packet->innerSize = self->phase;
    packet->arcShape = 0x4000;
    packet++;
    glowColor = g_unitGlowColors[self->subPhase] * ATTACHED_GLOW_DATA(self)->brightness << 2;
    outerGlowColor = glowColor << 1;
    packet->color = glowColor | 0xf0000000;
    packet->outerColor = outerGlowColor | 0x22000000;
    *(uint32_t *)&packet->x = (uint16_t)position.x | position.y << 16;
    *(uint32_t *)&packet->z = (uint16_t)position.z | 0x30000;
    *(uint32_t *)&packet->innerSize = self->phase;
    packet->arcShape = 0x4000;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
}

typedef struct SnowstormOverlayData {
    SnowstormOverlayWave *wave;
} SnowstormOverlayData;

#define TS(a) rcossin_tbl[((a) & ANGLE_MASK) * 2]

/* 0x800F3810 */
void UpdateSnowstormOverlay(Unit *self)
{
    SnowstormOverlayData *data = (SnowstormOverlayData *)&self->data;
    int x, y;
    int u0, u1, v0, v1;
    int i, j;
    int shade;
    int cellX, cellY;
    int textureU, textureV;
    uint32_t *packet;
    uint32_t *entry;

    if (self->state == 0) {
        data->wave = &g_snowstormOverlayWaves[(self->variant >> 4) & 7];
        if (!(self->variant & 0x80)) {
            self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        }
        self->state++;
    }
    if (self->variant & 1) {
        self->position.x -= data->wave->xSpeed;
        x = (self->position.x >> 4) + g_cameraState.rotation.angles.yaw;
        u0 = 0x1f;
        u1 = 0;
    } else {
        self->position.x += data->wave->xSpeed;
        u0 = 0;
        x = (self->position.x >> 4) + g_cameraState.rotation.angles.yaw;
        u1 = 0x1f;
    }
    if (self->variant & 2) {
        v0 = 0x1f;
        v1 = 0;
        self->position.z -= data->wave->zSpeed;
        y = (self->position.z >> 4) + g_cameraState.rotation.angles.pitch;
    } else {
        v0 = 0;
        self->position.z += data->wave->zSpeed;
        y = (self->position.z >> 4) + g_cameraState.rotation.angles.pitch;
        v1 = 0x1f;
    }
    if (!(self->flags & ENTITY_VISIBLE)) {
        return;
    }
    if (g_screenWipeActive != 0) {
        return;
    }
    BeginFISnowstorm(self, x, y, data->wave->shadeAmplitude, data->wave->baseShade, self->variant, (uint16_t)self->spawn.values.spawnValue); /* frame interpolation */
    packet = g_nextPacket;
    for (j = 0; j < 9; j++) {
        for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
            shade = ((TS((x + i * 32) + (y + j * 32)) * data->wave->shadeAmplitude) >> 12) + data->wave->baseShade;
            packet[1] = shade | 0x3e000000 | (shade << 8) | (shade << 16);
            shade =
                ((TS((x + (i + 1) * 32) + (y + j * 32)) * data->wave->shadeAmplitude) >> 12) + data->wave->baseShade;
            packet[4] = shade | (shade << 8) | (shade << 16);
            shade =
                ((TS((x + i * 32) + (y + (j + 1) * 32)) * data->wave->shadeAmplitude) >> 12) + data->wave->baseShade;
            packet[7] = shade | (shade << 8) | (shade << 16);
            shade = ((TS((x + (i + 1) * 32) + (y + (j + 1) * 32)) * data->wave->shadeAmplitude) >> 12) +
                    data->wave->baseShade;
            cellX = -(x & 0x1f) + i * 32;
            cellY = -(y & 0x1f) + j * 32;
            packet[2] = (cellX & 0xffff) | (cellY << 16);
            packet[5] = ((cellX + 32) & 0xffff) | (cellY << 16);
            packet[8] = (cellX & 0xffff) | ((cellY + 32) << 16);
            packet[11] = ((cellX + 32) & 0xffff) | ((cellY + 32) << 16);
            packet[10] = shade | (shade << 8) | (shade << 16);
            if (self->variant & 1) {
                textureU = ~(x + i * 32) & 0x60;
            } else {
                textureU = (x + i * 32) & 0x60;
            }
            if (self->variant & 2) {
                textureV = -((y + j * 32) & 0x60) + 0xe0;
            } else {
                textureV = ((y + j * 32) & 0x60) + 0x80;
            }
            packet[3] = ((textureV + v0) << 8) | 0x7c920000 | (textureU + u0);
            packet[6] = ((textureV + v0) << 8) | 0x2e0000 | (textureU + u1);
            packet[9] = ((textureV + v1) << 8) | (textureU + u0);
            packet[12] = ((textureV + v1) << 8) | (textureU + u1);
            entry = &g_orderingTable[(uint16_t)self->spawn.values.spawnValue];
            packet[0] = *entry | 0xc000000;
            *entry = PACKET_ADDRESS(packet);
            packet += 13;
        }
    }
    g_nextPacket = packet;
    EndFISnowstorm(); /* frame interpolation */
}

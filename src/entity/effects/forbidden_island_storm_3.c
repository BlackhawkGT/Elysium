#include "camera.h"
#include "draw_env.h"
#include "entity.h"
#include "forbidden_island_storm_states.h"
#include "game_functions.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "struct_copies.h"
#include <INLINE_C.H>
#include "game_macros.h"
#include "libgte.h"
#include "sky_effects.h"

/* 0x800EA188 */
void ForbiddenIslandStorm_DrawBackdropWithTwoStrips(Model *self, EntityMatrix *scrolls)
{
    short depth;
    PaddedShortVector position;
    uint16_t clut;
    uint32_t *orderingTable;
    uint32_t *packet;
    short i;
    short x;
    short stripX;
    short y;
    short scroll;
    short scrollStep;

    depth = 0;
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
               ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx >> 4) & 0x3f);
    } else {
        clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy2 << 6) |
               ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx2 >> 4) & 0x3f);
    }
    orderingTable = &g_currentDrawBuffer->orderingTable[6];
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    i = 0;
    packet += 2;
    for (y = 64; y >= 0; y -= 16) {
        for (x = -((g_screenExtraWidth + 15) & ~15); x < 0x140 + g_screenExtraWidth; x += 16) { /* widescreen */
            packet[0] = PACKET_TAG(packet + 4, 3);
            packet[1] = 0x7c808080;
            packet[2] = (y << 16) | (uint16_t)x;
            packet[3] = (clut << 16) | 0xe000 | g_forbiddenIslandStormTwoStripBackdropRows[i];
            packet += 4;
        }
        i++;
    }
    scrollStep = (g_cameraState.previousRotation.angles.yaw - g_cameraState.rotation.angles.yaw) * 8 + 1;
    scrolls->rotation[0][1] += scrollStep;
    if (scrolls->rotation[0][1] >= 4096) {
        scrolls->rotation[0][1] = 0;
    }
    scroll = scrolls->rotation[0][1] >> 4;
    BeginFIStormBand(&scrolls->rotation[0][1], self, scroll, 1, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
        stripX = (i << 5) + (scroll & 0x1f) - 32;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = 0x64808080;
        packet[2] = (uint16_t)stripX | 0x500000;
        packet[3] = (clut << 16) | (((uint8_t)(i - (scroll >> 5)) << 5) & 0xe0);
        packet[4] = 0xa00020;
        packet += 5;
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    ProjectRenderVector(&position.x, 0, &depth);
    orderingTable = g_orderingTable + depth;
    packet = g_nextPacket;
    scrollStep = 1 - (g_cameraState.previousRotation.angles.yaw - g_cameraState.rotation.angles.yaw) * 2;
    scrolls->rotation[0][2] += scrollStep;
    if (scrolls->rotation[0][2] >= 1024) {
        scrolls->rotation[0][2] = 0;
    }
    scroll = scrolls->rotation[0][2] >> 2;
    BeginFIStormBand(&scrolls->rotation[0][2], self, scroll, 0, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
        stripX = (i << 5) - (scroll & 0x1f);
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = 0x64808080;
        packet[2] = (uint16_t)stripX | 0xb00000;
        packet[3] = (clut << 16) | 0xa000 | (((uint8_t)(i + (scroll >> 5)) << 5) & 0xe0);
        packet[4] = 0x400020;
        packet += 5;
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800EAD08 */
void ForbiddenIslandStorm_DrawTallBackdropWithStrip(Model *self, EntityMatrix *scrolls)
{
    uint16_t clut;
    uint32_t *orderingTable;
    uint32_t *packet;
    short i;
    short x;
    short stripX;
    short y;
    short scroll;
    int scrollStep;

    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
               ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx >> 4) & 0x3f);
    } else {
        clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy2 << 6) |
               ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx2 >> 4) & 0x3f);
    }
    orderingTable = &g_currentDrawBuffer->orderingTable[6];
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    i = 0;
    for (y = 144; y >= 0; y -= 16) {
        for (x = -((g_screenExtraWidth + 15) & ~15); x < 0x140 + g_screenExtraWidth; x += 16) { /* widescreen */
            packet[0] = PACKET_TAG(packet + 4, 3);
            packet[1] = 0x7c808080;
            packet[2] = (y << 16) | (uint16_t)x;
            packet[3] = (clut << 16) | 0xe000 | g_forbiddenIslandStormTallBackdropRows[i];
            packet += 4;
        }
        i++;
    }
    scrollStep = (g_cameraState.previousRotation.angles.yaw - g_cameraState.rotation.angles.yaw) * 8 + 1;
    scrolls->rotation[0][1] += scrollStep;
    if (scrolls->rotation[0][1] >= 4096) {
        scrolls->rotation[0][1] = 0;
    }
    scroll = scrolls->rotation[0][1] >> 4;
    BeginFIStormBand(&scrolls->rotation[0][1], self, scroll, 1, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
        stripX = (i << 5) + (scroll & 0x1f) - 32;
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet[1] = 0x64808080;
        packet[2] = (uint16_t)stripX | 0xa00000;
        packet[3] = (clut << 16) | (((uint8_t)(i - (scroll >> 5)) << 5) & 0xe0);
        packet[4] = 0x500020;
        packet += 5;
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800EB05C */
void ForbiddenIslandStorm_DrawGreenQuad(void)
{
    uint32_t screenXY[4];
    VECTOR viewPosition;
    SVECTOR point;
    int depth;
    int i;
    uint32_t *packet;
    uint32_t *slot;

    depth = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    for (i = 0; i < 4; i++) {
        point.x = g_forbiddenIslandStormQuadCorners[i][0] << g_mapScaleShift;
        point.y = g_forbiddenIslandStormQuadCorners[i][1] << g_mapScaleShift;
        point.z = g_forbiddenIslandStormQuadCorners[i][2] << g_mapScaleShift;
        gte_ldv0(&point);
        gte_rt();
        gte_stlvnl(&viewPosition);
        depth += viewPosition.z;
        gte_rtps_b();
        gte_stsxy(&screenXY[i]);
    }
    depth >>= 4;
    if (depth >= 0) {
        packet = g_nextPacket;
        slot = &g_orderingTable[depth];
        packet[0] = PACKET_TAG(packet + 2, 1);
        packet[1] = 0xe1000200;
        packet += 2;
        packet[0] = PACKET_TAG(packet + 6, 5);
        packet[1] = 0x2ac0f0c0;
        CopyScreenPoint(&packet[2], &screenXY[0]); /* frame interpolation */
        CopyScreenPoint(&packet[3], &screenXY[1]); /* frame interpolation */
        CopyScreenPoint(&packet[4], &screenXY[2]); /* frame interpolation */
        CopyScreenPoint(&packet[5], &screenXY[3]); /* frame interpolation */
        packet += 6;
        *(packet - 6) = *slot | 0x5000000;
        *slot = PACKET_ADDRESS(g_nextPacket);
        g_nextPacket = packet;
    }
}

/* 0x800EA6BC */
void ForbiddenIslandStorm_DrawDriftingBackdrop(Model *self, EntityMatrix *scrolls)
{
    short depth;
    PaddedShortVector position;
    uint16_t clut;
    uint32_t *orderingTable;
    uint32_t *packet;
    short i;
    short x;
    short stripX;
    uint16_t textureU;
    short y;
    short scroll;

    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    depth = 0;
    position.z = self->position.components.z.parts.units;
    ProjectRenderVector(&position.x, 0, &depth);
    orderingTable = &g_currentDrawBuffer->orderingTable[6];
    packet = g_nextPacket;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].cy << 6) |
           ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting3].cx >> 4) & 0x3f);
    i = 0;
    for (y = 144; y > 80; y -= 16) {
        for (x = -((g_screenExtraWidth + 15) & ~15); x < 0x140 + g_screenExtraWidth; x += 16) { /* widescreen */
            packet[0] = PACKET_TAG(packet + 4, 3);
            packet[1] = 0x7c808080;
            packet[2] = (y << 16) | (uint16_t)x;
            packet[3] = (clut << 16) | g_forbiddenIslandStormDriftingBackdropRows[i];
            packet += 4;
        }
        i++;
    }
    if (scrolls->rotation[0][0]++ >= 1024) {
        scrolls->rotation[0][0] = 0;
    }
    scroll = scrolls->rotation[0][0] >> 2;
    BeginFIStormBand(&scrolls->rotation[0][0], self, scroll, 0, 0x60, packet); /* frame interpolation */
    for (y = 160; y < 240; y += 16) {
        for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
            stripX = (i << 5) - (scroll & 0x1f);
            textureU = ((i + (scroll >> 5)) << 5) & 0x60;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = (y << 16) | (uint16_t)stripX;
            packet[3] = (clut << 16) | ((y - 144) << 8) | textureU;
            packet[4] = 0x100020;
            packet += 5;
        }
    }
    EndFIStormBand(packet); /* frame interpolation */
    if (scrolls->rotation[0][1]++ >= 1024) {
        scrolls->rotation[0][1] = 0;
    }
    scroll = scrolls->rotation[0][1] >> 2;
    BeginFIStormBand(&scrolls->rotation[0][1], self, scroll, 1, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
           ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx >> 4) & 0x3f);
    for (y = 16; y < 96; y += 16) {
        for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
            stripX = (i << 5) + (scroll & 0x1f) - 32;
            textureU = ((i - (scroll >> 5)) << 5) & 0xe0;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = (y << 16) | (uint16_t)stripX;
            packet[3] = (clut << 16) | ((y + 32) << 8) | textureU;
            packet[4] = 0x100020;
            packet += 5;
        }
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    orderingTable = g_orderingTable + depth;
    if (scrolls->rotation[0][2]++ >= 512) {
        scrolls->rotation[0][2] = 0;
    }
    scroll = scrolls->rotation[0][2] >> 1;
    BeginFIStormBand(&scrolls->rotation[0][2], self, scroll, 0, 0xff, packet); /* frame interpolation */
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x100) >> 4) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].tx & 0x3ff) >> 6) |
                ((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].ty & 0x200) << 2) |
                0xe1000200;
    packet += 2;
    clut = (g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cy << 6) |
           (((g_forbiddenIslandStormBackdropTextures[self->spawn.settings.spawnSetting4].cx + 0x10) >> 4) & 0x3f);
    for (y = 0; y < 96; y += 16) {
        for (i = -((g_screenExtraWidth + 31) >> 5); i < 11 + ((g_screenExtraWidth + 31) >> 5); i++) { /* widescreen */
            stripX = (i << 5) - (scroll & 0x1f);
            textureU = ((i + (scroll >> 5)) << 5) & 0xe0;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = (y << 16) | (uint16_t)stripX;
            packet[3] = (clut << 16) | ((y + 160) << 8) | textureU;
            packet[4] = 0x100020;
            packet += 5;
        }
    }
    EndFIStormBand(packet); /* frame interpolation */
    *(packet - 5) = *orderingTable | 0x4000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

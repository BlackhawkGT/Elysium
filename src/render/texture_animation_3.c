#include "ps1_libgpu.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "scalar_types.h"

/* 0x800FACE4 */
void AnimateSaulKadaRuinsBTexture(SmallEntity *animator)
{
    uint32_t *ot;
    uint32_t *packet;
    int half;
    short sourceRect[4];
    ot = &g_currentDrawBuffer->orderingTable[7];
    if (animator->state == 0) {
        animator->state = 1;
        animator->step = 0;
        animator->phase = 2;
        animator->subPhase = 32;
    }
    if (IsGameFlagSet(0x683)) {
        animator->phase = 1;
    }
    FIRotatedCopy(animator, 0x6b0, 0x180, 0x6b0, 0x140, 0x10, 0x40, -animator->step & 0x7f, 1); /* frame interpolation */
    half = animator->step >> 1;
    if (half == 0) {
        sourceRect[0] = 1712;
        sourceRect[1] = 384;
        sourceRect[2] = 16;
        sourceRect[3] = 64;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1712, 320);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
    } else {
        sourceRect[0] = 1712;
        sourceRect[1] = 384;
        sourceRect[2] = 16;
        sourceRect[3] = 64 - half;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1712, half + 320);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
        sourceRect[0] = 1712;
        sourceRect[1] = 448 - half;
        sourceRect[2] = 16;
        sourceRect[3] = half;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1712, 320);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
    }
    if (animator->phase == 1 && --animator->subPhase == 0) {
        RemoveSmallEntity(animator);
    } else {
        animator->step = (animator->step + animator->phase) & 0x7f;
    }
}

/* 0x800F3070 */
void AnimateSaulKadaRuinsDTexture(SmallEntity *animator)
{
    uint32_t *ot = &g_currentDrawBuffer->orderingTable[7];
    short sourceRect[4];
    uint32_t half;
    uint32_t *packet;
    if (animator->state == 0) {
        animator->state = 1;
        animator->step = 0;
        animator->phase = 2;
        animator->subPhase = 32;
    }
    FIRotatedCopy(animator, 0x630, 0x180, 0x630, 0x140, 0x10, 0x40, -animator->step & 0x7f, 1); /* frame interpolation */
    half = animator->step >> 1;
    if (half == 0) {
        sourceRect[0] = 1584;
        sourceRect[1] = 384;
        sourceRect[2] = 16;
        sourceRect[3] = 64;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1584, 320);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
    } else {
        sourceRect[0] = 1584;
        sourceRect[1] = 384;
        sourceRect[2] = 16;
        sourceRect[3] = 64 - half;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1584, half + 320);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
        sourceRect[0] = 1584;
        sourceRect[1] = 448 - half;
        sourceRect[2] = 16;
        sourceRect[3] = half;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1584, 320);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
    }
    if (animator->phase == 1 && --animator->subPhase == 0) {
        RemoveSmallEntity(animator);
        return;
    }
    animator->step = (animator->step + animator->phase) & 0x7f;
}

/* 0x800F5F6C */
void AnimateMotherZoneTexture(SmallEntity *animator)
{
    uint32_t *ot = &g_currentDrawBuffer->orderingTable[7];
    short sourceRect[4];
    uint32_t half;
    uint32_t *packet;
    if (animator->state == 0) {
        animator->state = 1;
        animator->step = 0;
        animator->phase = 2;
        animator->subPhase = 32;
    }
    FIRotatedCopy(animator, 0x5b0, 0x1c0, 0x5b0, 0x180, 0x10, 0x40, -animator->step & 0x7f, 1); /* frame interpolation */
    half = animator->step >> 1;
    if (half == 0) {
        sourceRect[0] = 1456;
        sourceRect[1] = 448;
        sourceRect[2] = 16;
        sourceRect[3] = 64;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1456, 384);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
    } else {
        sourceRect[0] = 1456;
        sourceRect[1] = 448;
        sourceRect[2] = 16;
        sourceRect[3] = 64 - half;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1456, half + 384);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
        sourceRect[0] = 1456;
        sourceRect[1] = 512 - half;
        sourceRect[2] = 16;
        sourceRect[3] = half;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1456, 384);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
    }
    if (animator->phase == 1 && --animator->subPhase == 0) {
        RemoveSmallEntity(animator);
        return;
    }
    animator->step = (animator->step + animator->phase) & 0x7f;
}

/* 0x800F61DC */
void AnimateDesertTexture(SmallEntity *animator)
{
    uint32_t *ot;
    uint32_t *packet;
    short sourceRect[4];
    FIScrolledCopy(animator, 0x540, 0x100, 0x560, 0x100, 0x10, 0x40, animator->state, 1, 0x40); /* frame interpolation */
    FIScrolledCopy(animator, 0x550, 0x100, 0x570, 0x100, 8, 0x20, animator->state, 2, 0x20); /* frame interpolation */
    ot = &g_currentDrawBuffer->orderingTable[7];
    if ((animator->state & 1) == 0) {
        sourceRect[0] = 1344;
        sourceRect[1] = (uint8_t)((animator->state >> 1) & 0x3f) + 256;
        sourceRect[2] = 16;
        sourceRect[3] = 64;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1376, 256);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
    }
    if ((animator->state & 3) == 0) {
        sourceRect[0] = 1360;
        sourceRect[1] = (uint8_t)((animator->state >> 2) & 0x1f) + 256;
        sourceRect[2] = 8;
        sourceRect[3] = 32;
        packet = g_nextPacket;
        g_nextPacket = packet + 6;
        SetDrawMove((DR_MOVE *)packet, (RECT *)sourceRect, 1392, 256);
        *packet = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        *ot = PACKET_ADDRESS(packet);
    }
    animator->state--;
}

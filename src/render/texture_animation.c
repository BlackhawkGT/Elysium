#include "controller.h"
#include "draw_env.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "libgpu.h"
#include "main_hardware.h"
#include "map_drawing.h"
#include "map_streams.h"
#include "map_tile_work.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "ps1_libgpu.h"
#include "texture_animation_callbacks.h"

/* 0x800EB770 */
void AdvanceOrRemoveSmallEntity(SmallEntity *self)
{
    if (g_animatedValueSequenceCount == 0) {
        RemoveSmallEntity(self);
        return;
    }
    self->state++;
}

/* 0x800EB730 */
void StartOrUpdateSmallEntity(SmallEntity *self)
{
    if (self->state == 0) {
        AdvanceOrRemoveSmallEntity(self);
    } else {
        StepAllAnimatedValueSequences(self);
    }
}

extern uint16_t g_vramTextureFrameSequence[6];

/* 0x800F18F4 */
void CycleVramTextureFrames(SmallEntity *self)
{
    uint32_t *packet;
    uint32_t *next;
    uint32_t *ot;
    int16_t rect[4];
    if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
        if ((signed char)++self->spawn.settings.spawnSetting == 6) {
            self->spawn.settings.spawnSetting = 0;
        }
        self->spawn.settings.spawnSetting2 = g_vramTextureFrameSequence[(signed char)self->spawn.settings.spawnSetting];
        self->spawn.settings.spawnSetting3 =
            g_vramTextureFrameSequence[(signed char)self->spawn.settings.spawnSetting] >> 8;
    }
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[7];
    rect[0] = (((signed char)self->spawn.settings.spawnSetting2 << 6) >> 2) + 640;
    rect[1] = 480;
    rect[2] = 16;
    rect[3] = 32;
    SetDrawMove((DR_MOVE *)packet, (RECT *)rect, 944, 416);
    next = packet + 6;
    *packet = PACKET_TAG(next, 5);
    packet = next;
    rect[0] = 704;
    rect[1] = (signed char)self->spawn.settings.spawnSetting2 * 64 + 256;
    rect[2] = 64;
    rect[3] = 64;
    SetDrawMove((DR_MOVE *)packet, (RECT *)rect, 896, 448);
    packet += 6;
    *next = *ot | (5 << 24);
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    self->spawn.settings.spawnSetting3--;
}

/* 0x800EB7B4 */
void StepAllAnimatedValueSequences(SmallEntity *unused)
{
    uint8_t *sequence;
    uint32_t i;
    i = 0;
    sequence = (uint8_t *)g_animatedValueSequences;
    do {
        if ((*sequence & 0x80) != 0) {
            DoNothing(sequence);
        } else {
            StepAnimatedValueSequence((TextureValueAnimation *)sequence);
        }
        sequence += sizeof(TextureValueAnimation);
        i++;
    } while (i < g_animatedValueSequenceCount);
}

/* 0x800EB82C */
void StepAnimatedValueSequence(TextureValueAnimation *animation)
{
    TextureAnimationFrame *frame;
    uint16_t *sequenceStep;
    TileDrawWork *work = g_mapTileWork;

    if (animation->timer == 0) {
        animation->index = (animation->index == animation->count - 1) ? 0 : animation->index + 1;
        sequenceStep = &animation->seq[animation->index];
        frame = &animation->tbl[*sequenceStep & 0xff];
        animation->timer = *sequenceStep >> 8;
        *(uint32_t *)&work->uv[4] = *(uint32_t *)frame;
        *(uint32_t *)&work->splitCorners = g_tileCornerOrders[animation->flags & 7].word;
        *(uint16_t *)((uintptr_t)polygonUvs + (g_tileSplitCornerIndex(0) << 1)) = g_tilePolygonUvs[4];
        *(uint16_t *)((uintptr_t)polygonUvs + (g_tileSplitCornerIndex(3) << 1)) = g_tilePolygonUvs[5];
        if (animation->flags & 4) {
            if (animation->flags & 1) {
                polygonUvBytes[1][0] = polygonUvBytes[0][0];
                polygonUvBytes[1][1] = polygonUvBytes[3][1];
                polygonUvBytes[2][0] = polygonUvBytes[3][0];
                polygonUvBytes[2][1] = polygonUvBytes[0][1];
            } else {
                polygonUvBytes[0][0] = polygonUvBytes[2][0];
                polygonUvBytes[0][1] = polygonUvBytes[1][1];
                polygonUvBytes[3][0] = polygonUvBytes[1][0];
                polygonUvBytes[3][1] = polygonUvBytes[2][1];
            }
        } else if (animation->flags & 1) {
            polygonUvBytes[0][0] = polygonUvBytes[1][0];
            polygonUvBytes[0][1] = polygonUvBytes[2][1];
            polygonUvBytes[3][0] = polygonUvBytes[2][0];
            polygonUvBytes[3][1] = polygonUvBytes[1][1];
        } else {
            polygonUvBytes[1][0] = polygonUvBytes[3][0];
            polygonUvBytes[1][1] = polygonUvBytes[0][1];
            polygonUvBytes[2][0] = polygonUvBytes[0][0];
            polygonUvBytes[2][1] = polygonUvBytes[3][1];
        }
        animation->out[0] = ((uint32_t *)work->uv)[0];
        animation->out[1] = ((uint32_t *)work->uv)[1];
    }
    animation->timer--;
}

/* 0x800EBA2C */
void UpdateStage00TextureScroll(SmallEntity *self)
{
    uint16_t rect[4];
    uint32_t *packet;
    uint32_t *ot;
    Stage00TextureMove *move;
    int frame;
    int i;
    int16_t column;
    unsigned int sourceX;
    int16_t row;

    switch (self->state) {
        case 0:
            self->state = 1;
            self->step = 0;
            return;
        case 1:
            if (g_selectedDebugTextPage == 6 && (g_controller1.pressed & PAD_CIRCLE)) {
                self->state = 2;
            }
            break;
        case 2:
            frame = self->step;
            ot = &g_currentDrawBuffer->orderingTable[7];
            move = g_stage00TextureMoves;
            for (i = 0; i < 6; ++move, ++i) {
                row = (move->page << 4) & 0x100;
                column = move->page & 0xf;
                sourceX = move->sourceX;
                rect[0] = (column << 6) + (sourceX >> 2);
                rect[1] = row + move->sourceY + ((frame << move->scrollShift) % move->period);
                rect[2] = move->size >> 2;
                rect[3] = move->size;
                packet = (uint32_t *)(*(DR_MOVE **)&g_nextPacket)++;
                SetDrawMove((DR_MOVE *)packet, (RECT *)rect, (column << 6) | (move->destinationX >> 2),
                            row | move->destinationY);
                *packet = PACKET_TAG(PACKET_AT(*ot), 5);
                *ot = PACKET_ADDRESS(packet);
            }
            if (++self->step == 128) {
                self->step = 0;
            }
            break;
    }
}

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

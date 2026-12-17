#include "ps1_libgpu.h"
#include "entity.h"
#include "game_functions.h"
#include "map_streams.h"
#include "texture_animation_callbacks.h"
#include "map_drawing.h"
#include "map_tile_work.h"
#include "game_globals.h"
#include "controller.h"
#include "main_hardware.h"
#include "draw_env.h"
#include "packet_tags.h"
#include "libgpu.h"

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

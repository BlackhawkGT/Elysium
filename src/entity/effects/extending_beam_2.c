#include "entity.h"
#include "extending_beam_styles.h"
#include "extending_beam_work.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hit_record.h"
#include "models_misc.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "extending_beam_work_views.h"
#include "animation_playback.h"
#include "packet_tags.h"
#include "libgpu.h"
#include "screen_fade_tasks.h"
#include "flag_names.h"
#include "sound_names.h"

/* 0x800F88F8 */
void ExtendingBeam_Init(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    ExtendingBeamWork *work = BEAM_WORK(self);
    Player *player;

    self->spawnFlags |= SPAWN_LATE_UPDATE;
    self->velocity.z = 8;
    work->size = g_extendingBeamStyles[self->variant & 0xf].size;
    work->timeLeft = g_extendingBeamStyles[self->variant & 0xf].lifetime;
    self->velocity.z = g_extendingBeamStyles[self->variant & 0xf].extensionSpeed;
    EFFECT_MODEL_DATA(self)->extra.beamLength = g_extendingBeamStyles[self->variant & 0xf].initialLength;
    work->hit.flags = 0;
    player = &g_player;
    work->hit.x = player->position.components.x.parts.units;
    work->hit.z = player->position.components.z.parts.units;
    if (self->variant == 0) {
        work->soundHandle = StartLoopingSoundAt(SOUND_EXTENDING_BEAM, &self->position.coordinates, 0);
    }
    self->state = 1;
}

extern ExtendingBeamStyle g_extendingBeamStyles[];

/* 0x800F8CEC */
void DrawStripHead(Model *model)
{
    ExtendingBeamWork *work = BEAM_WORK(model);
    short z = 0;
    EntityPosition saved;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int length;
    uint32_t color;
    signed char i;
    uint32_t *packet;
    color = g_extendingBeamStyles[model->variant & 0xf].headColors[0];
    saved.x.value = model->position.coordinates.x.value;
    saved.y.value = model->position.coordinates.y.value;
    saved.z.value = model->position.coordinates.z.value;
    length = (int)(0U - model->spawn.spawnSettings);
    work->endpoint.x = model->position.coordinates.x.parts.units;
    work->endpoint.y = model->position.coordinates.y.parts.units;
    work->endpoint.z = model->position.coordinates.z.parts.units;
    for (i = 0; i < 2; i++) {
        ProjectRenderVector(&work->endpoint.x, work->size, &z);
        packet = g_nextEffectPacket;
        packet[1] = g_extendingBeamStyles[model->variant & 0xf].headColors[1] | 0xf0000000;
        packet[3] = color & 0xffffff | 0x23000000;
        packet[2] = (uint16_t)model->position.coordinates.x.parts.units |
                    (uint32_t)model->position.coordinates.y.parts.units << 16;
        packet[4] = (uint16_t)model->position.coordinates.z.parts.units;
        packet[5] = (uint32_t)work->size << 16;
        packet[0] = 0x4000;
        g_nextEffectPacket = packet + 6;
        work->endpoint.x = model->position.coordinates.x.parts.units;
        work->endpoint.y = model->position.coordinates.y.parts.units;
        work->endpoint.z = model->position.coordinates.z.parts.units;
        MoveEntityByRotation((EntityBody *)model, 0, 0, (uint32_t)length << 4);
    }
    model->position.coordinates = saved;
    work->remainingLength = length;
}

/* 0x800F8EA0 */
void DrawStripSegments(Model *model)
{
    EntityPosition save;
    PaddedShortVector sv;
    int remaining;
    ScreenPoint end, start;
    int startSize;
    short endDepth;
    short startDepth;
    signed char i;
    signed char segmentCount;
    int endSize;
    uint32_t *orderingTable;
    uint32_t *packet;
    uint32_t *primitive;
    ExtendingBeamWork *work = BEAM_WORK(model);
    /* Cleared before the loop; each drawn segment sets it again before use. */
    orderingTable = 0;
    endDepth = 0;
    startDepth = 0;
    remaining = -work->remainingLength;
    segmentCount = remaining / 128;
    if (remaining % 128 != 0)
        segmentCount++;
    save = model->position.coordinates;
    for (i = 0; i < segmentCount; i++) {
        sv.x = model->position.coordinates.x.parts.units;
        sv.y = model->position.coordinates.y.parts.units;
        sv.z = model->position.coordinates.z.parts.units;
        FIPointPiece(i, 0); /* frame interpolation */
        TransformPlayerRenderVector(&sv.x, &start.x);
        startSize = ProjectRenderVector(&sv.x, work->size, &startDepth);
        if (remaining > 128) {
            remaining -= 128;
            MoveEntityByRotation((EntityBody *)model, 0, 0, -2048);
            sv.x = model->position.coordinates.x.parts.units;
            sv.y = model->position.coordinates.y.parts.units;
            sv.z = model->position.coordinates.z.parts.units;
            TransformPlayerRenderVector(&sv.x, &end.x);
            endSize = ProjectRenderVector(&sv.x, work->size, &endDepth);
        } else {
            FIPointPiece(128, 0); /* frame interpolation */
            TransformPlayerRenderVector(&work->endpoint.x, &end.x);
            endSize = ProjectRenderVector(&work->endpoint.x, work->size, &endDepth);
        }
        if (endSize != 0 && *(uint32_t *)&end != 0x80008000 && startSize != 0 && *(uint32_t *)&start != 0x80008000) {
            orderingTable = &g_orderingTable[(endDepth + startDepth) >> 1];

            /* Four quads, each a semi-transparent gouraud quad followed by its draw-mode packet. */
            primitive = g_nextPacket;
            ((POLY_G4 *)primitive)->x0 = start.x;
            ((POLY_G4 *)primitive)->x1 = start.x;
            ((POLY_G4 *)primitive)->x2 = end.x;
            ((POLY_G4 *)primitive)->x3 = end.x;
            ((POLY_G4 *)primitive)->y0 = start.y;
            ((POLY_G4 *)primitive)->y1 = start.y - startSize;
            ((POLY_G4 *)primitive)->y2 = end.y;
            ((POLY_G4 *)primitive)->y3 = end.y - endSize;
            PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 0) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 2) =
                g_extendingBeamStyles[model->variant & 0xf].segmentColors[0];
            PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 1) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 3) =
                g_extendingBeamStyles[model->variant & 0xf].segmentColors[1];
            HOOK_QUAD_MADE_FROM(primitive, &start, &end); /* frame interpolation */
            setPolyG4((POLY_G4 *)primitive);
            setSemiTrans((POLY_G4 *)primitive, 1);
            addPrims(orderingTable, primitive, primitive);
            primitive += GPU_PACKET_WORDS(POLY_G4);
            packet = primitive;
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            setDrawTPage(primitive, 0, 1, 0x20);
            addPrims(orderingTable, primitive, primitive);
            g_nextPacket = packet;

            primitive = g_nextPacket;
            ((POLY_G4 *)primitive)->x0 = start.x;
            ((POLY_G4 *)primitive)->x1 = start.x;
            ((POLY_G4 *)primitive)->x2 = end.x;
            ((POLY_G4 *)primitive)->x3 = end.x;
            ((POLY_G4 *)primitive)->y0 = startSize + start.y;
            ((POLY_G4 *)primitive)->y1 = start.y;
            ((POLY_G4 *)primitive)->y2 = endSize + end.y;
            ((POLY_G4 *)primitive)->y3 = end.y;
            PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 0) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 2) =
                g_extendingBeamStyles[model->variant & 0xf].segmentColors[1];
            PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 1) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 3) =
                g_extendingBeamStyles[model->variant & 0xf].segmentColors[0];
            HOOK_QUAD_MADE_FROM(primitive, &start, &end); /* frame interpolation */
            setPolyG4((POLY_G4 *)primitive);
            setSemiTrans((POLY_G4 *)primitive, 1);
            addPrims(orderingTable, primitive, primitive);
            primitive += GPU_PACKET_WORDS(POLY_G4);
            packet = primitive;
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            setDrawTPage(primitive, 0, 1, 0x20);
            addPrims(orderingTable, primitive, primitive);
            g_nextPacket = packet;

            primitive = g_nextPacket;
            ((POLY_G4 *)primitive)->x0 = startSize + start.x;
            ((POLY_G4 *)primitive)->x1 = start.x;
            ((POLY_G4 *)primitive)->x2 = endSize + end.x;
            ((POLY_G4 *)primitive)->x3 = end.x;
            ((POLY_G4 *)primitive)->y0 = start.y;
            ((POLY_G4 *)primitive)->y1 = start.y;
            ((POLY_G4 *)primitive)->y2 = end.y;
            ((POLY_G4 *)primitive)->y3 = end.y;
            PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 0) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 2) =
                g_extendingBeamStyles[model->variant & 0xf].segmentColors[1];
            PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 1) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 3) =
                g_extendingBeamStyles[model->variant & 0xf].segmentColors[0];
            HOOK_QUAD_MADE_FROM(primitive, &start, &end); /* frame interpolation */
            setPolyG4((POLY_G4 *)primitive);
            setSemiTrans((POLY_G4 *)primitive, 1);
            addPrims(orderingTable, primitive, primitive);
            primitive += GPU_PACKET_WORDS(POLY_G4);
            packet = primitive;
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            setDrawTPage(primitive, 0, 1, 0x20);
            addPrims(orderingTable, primitive, primitive);
            g_nextPacket = packet;

            primitive = g_nextPacket;
            ((POLY_G4 *)primitive)->x0 = start.x;
            ((POLY_G4 *)primitive)->x1 = start.x - startSize;
            ((POLY_G4 *)primitive)->x2 = end.x;
            ((POLY_G4 *)primitive)->x3 = end.x - endSize;
            ((POLY_G4 *)primitive)->y0 = start.y;
            ((POLY_G4 *)primitive)->y1 = start.y;
            ((POLY_G4 *)primitive)->y2 = end.y;
            ((POLY_G4 *)primitive)->y3 = end.y;
            PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 0) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 2) =
                g_extendingBeamStyles[model->variant & 0xf].segmentColors[0];
            PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 1) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 3) =
                g_extendingBeamStyles[model->variant & 0xf].segmentColors[1];
            HOOK_QUAD_MADE_FROM(primitive, &start, &end); /* frame interpolation */
            setPolyG4((POLY_G4 *)primitive);
            setSemiTrans((POLY_G4 *)primitive, 1);
            addPrims(orderingTable, primitive, primitive);
            primitive += GPU_PACKET_WORDS(POLY_G4);
            packet = primitive;
            packet += GPU_PACKET_WORDS(DR_TPAGE);
            setDrawTPage(primitive, 0, 1, 0x20);
            addPrims(orderingTable, primitive, primitive);
            g_nextPacket = packet;
        }
    }
    model->position.coordinates = save;
}

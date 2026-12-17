#include "entity.h"
#include "game_functions.h"
#include "libgpu.h"
#include "models_props.h"
#include "yosyonke_lift_functions.h"
#include "angles.h"
#include "flag_names.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "player.h"
#include "random.h"
#include "world_functions.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "sky_effects.h"
#include "map_tile_work.h"
#include "map_render_state.h"
#include "yosyonke_prop_states.h"
#include "yosyonke_prop_drawing.h"
#include "struct_copies.h"
#include <INLINE_C.H>
#include "entity_allocators.h"
#include "stage_prop_functions.h"

/* 0x800EC180 */
void YosyonkeCityProps_HoldWhileLifted(Model *self)
{
    int liftedEntityRelease;
    LongVector launch;
    PropData *data = PROP_DATA(self);
    PlaceLiftedEntity((EntityBody *)self, 0, -16, 0);
    liftedEntityRelease = GetLiftedEntityRelease(self);
    if (liftedEntityRelease != 0) {
        BuildOrientationFromVector(&launch, 0, 256, 768);
        data->unitData.heading = self->rotation.heading;
        self->velocity.x = 0;
        self->velocity.y = launch.y;
        self->velocity.z = launch.z;
        self->acceleration.y = -32;
        self->acceleration.z = -8;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        data->liftFlagsData.propFlags = (data->liftFlagsData.propFlags & ~4) | 2;
        YosyonkeCityProps_UpdateKickedObject(self);
    }
}

/* 0x800BFA24 */
void SpawnMapPieceDebris(MapPiece *piece, MapPieceDef *point)
{
    Model *debris;
    int count;
    int countFromSize;
    int width;
    int height;
    /* The position helper also clears the fourth halfword. */
    short center[4];
    GetMapPiecePointPosition(piece, point, center, &width, &height);
    countFromSize = ((width + height) >> 7) + 1;
    count = countFromSize + (piece->state & 3);
    width++;
    height = (height >> 1) + 1;
    do {
        debris = CreateCommonModel();
        if (debris == 0) {
            return;
        }
        debris->flags = 1;
        debris->type = 9;
        debris->variant = count & 3;
        debris->spawnFlags |= 2;
        debris->rotation.pitch = -(NEXT_RANDOM2() & 0x3ff);
        debris->rotation.heading = NEXT_RANDOM2() & ANGLE_MASK;
        debris->position.components.y.parts.units = center[1] + ((short)NEXT_RANDOM2() % (height * 2) - height);
        debris->position.components.x.value =
            -rcossin_tbl[(debris->rotation.heading & ANGLE_MASK) * 2] * (width - (NEXT_RANDOM2() & 0x1f)) * 16;
        debris->position.components.z.value =
            -*(rcossin_tbl + (debris->rotation.heading & ANGLE_MASK) * 2 + 1) * (width - (NEXT_RANDOM2() & 0x1f)) * 16;
        debris->position.components.x.parts.units += center[0];
        debris->position.components.z.parts.units += center[2];
        debris->moveHeading = 1280 - (NEXT_RANDOM2() & 0xff);
    } while (--count > 0);
    debris = CreateCommonModel();
    if (debris != 0) {
        debris->flags = 1;
        debris->type = 8;
        debris->variant = 0;
        debris->spawnFlags |= 2;
        debris->position.components.x.parts.units = center[0];
        debris->position.components.y.parts.units = center[1];
        debris->position.components.z.parts.units = center[2];
        debris->spawn.values.spawnValue = ((width + height * 2) >> 1) + 32;
        debris->spawn.values.spawnValue2 = ((piece->state & 3) + 1) * 4;
    }
    debris = CreateCommonModel();
    if (debris != 0) {
        debris->flags |= ENTITY_ACTIVE;
        debris->type = 0xc;
        debris->variant = point->breakEffect & 0xf;
        debris->spawnFlags |= SPAWN_LATE_UPDATE;
        debris->position.components.x.parts.units = center[0];
        debris->position.components.y.parts.units = center[1];
        debris->position.components.z.parts.units = center[2];
        debris->spawn.pieceDefinition = point;
    }
}

#define vertexBuffer (*(PaddedShortVector(*)[3])FAST_MEMORY(0x1F8000E8))
#define screenPointBuffer (*(uint32_t(*)[12])FAST_MEMORY(0x1F800100))

/* 0x800EC22C */
void YosyonkeCityProps_Draw(Model *self)
{
    PaddedShortVector *vertices;
    LineSegment *stroke;
    uint32_t *screenPoints;
    uint32_t *packet;
    uint32_t *ot;
    uint32_t *colors;
    uint8_t *corners;
    int depth;
    int fadeLevel;
    int i;
    int j;
    short thicknessYZ;
    short midX;
    short midY;
    int facing;
    short x;
    short y;
    short z;
    short thicknessXY;
    vertices = vertexBuffer;
    screenPoints = screenPointBuffer;
    QueueCollisionProbe(self, 1, -1, 0);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransVector(g_mapViewTranslation);
    vertices[0].x = self->position.components.x.parts.units;
    vertices[0].y = self->position.components.y.parts.units - 1024;
    vertices[0].z = self->position.components.z.parts.units;
    gte_ldv0(vertices);
    gte_rtps();
    gte_stszotz(&depth);
    if (depth > g_drawDistance || depth < 16) {
        return;
    }
    fadeLevel = g_mapFogLevels[depth >> 7];
    /* Far away, each stroke is drawn as a thin line. */
    if (depth > 416) {
        for (i = 0; i < 22; i++) {
            colors = g_yosyonkeCityPropFogColors[fadeLevel];
            stroke = &g_yosyonkeCityPropStrokes[i];
            x = self->position.components.x.parts.units;
            y = self->position.components.y.parts.units - 1024;
            z = self->position.components.z.parts.units;
            midX = (stroke->x0 + stroke->x1) >> 1;
            midY = (stroke->y0 + stroke->y1) >> 1;
            vertices[0].x = x + stroke->x0;
            vertices[0].y = y + stroke->y0;
            vertices[0].z = z;
            vertices[1].x = x + midX;
            vertices[1].y = y + midY;
            vertices[1].z = z;
            vertices[2].x = x + stroke->x1;
            vertices[2].y = y + stroke->y1;
            vertices[2].z = z;
            gte_ldv3c(vertices);
            gte_rtpt();
            gte_stsxy3c(screenPoints);
            gte_stszotz(&depth);
            packet = g_nextPacket;
            g_nextPacket += 8;
            ot = g_orderingTable + depth;
            /* A gouraud polyline through the stroke's three points, ended by 0x55555555. */
            packet[0] = *ot | 0x7000000;
            CopyScreenPoint(&packet[2], &screenPoints[0]); /* frame interpolation */
            CopyScreenPoint(&packet[4], &screenPoints[1]); /* frame interpolation */
            CopyScreenPoint(&packet[6], &screenPoints[2]); /* frame interpolation */
            packet[1] = colors[0] | 0x58000000;
            packet[3] = colors[1];
            packet[5] = colors[2];
            packet[7] = 0x55555555;
            *ot = PACKET_ADDRESS(packet);
            if (fadeLevel != 0) {
                /* Fogged lines are semi-transparent; the draw-mode packet queued ahead picks the blend mode. */
                packet[1] |= 0x2000000;
                packet = g_nextPacket;
                g_nextPacket += 2;
                setDrawTPage(packet, 0, 1, 0);
                addPrims(g_orderingTable + depth, packet, packet);
            }
        }
        return;
    }
    /* Close up, each stroke becomes a bar of 8 faces. Strokes 0-7 are thickened in x and y, the rest in y and z. */
    thicknessXY = 4;
    thicknessYZ = 0;
    for (i = 0; i < 22; i++) {
        if (i == 8) {
            thicknessXY = 0;
            thicknessYZ = 4;
        }
        stroke = &g_yosyonkeCityPropStrokes[i];
        x = self->position.components.x.parts.units;
        y = self->position.components.y.parts.units - 1024;
        z = self->position.components.z.parts.units;
        midX = (stroke->x0 + stroke->x1) >> 1;
        midY = (stroke->y0 + stroke->y1) >> 1;
        vertices[0].x = thicknessXY + (x + stroke->x0);
        vertices[0].y = thicknessYZ + (y + stroke->y0);
        vertices[0].z = z;
        vertices[1].x = x + stroke->x0;
        vertices[1].y = y + stroke->y0 - thicknessXY;
        vertices[1].z = z - thicknessYZ;
        vertices[2].x = x + stroke->x0 - thicknessXY;
        vertices[2].y = y + stroke->y0 - thicknessYZ;
        vertices[2].z = z;
        gte_ldv3c(vertices);
        gte_rtpt();
        vertices[0].x = x + stroke->x0;
        vertices[0].y = thicknessXY + (y + stroke->y0);
        vertices[0].z = z + thicknessYZ;
        gte_stsxy3c(screenPoints);
        vertices[1].x = thicknessXY + (x + midX);
        vertices[1].y = thicknessYZ + (y + midY);
        vertices[1].z = z;
        vertices[2].x = x + midX;
        vertices[2].y = y + midY - thicknessXY;
        vertices[2].z = z - thicknessYZ;
        gte_ldv3c(vertices);
        gte_rtpt();
        vertices[0].x = x + midX - thicknessXY;
        vertices[0].y = y + midY - thicknessYZ;
        vertices[0].z = z;
        gte_stsxy3c(screenPoints + 3);
        vertices[1].x = x + midX;
        vertices[1].y = thicknessXY + (y + midY);
        vertices[1].z = thicknessYZ + z;
        vertices[2].x = thicknessXY + (x + stroke->x1);
        vertices[2].y = thicknessYZ + (y + stroke->y1);
        vertices[2].z = z;
        gte_ldv3c(vertices);
        gte_rtpt();
        vertices[0].x = x + stroke->x1;
        vertices[0].y = y + stroke->y1 - thicknessXY;
        vertices[0].z = z - thicknessYZ;
        gte_stsxy3c(screenPoints + 6);
        vertices[1].x = x + stroke->x1 - thicknessXY;
        vertices[1].y = y + stroke->y1 - thicknessYZ;
        vertices[1].z = z;
        vertices[2].x = x + stroke->x1;
        vertices[2].y = thicknessXY + (y + stroke->y1);
        vertices[2].z = thicknessYZ + z;
        gte_ldv3c(vertices);
        gte_rtpt();
        vertices[0].x = x + midX;
        vertices[0].y = y + midY;
        vertices[0].z = z;
        gte_stsxy3c(screenPoints + 9);
        gte_ldv0(vertices);
        gte_rtps();
        gte_stszotz(&depth);
        for (j = 0; j < 8; j++) {
            corners = g_yosyonkeCityPropBarFaces[j];
            gte_ldsxy3(screenPoints[corners[0]], screenPoints[corners[1]], screenPoints[corners[2]]);
            gte_nclip();
            gte_stopz(&facing);
            if (facing > 0 && depth > 0) {
                packet = g_nextPacket;
                g_nextPacket += 9;
                ot = g_orderingTable + depth;
                /* A gouraud quad. */
                packet[0] = *ot | 0x8000000;
                CopyScreenPoint(&packet[2], &screenPoints[corners[0]]); /* frame interpolation */
                CopyScreenPoint(&packet[4], &screenPoints[corners[1]]); /* frame interpolation */
                CopyScreenPoint(&packet[6], &screenPoints[corners[2]]); /* frame interpolation */
                CopyScreenPoint(&packet[8], &screenPoints[corners[3]]); /* frame interpolation */
                packet[1] = GPU_GOURAUD_QUAD_COLOR | YOSYONKE_PROP_BASE_COLOR;
                packet[3] = YOSYONKE_PROP_BASE_COLOR;
                packet[5] = YOSYONKE_PROP_LIGHT_COLOR;
                packet[7] = YOSYONKE_PROP_LIGHT_COLOR;
                *ot = PACKET_ADDRESS(packet);
            }
        }
    }
}

#undef vertexBuffer
#undef screenPointBuffer

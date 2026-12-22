#include "animation_playback.h"
#include "camera_orbit.h"
#include "entity.h"
#include "entity_allocators.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "galgalfummi_tongue.h"
#include "galgalfummi_tongue_segment.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "packet_tags.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "ps1_libgte.h"
#include "stage_data.h"
#include "struct_copies.h"
#include <INLINE_C.H>

/* 0x800FC0D0 */
void GalgalfummiTongue_FollowParent(Model *self)
{
    GalgalfummiTongueSegment *data = (GalgalfummiTongueSegment *)&self->matrix;
    Model *parent;
    struct {
        PaddedShortVector point;
        PaddedShortVector rotated;
    } points;

    parent = data->parent;
    points.point.x = 0;
    points.point.y = 0;
    points.point.z = -data->length;
    gte_SetRotMatrix(&parent->matrix);
    gte_ldv0(&points.point);
    gte_rtv0();
    gte_stsv(&points.rotated);
    self->position.components.x.parts.units = parent->previousPosition.x.parts.units + points.rotated.x;
    self->position.components.y.parts.units = parent->previousPosition.y.parts.units + points.rotated.y;
    self->position.components.z.parts.units = parent->previousPosition.z.parts.units + points.rotated.z;
    self->rotation.pitch = (uint16_t)parent->previousRotation.pitch;
    self->rotation.heading = (uint16_t)parent->previousRotation.heading;
    self->rotation.roll = (uint16_t)parent->previousRotation.roll;
}

/* 0x800FBFC4 */
void GalgalfummiTongue_FollowParentMatrix(Model *self)
{
    GalgalfummiTongueSegment *data = (GalgalfummiTongueSegment *)&self->matrix;
    Model *parent;
    GalgalfummiTongueSegment *parentData;
    struct {
        PaddedShortVector point;
        PaddedShortVector rotated;
    } points;

    parent = data->parent;
    points.point.x = 0;
    points.point.y = 0;
    points.point.z = -data->length;
    parentData = (GalgalfummiTongueSegment *)&parent->matrix;
    gte_SetRotMatrix(&parentData->matrix);
    gte_ldv0(&points.point);
    gte_rtv0();
    gte_stsv(&points.rotated);
    self->position.components.x.parts.units = parent->previousPosition.x.parts.units + points.rotated.x;
    self->position.components.y.parts.units = parent->previousPosition.y.parts.units + points.rotated.y;
    self->position.components.z.parts.units = parent->previousPosition.z.parts.units + points.rotated.z;
    self->rotation.pitch = (uint16_t)parent->previousRotation.pitch;
    self->rotation.heading = (uint16_t)parent->previousRotation.heading;
    self->rotation.roll = (uint16_t)parent->previousRotation.roll;
    data->flags |= 1;
    data->parentRing = parentData->projectedRing;
    parentData->flags &= ~1;
}

extern int16_t g_galgalfummiTongueScales[16];
extern int16_t g_galgalfummiTongueSmallScales[16];

/* 0x800FB750 */
void GalgalfummiTongue_UpdateHitSphereAndDraw(Model *self)
{
    GalgalfummiTongueSegment *data;
    EntityBody *parent;
    int radius;
    int hitSphere;
    uint32_t indexBits;
    int16_t center[3];

    if (self->state != 0) {
        data = (GalgalfummiTongueSegment *)&self->matrix;
        self->previousPosition = self->position.coordinates;
        SAVE_PREVIOUS_FACING(self);
        if ((data->flags & 2) == 0) {
            radius = 72;
            data->radius = g_galgalfummiTongueScales[(signed char)self->spawn.settings.spawnSetting4 - 1];
        } else {
            data->radius = g_galgalfummiTongueSmallScales[(signed char)self->spawn.settings.spawnSetting4 - 1];
            radius = 60;
        }
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        center[0] = self->position.components.x.parts.units;
        center[1] = self->position.components.y.parts.units;
        center[2] = self->position.components.z.parts.units;
        indexBits = (uint32_t)self->index << 24;
        hitSphere = radius >> 2 | 0xc80000;
        AddHitSphere(center, &data->hit, indexBits | hitSphere, HIT_ATTACK | HIT_TOUCH | 8);
        parent = data->owner;
        if ((signed char)parent->spawn.settings.spawnSetting2 != 0 && (data->flags & 1) != 0) {
            parent->position.coordinates = self->position.coordinates;
        }
        GalgalfummiTongue_DrawGeometry(self);
        EndFITongue(); /* frame interpolation */
    }
}

/* 0x800FB8BC */
void GalgalfummiTongue_DrawGeometry(Model *self)
{
    GalgalfummiTongueSegment *data = (GalgalfummiTongueSegment *)&self->matrix;
    SVECTOR *vertices = g_tongueVertices;
    TongueRing *ring = &g_tongueRing;
    VECTOR out;
    SVECTOR position;
    int depth;
    signed char radius;
    int i;
    uint8_t j;
    uint32_t *next;
    uint32_t *color;
    POLY_G4 *packet;
    uint32_t *depthList;

    position.x = self->position.components.x.parts.units << g_mapScaleShift;
    position.y = self->position.components.y.parts.units << g_mapScaleShift;
    position.z = self->position.components.z.parts.units << g_mapScaleShift;
    RotMatrixYXZ_gte((SVECTOR *)&self->rotation, &data->matrix);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldclmv(&data->matrix);
    gte_rtir();
    gte_stclmv(&g_modelViewMatrix);
    gte_ldclmv(&data->matrix.rotation[0][1]);
    gte_rtir();
    gte_stclmv(&g_modelViewMatrix.rotation[0][1]);
    gte_ldclmv(&data->matrix.rotation[0][2]);
    gte_rtir();
    gte_stclmv(&g_modelViewMatrix.rotation[0][2]);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldv0(&position);
    gte_rtv0();
    gte_stlvnl(&out);
    g_modelViewMatrix.translation[0] = g_viewMatrix.translation[0] + out.x;
    g_modelViewMatrix.translation[1] = g_viewMatrix.translation[1] + out.y;
    g_modelViewMatrix.translation[2] = g_viewMatrix.translation[2] + out.z;
    gte_SetRotMatrix(&g_modelViewMatrix);
    gte_SetTransMatrix(&g_modelViewMatrix);
    radius = data->radius;
    BeginFITongue(self, position.x, position.y, position.z, &self->rotation, radius, data->length, /* frame interpolation */
                  self->variant == 1, data->flags & 1, data->parent, g_galgalfummiTongueColors, ring->nextPoints); /* frame interpolation */
    vertices[0].x = 0;
    vertices[0].y = -radius;
    vertices[0].z = -data->length;
    vertices[1].x = radius;
    vertices[1].y = 0;
    vertices[1].z = -data->length;
    vertices[2].x = 0;
    vertices[2].y = radius;
    vertices[2].z = -data->length;
    gte_ldv3c(vertices);
    gte_rtpt();
    gte_stsxy3c(ring->points);
    gte_stsxy3c(data->projectedRing);
    gte_stsz3c(ring->depths);
    vertices[0].x = -radius;
    vertices[0].y = 0;
    vertices[0].z = -data->length;
    gte_ldv0(vertices);
    gte_rtps();
    gte_stsxy(&ring->points[3]);
    gte_stsxy(&data->projectedRing[3]);
    gte_stsz(&ring->depths[3]);
    if (self->variant != 1) {
        CopyScreenPoint(&ring->nextPoints[0], &data->parentRing[0]); /* frame interpolation */
        CopyScreenPoint(&ring->nextPoints[1], &data->parentRing[1]); /* frame interpolation */
        CopyScreenPoint(&ring->nextPoints[2], &data->parentRing[2]); /* frame interpolation */
        CopyScreenPoint(&ring->nextPoints[3], &data->parentRing[3]); /* frame interpolation */
    } else {
        vertices[0].x = 0;
        vertices[0].y = -32;
        vertices[0].z = 16;
        vertices[1].x = 32;
        vertices[1].y = 0;
        vertices[1].z = 0;
        vertices[2].x = 0;
        vertices[2].y = 32;
        vertices[2].z = -16;
        gte_ldv3c(vertices);
        gte_rtpt();
        gte_stsxy3c(ring->nextPoints);
        vertices[0].x = -32;
        vertices[0].y = 0;
        vertices[0].z = 0;
        gte_ldv0(vertices);
        gte_rtps();
        gte_stsxy(&ring->nextPoints[3]);
    }
    for (i = 0; i < 4; i++) {
        /* Twelve words past a point is its color. */
        color = &ring->points[i] + 12;
        *color = g_galgalfummiTongueColors[i];
        gte_lddp(ring->depths[i] >> g_mapScaleShift);
        gte_ldrgb(color);
        gte_dpcs();
        gte_strgb(color);
    }
    for (i = 0; i < 4; i++) {
        j = (i + 1) & 3;
        /* next[4] is the next column's point on the next ring and next[12] its color. */
        next = (uint32_t *)(j * sizeof(uint32_t) + (uintptr_t)ring);
        gte_ldsxy3(next[0], ring->points[i], ring->nextPoints[i]);
        gte_nclip();
        gte_stopz(&depth);
        if (depth > 0) {
            depth = ring->depths[i] >> 2;
            if (depth > 0 && depth < g_drawDistance) {
                packet = (POLY_G4 *)g_nextPacket;
                g_nextPacket += 9;
                depthList = &g_orderingTable[depth];
                packet->tag = *depthList | 0x8000000;
                CopyScreenPoint(&packet->x0, &ring->points[i]); /* frame interpolation */
                CopyScreenPoint(&packet->x1, &ring->nextPoints[i]); /* frame interpolation */
                CopyScreenPoint(&packet->x2, &next[0]); /* frame interpolation */
                CopyScreenPoint(&packet->x3, &next[4]); /* frame interpolation */
                *(uint32_t *)&packet->r0 = ring->colors[i] | 0x38000000;
                *(uint32_t *)&packet->r1 = ring->colors[i];
                *(uint32_t *)&packet->r2 = next[12];
                *(uint32_t *)&packet->r3 = next[12];
                *depthList = PACKET_LINK(packet);
            }
        }
    }
    if (data->flags & 1) {
        gte_ldsxy3(ring->points[0], ring->points[1], ring->points[2]);
        gte_nclip();
        gte_stopz(&depth);
        if (depth > 0) {
            depth = ring->depths[0] >> 2;
            if (depth > 0 && depth < g_drawDistance) {
                packet = (POLY_G4 *)g_nextPacket;
                g_nextPacket += 9;
                depthList = &g_orderingTable[depth];
                packet->tag = *depthList | 0x8000000;
                CopyScreenPoint(&packet->x0, &ring->points[0]); /* frame interpolation */
                CopyScreenPoint(&packet->x1, &ring->points[1]); /* frame interpolation */
                CopyScreenPoint(&packet->x2, &ring->points[3]); /* frame interpolation */
                CopyScreenPoint(&packet->x3, &ring->points[2]); /* frame interpolation */
                *(uint32_t *)&packet->r0 = ring->colors[0] | 0x38000000;
                *(uint32_t *)&packet->r1 = ring->colors[1];
                *(uint32_t *)&packet->r2 = ring->colors[3];
                *(uint32_t *)&packet->r3 = ring->colors[2];
                *depthList = PACKET_LINK(packet);
            }
        }
    }
}

#define SEGMENT_DATA(segment) ((GalgalfummiTongueSegment *)&((Model *)(segment))->matrix)

/* 0x800FB090 */
void GalgalfummiTongue_UpdateSegmentChain(uint8_t *head)
{
    Model *self = (Model *)head;
    GalgalfummiTongueHead *data = &((GalgalfummiTongueModel *)head)->work.tongueHead;
    Model *segment;
    GalgalfummiTongueSegment *segmentData;
    short heading;
    int i;

    if (self->state >= 1 && self->state <= 3) {
        segment = (Model *)data->segments[0];
        segment->position.coordinates = self->position.coordinates;
        heading = self->rotation.heading;
        i = (short)self->turnAcceleration - heading;
        if (i >= 2048) {
            i -= 4096;
        }
        if (i < -2048) {
            i += 4096;
        }
        if (i > 256) {
            self->turnAcceleration = heading + 256;
        } else if (i < -256) {
            self->turnAcceleration = heading - 256;
        }
        if (*(short *)&self->pitchAcceleration > self->life + 132) {
            *(short *)&self->pitchAcceleration = self->life + 132;
        }
        if (*(short *)&self->pitchAcceleration < -384) {
            *(short *)&self->pitchAcceleration = -384;
        }
        switch ((signed char)self->spawn.settings.spawnSetting) {
            case 0:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    (g_cosTable64[(signed char)self->spawn.settings.spawnSetting2 + 8] >> 4) + self->rotation.heading;
                segment->rotation.roll = self->rotation.roll;
                break;
            case 1:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    self->rotation.heading - (g_cosTable64[(signed char)self->spawn.settings.spawnSetting2 + 8] >> 4);
                segment->rotation.roll = self->rotation.roll;
                break;
            case 2:
                segment->rotation.pitch =
                    (g_cosTable64[((signed char)self->spawn.settings.spawnSetting2 * 4) & 0x3c] >> 6) +
                    self->pitchAcceleration;
                segment->rotation.heading = (short)self->turnAcceleration;
                segment->rotation.roll = self->rotation.roll;
                break;
            case 3:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    (g_cosTable64[((signed char)self->spawn.settings.spawnSetting2 * 16) & 0x30] >> 7) +
                    (short)self->turnAcceleration;
                segment->rotation.roll = self->rotation.roll;
                break;
            case 4:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    (g_cosTable64[((signed char)self->spawn.settings.spawnSetting2 * 2 + 8) & 0x3f] >> 3) +
                    self->rotation.heading;
                segment->rotation.roll = self->rotation.roll;
                break;
            case 5:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    self->rotation.heading -
                    (g_cosTable64[((signed char)self->spawn.settings.spawnSetting2 * 2 + 8) & 0x3f] >> 3);
                segment->rotation.roll = self->rotation.roll;
                break;
        }
        self->spawn.settings.spawnSetting2++;
    }
    switch (self->state) {
        case 0:
            data->flags = 0;
            for (i = 0; i < 16; i++) {
                segment = CreateStageModel();
                if (segment != 0) {
                    segmentData = SEGMENT_DATA(segment);
                    data->segments[i] = (uint8_t *)segment;
                    segment->flags = 1;
                    segment->type = 0x2c;
                    segment->variant = i + 1;
                    segment->spawnFlags |= 6;
                    segment->spawn.spawnSettings = 0;
                    ENTITY_START_STATE(segment, 0);
                    segmentData->flags = 0;
                    segmentData->owner = data->owner;
                    if ((signed char)self->spawn.settings.spawnSetting == 1) {
                        segmentData->flags |= 2;
                    }
                }
            }
            switch ((signed char)self->spawn.settings.spawnSetting) {
                case 0:
                    self->spawn.settings.spawnSetting = NEXT_RANDOM2() & 3;
                    break;
                case 1:
                    data->flags |= 2;
                    self->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 1) + 4;
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                    break;
            }
            self->spawn.settings.spawnSetting2 = 0;
            self->spawn.settings.spawnSetting4 = 0;
            self->spawn.settings.spawnSetting3 = 0;
            self->state++;
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting4 >= 16) {
                data->timer = 16;
                self->state++;
                break;
            }
            segment = (Model *)data->segments[(signed char)self->spawn.settings.spawnSetting4];
            segmentData = SEGMENT_DATA(segment);
            if ((data->flags & 2) == 0) {
                segmentData->length = (signed char)self->spawn.settings.spawnSetting < 2 ? 164 : 144;
            } else {
                segmentData->length = 64;
            }
            segment->state++;
            if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
                segmentData->flags |= 1;
            } else {
                segmentData->parent = (Model *)data->segments[(signed char)self->spawn.settings.spawnSetting4 - 1];
                GalgalfummiTongue_FollowParentMatrix(segment);
            }
            self->spawn.settings.spawnSetting4++;
            for (i = 1; i < (signed char)self->spawn.settings.spawnSetting4 - 2; i++) {
                GalgalfummiTongue_FollowParent((Model *)data->segments[i]);
            }
            for (i = 0; i < (signed char)self->spawn.settings.spawnSetting4; i++) {
                segment = (Model *)data->segments[i];
                segment->spawn.settings.spawnSetting4++;
            }
            break;
        case 2:
            data->timer--;
            if (data->timer == 0) {
                self->state++;
            }
            for (i = 1; i < 16; i++) {
                GalgalfummiTongue_FollowParent((Model *)data->segments[i]);
            }
            break;
        case 3:
            self->spawn.settings.spawnSetting4--;
            RemoveModel(data->segments[(signed char)self->spawn.settings.spawnSetting4]);
            if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
                self->state++;
                break;
            }
            for (i = 1; i < (signed char)self->spawn.settings.spawnSetting4 - 1; i++) {
                GalgalfummiTongue_FollowParent((Model *)data->segments[i]);
            }
            segment = (Model *)data->segments[(signed char)self->spawn.settings.spawnSetting4 - 1];
            segmentData = SEGMENT_DATA(segment);
            segmentData->flags |= 1;
            for (i = 0; i < (signed char)self->spawn.settings.spawnSetting4; i++) {
                segment = (Model *)data->segments[i];
                segment->spawn.settings.spawnSetting4--;
            }
            break;
        case 4:
            self->spawn.settings.spawnSetting3 = 1;
            if ((signed char)data->owner->spawn.settings.spawnSetting2 != 0) {
                data->owner->spawn.settings.spawnSetting3 = 1;
            }
            break;
    }
}

/* 0x800FB050 */
void UpdateGalgalfummiTongue(Model *self)
{
    if (self->variant == 0) {
        GalgalfummiTongue_UpdateSegmentChain((unsigned char *)self);
        return;
    }
    GalgalfummiTongue_UpdateHitSphereAndDraw(self);
}

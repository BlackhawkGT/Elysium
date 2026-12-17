#include "ps1_libgte.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "controller.h"
#include "controller_views.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "items.h"
#include "map_piece.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "object_removed_at_floor.h"
#include "packet_tags.h"
#include "player_hit_views.h"
#include "player_record.h"
#include "player_views.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "sera_beam_colors.h"
#include "sera_sweeping_beam.h"
#include "sera_strip_drawing.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "effect_functions.h"
#include "entity_helpers.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "entity_state_dispatch.h"
#include "player_struct.h"
#include "libgpu.h"
#include "screen_fade_tasks.h"
#include "model_part_transform_views.h"

/* 0x800F2C74 */
void UpdateObjectRemovedAtFloor(SceneObject *object)
{
    int result;
    result = g_objectRemovedAtFloorStates[object->state](object, &object->data.spinningMissile);
    switch (result) {
        case 0:
            result = GetEntityFloorHeight((EntityBody *)object);
            if (result > 0) {
                RemoveObject(object);
            }
            break;
        case 1:
            RemoveObject(object);
            return;
    }
}

/* 0x800F5600 */
void SeraSweepingBeam_DebugRotateAndDraw(SceneObject *self)
{
    int length;
    struct {
        uint16_t rotation[16];
        PaddedShortVector position;
        PaddedShortVector playerSpot;
    } work;
    Player *player;
    if ((g_controller1Held & PAD_SQUARE) != 0) {
        if ((g_controller1Held & PAD_CIRCLE) != 0) {
            self->rotation.heading += 8;
        }
        if ((g_controller1Held & PAD_CROSS) != 0) {
            self->rotation.heading -= 8;
        }
        if ((g_controller1Pressed & PAD_TRIANGLE) != 0) {
            self->rotation.heading = 0;
            self->rotation.pitch = 0;
        }
        if ((g_controller1Held & PAD_UP) != 0) {
            self->rotation.pitch += 8;
        }
        if ((g_controller1Held & PAD_DOWN) != 0) {
            self->rotation.pitch -= 8;
        }
        if ((g_controller1Held & PAD_RIGHT) != 0) {
            self->spawn.spawnSettings += self->velocity.z;
        }
        if ((g_controller1Held & PAD_LEFT) != 0) {
            length = self->spawn.spawnSettings - self->velocity.z;
            self->spawn.spawnSettings = length;
            if (length < 0) {
                self->spawn.spawnSettings = 0;
            }
        }
    } else {
        if ((g_controller1Pressed & PAD_CROSS) != 0) {
            self->state = 2;
        }
    }
    DrawSeraSweepingBeamStripHead(self);
    DrawSeraSweepingBeamStripSegments(self);
    work.position.x = self->position.components.x.parts.units;
    work.position.y = self->position.components.y.parts.units;
    work.position.z = self->position.components.z.parts.units;
    player = &g_player;
    work.playerSpot.x = player->position.components.x.parts.units;
    work.playerSpot.y = player->position.components.y.parts.units - 128;
    work.playerSpot.z = player->position.components.z.parts.units;
    RotMatrixYXZ((SVECTOR *)&self->rotation, (MATRIX *)work.rotation);
    IsInFacingBox(&work.position.x, &work.playerSpot.x, work.rotation, 256, 32);
}

/* 0x800F2B7C */
void RemoveSeraSweepingBeamWithChildren(SceneObject *self, SeraChildRingData *data)
{
    int count;
    EntityBody *owner = data->owner;
    if (owner->subPhase) {
        owner->subPhase = 4;
    }
    for (count = 0; count < 24; count++) {
        if (data->children[count]) {
            RemoveObject(data->children[count]);
        }
    }
    RemoveObject(self);
}

/* 0x800F2C00 */
void AttachSeraSweepingBeamToModelPart(SceneObject *self, SeraChildRingData *data)
{
    struct {
        PaddedShortVector partPoint;
        PaddedShortVector point;
    } work;
    work.partPoint.x = 0;
    work.partPoint.y = 128;
    work.partPoint.z = 0;
    TransformPointByModelPart(data->owner, 7, &work.partPoint, &work.point);
    self->position.coordinates.x.value = work.point.x << 16;
    self->position.coordinates.y.value = work.point.y << 16;
    self->position.coordinates.z.value = work.point.z << 16;
}

/* 0x800F22A8 */
/* The child ring's data overlays the object's collision members. */
void UpdateSeraSweepingBeam_WithChildren(SceneObject *self)
{
    int result;
    SeraChildRingData *data = &((SeraSweepingBeamObject *)self)->work.seraChildRing;
    result = g_seraSweepingBeamStates[self->state](self, data);
    switch (result) {
        case 0:
            break;
        case 1:
            RemoveSeraSweepingBeamWithChildren(self, data);
            break;
    }
}

/* 0x800F57C4 */
void SeraSweepingBeam_FadeOutAndRemove(SceneObject *self)
{
    StripData *strip = STRIP_DATA(self);
    if ((signed char)strip->widthData.bytes.width > 0) {
        strip->widthData.bytes.width -= 2;
    } else {
        RemoveObject(self);
    }
    DrawSeraSweepingBeamStripHead(self);
    DrawSeraSweepingBeamStripSegments(self);
}

/* 0x800F59C0 */
void DrawSeraSweepingBeamStripSegments(SceneObject *self)
{
    EntityPosition savedPosition;
    PaddedShortVector point;
    ScreenPoint screenEnd;
    ScreenPoint screenStart;
    StripData *head = STRIP_DATA(self);
    int length;
    short startDepth;
    short endDepth;
    int startWidth;
    int endWidth;
    signed char segment;
    signed char segmentCount;
    uint32_t *bucket;
    uint32_t *packet;
    uint32_t *primitive;
    bucket = 0;
    endDepth = 0;
    startDepth = 0;
    length = -head->length;
    segmentCount = length / 128;
    if (length % 128 != 0) {
        segmentCount++;
    }
    savedPosition = self->position.coordinates;
    for (segment = 0; segment < segmentCount; segment++) {
        point.x = self->position.components.x.parts.units;
        point.y = self->position.components.y.parts.units;
        point.z = self->position.components.z.parts.units;
        TransformPlayerRenderVector(&point.x, &screenStart.x);
        startWidth = ProjectRenderVector(&point.x, (signed char)head->widthData.bytes.width, &startDepth);
        if (length > 128) {
            length -= 128;
            MoveEntityByRotation((EntityBody *)self, 0, 0, -2048);
            point.x = self->position.components.x.parts.units;
            point.y = self->position.components.y.parts.units;
            point.z = self->position.components.z.parts.units;
            TransformPlayerRenderVector(&point.x, &screenEnd.x);
            endWidth = ProjectRenderVector(&point.x, (signed char)head->widthData.bytes.width, &endDepth);
        } else {
            TransformPlayerRenderVector(&head->headX, &screenEnd.x);
            endWidth = ProjectRenderVector(&head->headX, (signed char)head->widthData.bytes.width, &endDepth);
        }
        if (endWidth == 0 || *(uint32_t *)&screenEnd == 0x80008000) {
            self->position.coordinates = savedPosition;
            return;
        }
        if (startWidth == 0 || *(uint32_t *)&screenStart == 0x80008000) {
            self->position.coordinates = savedPosition;
            return;
        }
        if (segment == 0) {
            bucket = &g_orderingTable[endDepth + startDepth >> 1];
        }

        /* Four quads, each a semi-transparent gouraud quad followed by its draw-mode packet. */
        primitive = g_nextPacket;
        ((POLY_G4 *)primitive)->x0 = screenStart.x;
        ((POLY_G4 *)primitive)->x1 = screenStart.x;
        ((POLY_G4 *)primitive)->x2 = screenEnd.x;
        ((POLY_G4 *)primitive)->x3 = screenEnd.x;
        ((POLY_G4 *)primitive)->y0 = screenStart.y;
        ((POLY_G4 *)primitive)->y1 = screenStart.y - startWidth;
        ((POLY_G4 *)primitive)->y2 = screenEnd.y;
        ((POLY_G4 *)primitive)->y3 = screenEnd.y - endWidth;
        PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 0) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 2) =
            g_seraSweepingBeamStripColors[self->variant * 2];
        PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 1) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 3) =
            g_seraSweepingBeamStripColors[self->variant * 2 + 1];
        ((PacketTag *)primitive)->bytes.length = 8;
        HOOK_QUAD_MADE_FROM(primitive, &screenStart, &screenEnd); /* frame interpolation */
        ((POLY_G4 *)primitive)->code = GPU_GOURAUD_QUAD_COLOR >> 24;
        ((POLY_G4 *)primitive)->code |= GPU_SEMI_TRANS;
        addPrims(bucket, primitive, primitive);
        primitive += GPU_PACKET_WORDS(POLY_G4);
        packet = primitive;
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        ((PacketTag *)primitive)->bytes.length = 1;
        primitive[1] = GPU_DRAW_MODE(0x20, 1, 0);
        addPrims(bucket, primitive, primitive);
        g_nextPacket = packet;

        primitive = g_nextPacket;
        ((POLY_G4 *)primitive)->x0 = screenStart.x;
        ((POLY_G4 *)primitive)->x1 = screenStart.x;
        ((POLY_G4 *)primitive)->x2 = screenEnd.x;
        ((POLY_G4 *)primitive)->x3 = screenEnd.x;
        ((POLY_G4 *)primitive)->y0 = startWidth + screenStart.y;
        ((POLY_G4 *)primitive)->y1 = screenStart.y;
        ((POLY_G4 *)primitive)->y2 = endWidth + screenEnd.y;
        ((POLY_G4 *)primitive)->y3 = screenEnd.y;
        PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 0) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 2) =
            g_seraSweepingBeamStripColors[self->variant * 2 + 1];
        PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 1) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 3) =
            g_seraSweepingBeamStripColors[self->variant * 2];
        ((PacketTag *)primitive)->bytes.length = 8;
        HOOK_QUAD_MADE_FROM(primitive, &screenStart, &screenEnd); /* frame interpolation */
        ((POLY_G4 *)primitive)->code = GPU_GOURAUD_QUAD_COLOR >> 24;
        ((POLY_G4 *)primitive)->code |= GPU_SEMI_TRANS;
        addPrims(bucket, primitive, primitive);
        primitive += GPU_PACKET_WORDS(POLY_G4);
        packet = primitive;
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        ((PacketTag *)primitive)->bytes.length = 1;
        primitive[1] = GPU_DRAW_MODE(0x20, 1, 0);
        addPrims(bucket, primitive, primitive);
        g_nextPacket = packet;

        primitive = g_nextPacket;
        ((POLY_G4 *)primitive)->x0 = startWidth + screenStart.x;
        ((POLY_G4 *)primitive)->x1 = screenStart.x;
        ((POLY_G4 *)primitive)->x2 = endWidth + screenEnd.x;
        ((POLY_G4 *)primitive)->x3 = screenEnd.x;
        ((POLY_G4 *)primitive)->y0 = screenStart.y;
        ((POLY_G4 *)primitive)->y1 = screenStart.y;
        ((POLY_G4 *)primitive)->y2 = screenEnd.y;
        ((POLY_G4 *)primitive)->y3 = screenEnd.y;
        PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 0) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 2) =
            g_seraSweepingBeamStripColors[self->variant * 2 + 1];
        PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 1) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 3) =
            g_seraSweepingBeamStripColors[self->variant * 2];
        ((PacketTag *)primitive)->bytes.length = 8;
        HOOK_QUAD_MADE_FROM(primitive, &screenStart, &screenEnd); /* frame interpolation */
        ((POLY_G4 *)primitive)->code = GPU_GOURAUD_QUAD_COLOR >> 24;
        ((POLY_G4 *)primitive)->code |= GPU_SEMI_TRANS;
        addPrims(bucket, primitive, primitive);
        primitive += GPU_PACKET_WORDS(POLY_G4);
        packet = primitive;
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        ((PacketTag *)primitive)->bytes.length = 1;
        primitive[1] = GPU_DRAW_MODE(0x20, 1, 0);
        addPrims(bucket, primitive, primitive);
        g_nextPacket = packet;

        primitive = g_nextPacket;
        ((POLY_G4 *)primitive)->x0 = screenStart.x;
        ((POLY_G4 *)primitive)->x1 = screenStart.x - startWidth;
        ((POLY_G4 *)primitive)->x2 = screenEnd.x;
        ((POLY_G4 *)primitive)->x3 = screenEnd.x - endWidth;
        ((POLY_G4 *)primitive)->y0 = screenStart.y;
        ((POLY_G4 *)primitive)->y1 = screenStart.y;
        ((POLY_G4 *)primitive)->y2 = screenEnd.y;
        ((POLY_G4 *)primitive)->y3 = screenEnd.y;
        PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 0) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 2) =
            g_seraSweepingBeamStripColors[self->variant * 2];
        PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 1) = PRIM_VERTEX_COLOR((POLY_G4 *)primitive, 3) =
            g_seraSweepingBeamStripColors[self->variant * 2 + 1];
        ((PacketTag *)primitive)->bytes.length = 8;
        HOOK_QUAD_MADE_FROM(primitive, &screenStart, &screenEnd); /* frame interpolation */
        ((POLY_G4 *)primitive)->code = GPU_GOURAUD_QUAD_COLOR >> 24;
        ((POLY_G4 *)primitive)->code |= GPU_SEMI_TRANS;
        addPrims(bucket, primitive, primitive);
        primitive += GPU_PACKET_WORDS(POLY_G4);
        packet = primitive;
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        ((PacketTag *)primitive)->bytes.length = 1;
        primitive[1] = GPU_DRAW_MODE(0x20, 1, 0);
        addPrims(bucket, primitive, primitive);
        g_nextPacket = packet;
    }
    self->position.coordinates = savedPosition;
}

FloorRemovedObjectStateFunc g_objectRemovedAtFloorStates[2] = {
    MissileObject_AimFromModelPart,
    MissileObject_FlySpinning,
};

/* 0x800F55C0 */
void SeraSweepingBeam_CalincaTundra_Init(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->state = 1;
    self->velocity.z = 8;
    self->spawnFlags |= 4;
    STRIP_DATA(self)->widthData.bytes.width = g_seraSweepingBeamWidths[self->variant];
}

extern SceneObjectFunc g_seraSweepingBeamCalincaTundraStates[];

/* 0x800F5584 */
void UpdateSeraSweepingBeam_CalincaTundra(SceneObject *self)
{
    ENTITY_HANDLER(self, g_seraSweepingBeamCalincaTundraStates, state)(self);
}

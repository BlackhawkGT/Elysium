#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "controller.h"
#include "controller_views.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_state_dispatch.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "items.h"
#include "libgpu.h"
#include "map_piece.h"
#include "math_macros.h"
#include "menu_data.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "object_removed_at_floor.h"
#include "packet_tags.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "screen_fade_tasks.h"
#include "sera_beam_colors.h"
#include "sera_beam_functions.h"
#include "sera_strip_drawing.h"
#include "sera_sweeping_beam.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

SpinningMissileStateFunc g_spinningMissileStates[2] = {
    SpinningMissile_AimFromModelPart,
    SpinningMissile_FlySpinning,
};

extern SceneObjectFunc g_seraSweepingBeamCalincaTundraStates[];

/* 0x800F2C74 */
void UpdateSpinningMissile(SceneObject *object)
{
    int result;
    result = g_spinningMissileStates[object->state](object, &object->data.spinningMissile);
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

/* 0x800F5818 */
void DrawSeraSweepingBeamStripHead(SceneObject *self)
{
    short visible = 0;
    EffectPosition savedPosition;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int length;
    uint32_t color;
    signed char i;
    StripData *head;
    EffectPacket *packet;
    color = g_seraSweepingBeamHeadColors[self->variant * 2];
    head = STRIP_DATA(self);
    savedPosition.x = self->position.components.x.value;
    savedPosition.y = self->position.components.y.value;
    savedPosition.z = self->position.components.z.value;
    length = -self->spawn.spawnSettings;
    head->headX = self->position.components.x.parts.units;
    head->headY = self->position.components.y.parts.units;
    head->headZ = self->position.components.z.parts.units;
    for (i = 0; i < 2; i++) {
        if (ProjectRenderVector(&head->headX, 8, &visible) != 0) {
            packet = (EffectPacket *)g_nextEffectPacket;
            packet->c = g_seraSweepingBeamHeadColors[self->variant * 2 + 1] | 0xf0000000;
            packet->mode = (color & 0xffffff) | 0x22000000;
            packet->xy = (uint16_t)self->position.components.x.parts.units |
                         ((uint32_t)self->position.components.y.parts.units << 16);
            packet->z = (uint16_t)self->position.components.z.parts.units;
            packet->tex = (signed char)head->widthData.bytes.width << 16;
            packet->tag = 0x4000;
            FIEffectPlace(packet, i, 0); /* frame interpolation */
            g_nextEffectPacket = (uint32_t *)(packet + 1);
        }
        head->headX = self->position.components.x.parts.units;
        head->headY = self->position.components.y.parts.units;
        head->headZ = self->position.components.z.parts.units;
        MoveEntityByRotation((struct EntityBody *)self, 0, 0, length << 4);
    }
    *(EffectPosition *)&self->position.coordinates = savedPosition;
    head->length = length;
}

/* All 3 state functions get the same child ring data. */
/* 0x800F2314 */
int SeraSweepingBeam_SpawnChildRing(SceneObject *self, SeraChildRingData *data)
{
    int i;
    SceneObject *segment;
    LongVector fromPlayer;
    EntityPosition target;
    Player *player;
    if (self->variant == 0) {
        for (i = 0; i < 24; i++) {
            segment = CreateStageObject();
            if (segment != 0) {
                segment->flags = 1;
                segment->type = 0x2b;
                segment->subtype = 0;
                segment->variant = i + 1;
                segment->spawnFlags |= 2;
                segment->rotation.roll = (i * 4096) / 24;
                data->children[i] = segment;
            } else {
                data->children[i] = 0;
            }
        }
        data->owner = self->spawn.owner;
        AttachSeraSweepingBeamToModelPart(self, data);
        player = &g_player;
        target.x.value = player->position.coordinates.x.value;
        target.y.value = 0;
        target.z.value = player->position.coordinates.z.value;
        self->rotation.pitch = (GetPitchTo(&self->position.coordinates, &target) - 2016) & ANGLE_MASK;
        self->rotation.heading = data->owner->rotation.heading;
        self->rotation.roll = 0;
        self->collisionShape = &g_seraSweepingBeamSpawnChildRingCollisionShape;
        self->entityCollision = 0;
        data->collision.flags = 0;
        fromPlayer = RotateVectorYXZ(&self->rotation, 0, 0, -79872);
        target.x.value = player->position.coordinates.x.value + fromPlayer.x;
        target.y.value = player->position.coordinates.y.value + fromPlayer.y;
        target.z.value = player->position.coordinates.z.value + fromPlayer.z;
        self->spawn.settings.spawnSetting4 =
            StartLoopingSoundAt(SOUND_SERA_SWEEPING_BEAM, (const EntityPosition *)&target, 0);
        self->state++;
        return 0;
    }
    if (AttachEntityModelDefault(self) != 0) {
        SetSecondaryMotionModeBits(self, 1, 1);
        self->scale.x = 1024;
        self->scale.y = 1024;
        self->scale.z = 1024;
        self->tint = ENTITY_TINT_HALF;
        self->state++;
    }
    return 2;
}

/* 0x800F292C */
int SeraSweepingBeam_TestBeamAgainstEntities(SceneObject *self, SeraChildRingData *beam)
{
    if (--beam->count != 0) {
        LongVector step;
        EntityPosition start;
        EntityPosition end;
        int i;
        int value;
        int visibleMask;
        SceneObject *segment;
        start = self->position.coordinates;
        step = RotateVectorYXZ(&self->rotation, 0, 0, -3328);
        value = g_frameCounter & 3;
        i = 0;
        start.x.value += (step.x * value) >> 2;
        start.y.value += (step.y * value) >> 2;
        start.z.value += (step.z * value) >> 2;
        visibleMask = ~ENTITY_VISIBLE;
        value = GetEntityCollisionGroup(self->index);
        for (; i < 24; i++) {
            segment = beam->children[i];
            if (segment != 0) {
                end.x.value = start.x.value + step.x;
                end.y.value = start.y.value + step.y;
                end.z.value = start.z.value + step.z;
                if (TestLineMapCollision(&end, &start, self->collisionShape, value) < 0) {
                    int j;
                    for (j = i; j < 24; j++) {
                        beam->children[j]->flags &= visibleMask;
                    }
                    break;
                }
                segment->flags |= ENTITY_VISIBLE;
                segment->position.coordinates = end;
                segment->rotation.pitch = self->rotation.pitch;
                segment->rotation.heading = self->rotation.heading;
                segment->rotation.roll += 80;
                segment->scale.x = beam->count << 7;
                segment->scale.y = beam->count << 7;
                start = end;
            }
        }
        return 0;
    }
    return 1;
}

/* 0x800F2508 */
int SeraSweepingBeam_SweepBeamTowardPlayer(SceneObject *self, SeraChildRingData *beam)
{
    LongVector step;
    EntityPosition start;
    EntityPosition end;
    short capsuleStart[3];
    short capsuleEnd[3];
    int value, i, j, collision;
    short pitch, pitchToPlayer;
    EntityBody *segment;
    EntityBody *owner;
    if (self->variant != 0) {
        return 2;
    }
    AttachSeraSweepingBeamToModelPart(self, beam);
    start = self->position.coordinates;
    end.x.value = g_player.position.components.x.value;
    end.y.value = 0;
    end.z.value = g_player.position.components.z.value;
    self->rotation.pitch--;
    pitch = self->rotation.pitch & ANGLE_MASK;
    pitchToPlayer = (GetPitchTo(&start, &end) - ANGLE_180) & ANGLE_MASK;
    if ((ABS(ShortestAngleDelta12(pitch, pitchToPlayer)) > 64 && *(signed char *)&g_player.airborne == 0) ||
        beam->owner->subPhase == 0) {
        owner = beam->owner;
        if (owner->subPhase != 0) {
            owner->subPhase = 3;
        }
        beam->count = 8;
        self->state++;
    }
    self->rotation.heading = beam->owner->rotation.heading;
    step = RotateVectorYXZ(&self->rotation, 0, 0, -3328);
    /* value holds the frame's quarter step, then the collision group. */
    value = g_frameCounter & 3;
    start.x.value += step.x * value >> 2;
    start.y.value += step.y * value >> 2;
    start.z.value += step.z * value >> 2;
    value = GetEntityCollisionGroup(self->index);
    for (i = 0; i < 24; i++) {
        segment = (EntityBody *)beam->children[i];
        if (segment != 0) {
            end.x.value = start.x.value + step.x;
            end.y.value = start.y.value + step.y;
            end.z.value = start.z.value + step.z;
            collision = TestLineMapCollision(&end, &start, self->collisionShape, value);
            if (collision < 0) {
                Model *blast;
                for (j = i; j < 24; j++) {
                    *(signed char *)&beam->children[j]->flags &= ~ENTITY_VISIBLE;
                }
                blast = CreateStageModel();
                if (blast != 0) {
                    blast->flags = 1;
                    blast->type = 0x61;
                    blast->subtype = 0;
                    blast->variant = 0;
                    blast->spawnFlags |= 6;
                    blast->position.components.x.value = end.x.value;
                    blast->position.components.y.value = 0;
                    blast->position.components.z.value = end.z.value;
                }
                break;
            }
            segment->flags |= ENTITY_VISIBLE;
            segment->position.coordinates = end;
            segment->rotation.pitch = self->rotation.pitch;
            segment->rotation.heading = self->rotation.heading;
            segment->rotation.roll += 80;
            capsuleStart[0] = (step.x >> 18) + start.x.parts.units;
            capsuleStart[1] = (step.y >> 18) + start.y.parts.units;
            capsuleStart[2] = (step.z >> 18) + start.z.parts.units;
            capsuleEnd[0] = end.x.parts.units;
            capsuleEnd[1] = end.y.parts.units;
            capsuleEnd[2] = end.z.parts.units;
            AddHitCapsule(capsuleStart, 16, capsuleEnd, 16, &beam->collision, (self->index << 24) | 0x601000,
                          g_entityStats[beam->owner->type]->attackDamage | HIT_ATTACK);
            start = end;
        }
    }
    MoveLoopingSound((signed char)self->spawn.settings.spawnSetting4, &end, 0);
    return 0;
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

/* 0x800F5584 */
void UpdateSeraSweepingBeam_CalincaTundra(SceneObject *self)
{
    ENTITY_HANDLER(self, g_seraSweepingBeamCalincaTundraStates, state)(self);
}

#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "debris_chunk_collision.h"
#include "debris_chunk_trail_work.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "libgpu.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "object_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "map_piece_functions.h"


extern ModelFunc g_debrisChunkStates[];

extern ModelFunc g_debrisChunkVariant1States[];

extern ModelFunc g_debrisChunkVariant2States[];

typedef struct {
    ShortVector scale;
    uint16_t tint;
} ScaleWithTint;

/* 0x800F6DD8 */
void DebrisChunk_AddRaisedHitSphere(Model *self)
{
    DebrisChunkData *hitResult = DEBRIS_CHUNK_DATA(self);
    hitResult->hit.flags = 0;
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units - 256;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts.x, &hitResult->hit,
                 ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0xc00050),
                 HIT_NO_DANGER_WARNING | HIT_ATTACK | 0xff000000);
}

/* 0x800F6C58 */
void DebrisChunk_BreakMapPieceOnSignal(Model *self)
{
    short cellX;
    short cellZ;
    cellX = (self->position.components.x.parts.units >> 9) + 64;
    cellZ = (self->position.components.z.parts.units >> 9) + 64;
    if ((short)GetMapCellPieceFlags(
            g_mapCells[g_mapCellCountX * (cellZ - g_mapCellMinZ) + (cellX - g_mapCellMinX)].attribute) == 0) {
        if (ReadAreaSignal(self->moveHeading, 0) == 0 || (DEBRIS_CHUNK_DATA(self)->hit.flags & HIT_BODY) == 0) {
            DebrisChunk_AddRaisedHitSphere(self);
            return;
        }
        SetMapPieceState(g_mapCells[g_mapCellCountX * (cellZ - g_mapCellMinZ) + (cellX - g_mapCellMinX)].attribute, 1);
        DebrisChunk_SpawnFallingChunks(self);
    }
    ENTITY_START_STATE(self, 2);
    DebrisChunk_AddRaisedHitSphere(self);
}

/* 0x800F6A98 */
void DebrisChunk_AddHitSphere(Model *self)
{
    DebrisChunkData *hitResult = DEBRIS_CHUNK_DATA(self);
    uint32_t flags, damage;
    hitResult->hit.x = self->previousPosition.x.parts.units;
    hitResult->hit.z = self->previousPosition.z.parts.units;
    hitResult->hit.flags = 0;
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    flags = (uint32_t)self->index << 24 | HIT_CLASS_ENEMY_ATTACK | HIT_NO_LOCK_ON | (int16_t)(self->scale.x >> 8);
    damage = self->spawn.settings.spawnSetting2 | 0xff980000;
    AddHitSphere(&g_workPoint.parts.x, &hitResult->hit, flags, damage);
}

/* 0x800F7170 */
void DebrisChunk_TraceOwnerTrail(Model *self)
{
    short i;
    DebrisChunkTrailWork *trail = DEBRIS_CHUNK_TRAIL(self);
    if ((self->spawn.owner->flags & ENTITY_ACTIVE) == 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    g_debrisChunkTrailSegment = 0;
    if (trail->firstPoint == trail->nextPoint) {
        if (++trail->firstPoint == 16) {
            trail->firstPoint = 0;
        }
    }
    trail->x[trail->nextPoint] = self->spawn.owner->position.components.x.parts.units;
    trail->y[trail->nextPoint] = self->spawn.owner->position.components.y.parts.units;
    trail->z[trail->nextPoint] = self->spawn.owner->position.components.z.parts.units;
    i = trail->nextPoint;
    if (++trail->nextPoint == 16) {
        trail->nextPoint = 0;
    }
    DebrisChunk_ProjectPoint(self, i, (uint16_t *)&g_debrisChunkTrailPrevPoint,
                             (uint16_t *)&g_debrisChunkTrailPrevDepth, &g_debrisChunkTrailPrevRadius);
    while (i-- != trail->firstPoint) {
        g_debrisChunkTrailSegment++;
        if (i < 0) {
            i = 15;
        }
        DebrisChunk_ProjectPoint(self, i, (uint16_t *)&g_debrisChunkTrailPoint, (uint16_t *)&g_debrisChunkTrailDepth,
                                 &g_debrisChunkTrailRadius);
        DebrisChunk_DrawTrailPolygons(self, i);
        CopyScreenPoint(&g_debrisChunkTrailPrevPoint, &g_debrisChunkTrailPoint); /* frame interpolation */
        g_debrisChunkTrailPrevDepth = g_debrisChunkTrailDepth;
        g_debrisChunkTrailPrevRadius = g_debrisChunkTrailRadius;
    }
}

/* 0x800F744C */
void DebrisChunk_DrawTrailPolygons(Model *owner, short pointIndex)
{
    uint32_t *ot;
    short i;
    short angle;
    int shade;
    POLY_G4 *packet;
    int offset;
    if (g_debrisChunkTrailRadius == 0) {
        return;
    }
    if ((g_debrisChunkTrailDepth < g_debrisChunkTrailPrevDepth ? g_debrisChunkTrailDepth
                                                               : g_debrisChunkTrailPrevDepth) < 48) {
        return;
    }
    if (*(uint32_t *)&g_debrisChunkTrailPoint == 0x80008000) {
        return;
    }
    ot = g_orderingTable + ((g_debrisChunkTrailDepth + g_debrisChunkTrailPrevDepth) >> 1);
    shade = (uint8_t)(72 - g_debrisChunkTrailSegment * 2);
    angle = (g_frameCounter & 0xf) << 2;
    packet = (POLY_G4 *)g_nextPacket;
    i = 0;
    do {
        if (i == 4) {
            angle = (angle + 8) & 0x3f;
        }
        if (i & 2) {
            if (i & 1) {
                offset = g_cosTable64[angle] * g_debrisChunkTrailRadius >> 12;
                packet->x0 = g_debrisChunkTrailPoint.x - offset;
                packet->x1 = g_debrisChunkTrailPoint.x;
                offset = g_cosTable64[angle] * g_debrisChunkTrailPrevRadius >> 12;
                packet->x2 = g_debrisChunkTrailPrevPoint.x - offset;
                packet->x3 = g_debrisChunkTrailPrevPoint.x;
                packet->y0 = g_debrisChunkTrailPoint.y - (g_sinTable64[angle] * g_debrisChunkTrailRadius >> 12);
                packet->y1 = g_debrisChunkTrailPoint.y;
                packet->y2 = g_debrisChunkTrailPrevPoint.y - (g_sinTable64[angle] * g_debrisChunkTrailPrevRadius >> 12);
                packet->y3 = g_debrisChunkTrailPrevPoint.y;
            } else {
                offset = g_cosTable64[angle] * g_debrisChunkTrailRadius >> 12;
                packet->x0 = offset + g_debrisChunkTrailPoint.x;
                packet->x1 = g_debrisChunkTrailPoint.x;
                offset = g_cosTable64[angle] * g_debrisChunkTrailPrevRadius >> 12;
                packet->x2 = offset + g_debrisChunkTrailPrevPoint.x;
                packet->x3 = g_debrisChunkTrailPrevPoint.x;
                packet->y0 = (g_sinTable64[angle] * g_debrisChunkTrailRadius >> 12) + g_debrisChunkTrailPoint.y;
                packet->y1 = g_debrisChunkTrailPoint.y;
                packet->y2 = (g_sinTable64[angle] * g_debrisChunkTrailPrevRadius >> 12) + g_debrisChunkTrailPrevPoint.y;
                packet->y3 = g_debrisChunkTrailPrevPoint.y;
            }
        } else {
            if (i & 1) {
                offset = g_cosTable64[angle] * g_debrisChunkTrailRadius >> 12;
                packet->y0 = g_debrisChunkTrailPoint.y - offset;
                packet->y1 = g_debrisChunkTrailPoint.y;
                offset = g_cosTable64[angle] * g_debrisChunkTrailPrevRadius >> 12;
                packet->y2 = g_debrisChunkTrailPrevPoint.y - offset;
                packet->y3 = g_debrisChunkTrailPrevPoint.y;
                packet->x0 = (g_sinTable64[angle] * g_debrisChunkTrailRadius >> 12) + g_debrisChunkTrailPoint.x;
                packet->x1 = g_debrisChunkTrailPoint.x;
                packet->x2 = (g_sinTable64[angle] * g_debrisChunkTrailPrevRadius >> 12) + g_debrisChunkTrailPrevPoint.x;
                packet->x3 = g_debrisChunkTrailPrevPoint.x;
            } else {
                offset = g_cosTable64[angle] * g_debrisChunkTrailRadius >> 12;
                packet->y0 = offset + g_debrisChunkTrailPoint.y;
                packet->y1 = g_debrisChunkTrailPoint.y;
                offset = g_cosTable64[angle] * g_debrisChunkTrailPrevRadius >> 12;
                packet->y2 = offset + g_debrisChunkTrailPrevPoint.y;
                packet->y3 = g_debrisChunkTrailPrevPoint.y;
                packet->x0 = g_debrisChunkTrailPoint.x - (g_sinTable64[angle] * g_debrisChunkTrailRadius >> 12);
                packet->x1 = g_debrisChunkTrailPoint.x;
                packet->x2 = g_debrisChunkTrailPrevPoint.x - (g_sinTable64[angle] * g_debrisChunkTrailPrevRadius >> 12);
                packet->x3 = g_debrisChunkTrailPrevPoint.x;
            }
        }
        PRIM_VERTEX_COLOR(packet, 0) = PRIM_VERTEX_COLOR(packet, 2) = 0x3030;
        PRIM_VERTEX_COLOR(packet, 1) = PRIM_VERTEX_COLOR(packet, 3) = shade;
        HOOK_QUAD_MADE_FROM(packet, &g_debrisChunkTrailPoint, &g_debrisChunkTrailPrevPoint); /* frame interpolation */
        setPolyG4(packet);
        setSemiTrans(packet, 1);
        addPrims(ot, packet, packet);
        packet++;
        i++;
    } while (i < 8);
    setDrawTPage(packet, 0, 1, 0x20);
    addPrims(ot, packet, packet);
    g_nextPacket = (uint32_t *)((DR_TPAGE *)packet + 1);
}

/* 0x800F6734 */
void UpdateDebrisChunk(Model *self)
{
    ENTITY_HANDLER(self, g_debrisChunkStates, state)(self);
}

/* 0x800F6770 */
void DebrisChunk_Init(Model *self)
{
    ScaleWithTint savedScale;
    uint32_t firstSeed;
    uint32_t secondSeed;
    savedScale = *(ScaleWithTint *)&self->scale;
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    *(uint32_t *)&self->scale = *(uint32_t *)&savedScale.scale;
    self->scale.z = savedScale.scale.z;
    self->flags |= ENTITY_VISIBLE;
    firstSeed = NEXT_RANDOM2();
    self->rotation.pitch = firstSeed & ANGLE_MASK;
    self->rotation.roll = (firstSeed >> 12) & ANGLE_MASK;
    secondSeed = NEXT_RANDOM2();
    self->pitchSpeed = (secondSeed & 0x3ff) - 511;
    self->turnSpeed = ((secondSeed >> 10) & 0x3ff) - 511;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = &g_debrisChunkCollisionBounds;
    self->entityCollision = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->moveHeading = 0;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F6B24 */
void DebrisChunk_SpawnSmokePuff(Model *self)
{
    Unit *puff;
    uint32_t seed;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->spawnFlags |= 5;
        puff->variant = 3;
        puff->position.x = self->position.components.x.parts.units;
        puff->position.y = self->position.components.y.parts.units;
        puff->position.z = self->position.components.z.parts.units;
        seed = NEXT_RANDOM2();
        puff->spawn.values.spawnValue = (self->scale.x >> 5) + (seed & 0x1f);
    }
}

/* 0x800F6E44 */
void DebrisChunk_SpawnFallingChunks(Model *self)
{
    Model *pieceModel;
    Unit *pieceUnit;
    short size;
    short headingStart;
    short i;
    uint32_t variantSeed;
    uint32_t firstSeed;
    uint32_t secondSeed;
    uint32_t thirdSeed;
    uint32_t puffSeed;
    int xOffset;
    int zOffset;
    headingStart = DEBRIS_CHUNK_DATA(self)->heading - ANGLE_45;
    for (i = 0; i < 4; i++) {
        pieceModel = CreateStageModel();
        if (pieceModel != 0) {
            pieceModel->flags = 1;
            pieceModel->type = 0x20;
            pieceModel->spawnFlags |= 2;
            variantSeed = NEXT_RANDOM2();
            pieceModel->variant = (variantSeed & 1) + 2;
            firstSeed = g_randomSeed;
            xOffset = ((firstSeed >> 1) & 0xff) - 128;
            pieceModel->position.components.x.value = (self->position.components.x.parts.units - xOffset) << 16;
            zOffset = ((firstSeed >> 9) & 0xff) - 128;
            pieceModel->position.components.z.value = (self->position.components.z.parts.units - zOffset) << 16;
            pieceModel->velocity.y = -1536 - ((firstSeed >> 18) & 0x3ff);
            secondSeed = NEXT_RANDOM2();
            pieceModel->velocity.z = -608 - (secondSeed & 0x1ff);
            size = pieceModel->scale.x = pieceModel->scale.y = pieceModel->scale.z = ((secondSeed >> 9) & 0x7ff) + 5120;
            pieceModel->position.components.y.value = (self->position.components.y.parts.units + -64 * (1 << i) +
                                                       ((secondSeed >> 20) & 0xf) - (short)(size >> 6))
                                                      << 16;
            pieceModel->acceleration.y = 192;
            thirdSeed = NEXT_RANDOM2();
            pieceModel->rotation.heading = ((thirdSeed & 0x3ff) + headingStart) & ANGLE_MASK;
            pieceModel->spawn.settings.spawnSetting = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        pieceUnit = CreateCommonUnit();
        if (pieceUnit != 0) {
            pieceUnit->flags = 1;
            pieceUnit->type = 0;
            pieceUnit->spawnFlags |= 5;
            pieceUnit->variant = 3;
            puffSeed = NEXT_RANDOM2();
            pieceUnit->position.x = self->position.components.x.parts.units + 128 - (puffSeed & 0xff);
            pieceUnit->position.y = self->position.components.y.parts.units - ((puffSeed >> 8) & 0xff);
            pieceUnit->position.z = self->position.components.z.parts.units + 128 - ((puffSeed >> 16) & 0xff);
            pieceUnit->spawn.values.spawnValue = ((puffSeed >> 24) & 0x1f) + 256;
        }
    }
}

/* 0x800F73A0 */
void DebrisChunk_ProjectPoint(Model *self, short pointIndex, uint16_t *screen, uint16_t *depth, int *size)
{
    int value;
    ResidualVector *work = &g_workPoint.parts;
    DebrisChunkTrailWork *points = DEBRIS_CHUNK_TRAIL(self);
    value = pointIndex;
    work->x = points->x[value];
    work->y = points->y[value];
    work->z = points->z[value];
    value = (g_cosTable64[g_debrisChunkTrailSegment] << 7) >> 12;
    TransformPlayerRenderVector(&g_workPoint.parts.x, screen);
    value = ProjectRenderVector(&g_workPoint.parts.x, value, (short *)depth);
    *size = value;
}

/* 0x800F68D0 */
void DebrisChunk_TumbleAndFall(Model *self)
{
    int mapHit;
    int halfSize;
    uint32_t collision;
    uint32_t bounds;
    EntityRotation angles;
    halfSize = self->scale.x >> 6;
    bounds = (-(uint32_t)halfSize & 0xffff) | ((uint32_t)halfSize << 16);
    g_debrisChunkCollisionShape = g_debrisChunkCollisionShapeY = g_debrisChunkCollisionShapeZ = bounds;
    if ((DEBRIS_CHUNK_DATA(self)->hit.flags & (HIT_FROM_PLAYER | HIT_TOUCH)) != 0) {
        ENTITY_START_STATE(self, 2);
        self->flags &= ~ENTITY_VISIBLE;
        DebrisChunk_SpawnSmokePuff(self);
        return;
    }
    self->rotation.pitch += self->pitchSpeed;
    self->rotation.roll += self->turnSpeed;
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 0) {
        self->spawn.settings.spawnSetting |= 2;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    mapHit = TestEntityMapCollision(self);
    if (mapHit < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((collision & COLLISION_FLOOR) != 0) {
            ENTITY_START_STATE(self, 2);
            self->flags &= ~ENTITY_VISIBLE;
            DebrisChunk_SpawnSmokePuff(self);
            return;
        }
        if ((signed char)self->spawn.settings.spawnSetting != 0) {
            ENTITY_START_STATE(self, 2);
            self->flags &= ~ENTITY_VISIBLE;
            DebrisChunk_SpawnSmokePuff(self);
            QueueMapPieceHit(mapHit, self->spawn.settings.spawnSetting2);
            return;
        }
        /* Only the heading is set; the other angles keep whatever was there. */
        angles.heading = self->rotation.heading;
        ReflectAnglesOnCollision(&angles, collision);
        self->rotation.heading = angles.heading;
    }
    if ((self->spawn.settings.spawnSetting & 1) != 0) {
        DebrisChunk_AddHitSphere(self);
    }
    if (++self->moveHeading >= 600) {
        ENTITY_START_STATE(self, 2);
        self->flags &= ~ENTITY_VISIBLE;
        DebrisChunk_SpawnSmokePuff(self);
    }
}

/* 0x800F6C04 */
void DebrisChunk_Variant1_Init(Model *self)
{
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->moveHeading = FindAreaSignal(0x20, 0x34, 1);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F6BC8 */
void UpdateDebrisChunk_Variant1(Model *self)
{
    ENTITY_HANDLER(self, g_debrisChunkVariant1States, state)(self);
}

/* 0x800F710C */
void DebrisChunk_Variant2_Init(Model *self)
{
    DebrisChunkTrailWork *trail;
    self->flags &= ~ENTITY_VISIBLE;
    trail = DEBRIS_CHUNK_TRAIL(self);
    trail->firstPoint = 0;
    trail->nextPoint = 1;
    trail->x[0] = self->spawn.owner->position.components.x.parts.units;
    trail->y[0] = self->spawn.owner->position.components.y.parts.units;
    trail->z[0] = self->spawn.owner->position.components.z.parts.units;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F70D0 */
void UpdateDebrisChunk_Variant2(Model *self)
{
    ENTITY_HANDLER(self, g_debrisChunkVariant2States, state)(self);
}

/* 0x800F6DB8 */
void DebrisChunk_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800F7380 */
void DebrisChunk_Remove2(Model *self)
{
    RemoveModel(self);
}

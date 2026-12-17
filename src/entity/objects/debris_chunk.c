#include "frame_counter.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "libgpu.h"
#include "map_piece.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "debris_chunk_trail_work.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "effect_functions.h"
#include "entity_dispatch.h"
#include "object_functions.h"
#include "map_piece_functions.h"


/* 0x800F6C04 */
void DebrisChunk_Variant1_Init(Model *self)
{
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->moveHeading = FindAreaSignal(0x20, 0x34, 1);
    ENTITY_START_STATE(self, 1);
}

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

extern ModelFunc g_debrisChunkStates[];

/* 0x800F6734 */
void UpdateDebrisChunk(Model *self)
{
    ENTITY_HANDLER(self, g_debrisChunkStates, state)(self);
}

extern ModelFunc g_debrisChunkVariant1States[];

/* 0x800F6BC8 */
void UpdateDebrisChunk_Variant1(Model *self)
{
    ENTITY_HANDLER(self, g_debrisChunkVariant1States, state)(self);
}

extern ModelFunc g_debrisChunkVariant2States[];

/* 0x800F70D0 */
void UpdateDebrisChunk_Variant2(Model *self)
{
    ENTITY_HANDLER(self, g_debrisChunkVariant2States, state)(self);
}

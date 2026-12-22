#include "collision_shape.h"
#include "debris_chunk_trail_work.h"
#include "effect_functions.h"
#include "entity_state_dispatch.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "state_tables.h"

void DebrisChunk_Remove2(struct Model *self);
void DebrisChunk_Init(Model *self);
void DebrisChunk_TumbleAndFall(Model *self);

/* 0x800FCE6C in DAT/ST1D01T.BIN */
ModelFunc g_debrisChunkStates[] = {
    DebrisChunk_Init,
    DebrisChunk_TumbleAndFall,
    RemoveModelState,
};

void DebrisChunk_Variant1_Init(Model *self);
void DebrisChunk_BreakMapPieceOnSignal(Model *self);
void DebrisChunk_Remove(Model *self);

/* 0x800FCE84 in DAT/ST1D01T.BIN */
ModelFunc g_debrisChunkVariant1States[] = {
    DebrisChunk_Variant1_Init,
    DebrisChunk_BreakMapPieceOnSignal,
    DebrisChunk_Remove,
};

void DebrisChunk_Variant2_Init(Model *self);

/* 0x800FCE90 in DAT/ST1D01T.BIN */
ModelFunc g_debrisChunkVariant2States[] = {
    DebrisChunk_Variant2_Init,
    DebrisChunk_TraceOwnerTrail,
    DebrisChunk_Remove2,
};

/* 0x800FD1D4 */
TrailPointXY g_debrisChunkTrailPrevPoint = { 0, 0 };

/* 0x800FD1D8 */
TrailPointXY g_debrisChunkTrailPoint = { 0, 0 };

/* 0x800FD1DC */
int16_t g_debrisChunkTrailPrevDepth = 0;

/* 0x800FD1DE */
int16_t g_debrisChunkTrailDepth = 0;

/* 0x800FD1E0 */
int g_debrisChunkTrailPrevRadius = 0;

/* 0x800FD1E4 */
int g_debrisChunkTrailRadius = 0;

/* 0x800FD1E8 */
uint16_t g_debrisChunkTrailSegment = 0;

/* 0x800FCE78 in DAT/ST1D01T.BIN */
CollisionShape g_debrisChunkCollisionBounds = { -64, 64, -64, 64, -64, 64 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_debris_chunk_data[] = {
    {"DAT/ST1D01T.BIN", &g_debrisChunkCollisionBounds, sizeof(g_debrisChunkCollisionBounds)},
    {"DAT/ST1D01T.BIN", &g_debrisChunkTrailDepth, sizeof(g_debrisChunkTrailDepth)},
    {"DAT/ST1D01T.BIN", &g_debrisChunkTrailPoint, sizeof(g_debrisChunkTrailPoint)},
    {"DAT/ST1D01T.BIN", &g_debrisChunkTrailPrevDepth, sizeof(g_debrisChunkTrailPrevDepth)},
    {"DAT/ST1D01T.BIN", &g_debrisChunkTrailPrevPoint, sizeof(g_debrisChunkTrailPrevPoint)},
    {"DAT/ST1D01T.BIN", &g_debrisChunkTrailPrevRadius, sizeof(g_debrisChunkTrailPrevRadius)},
    {"DAT/ST1D01T.BIN", &g_debrisChunkTrailRadius, sizeof(g_debrisChunkTrailRadius)},
    {"DAT/ST1D01T.BIN", &g_debrisChunkTrailSegment, sizeof(g_debrisChunkTrailSegment)},
    {"DAT/ST1DT.BIN", &g_debrisChunkCollisionBounds, sizeof(g_debrisChunkCollisionBounds)},
    {"DAT/ST1DT.BIN", &g_debrisChunkTrailDepth, sizeof(g_debrisChunkTrailDepth)},
    {"DAT/ST1DT.BIN", &g_debrisChunkTrailPoint, sizeof(g_debrisChunkTrailPoint)},
    {"DAT/ST1DT.BIN", &g_debrisChunkTrailPrevDepth, sizeof(g_debrisChunkTrailPrevDepth)},
    {"DAT/ST1DT.BIN", &g_debrisChunkTrailPrevPoint, sizeof(g_debrisChunkTrailPrevPoint)},
    {"DAT/ST1DT.BIN", &g_debrisChunkTrailPrevRadius, sizeof(g_debrisChunkTrailPrevRadius)},
    {"DAT/ST1DT.BIN", &g_debrisChunkTrailRadius, sizeof(g_debrisChunkTrailRadius)},
    {"DAT/ST1DT.BIN", &g_debrisChunkTrailSegment, sizeof(g_debrisChunkTrailSegment)},
    {"DAT/ST2DT.BIN", &g_debrisChunkCollisionBounds, sizeof(g_debrisChunkCollisionBounds)},
    {0},
};

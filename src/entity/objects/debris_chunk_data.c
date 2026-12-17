#include "effect_functions.h"
#include "entity_state_dispatch.h"
#include "game_functions.h"
#include "state_tables.h"
#include "debris_chunk_trail_work.h"
#include "handler_tables.h"
#include "scalar_types.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_debris_chunk_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkStates, sizeof(g_debrisChunkStates)},
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkTrailDepth, sizeof(g_debrisChunkTrailDepth)},
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkTrailPoint, sizeof(g_debrisChunkTrailPoint)},
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkTrailPrevDepth, sizeof(g_debrisChunkTrailPrevDepth)},
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkTrailPrevPoint, sizeof(g_debrisChunkTrailPrevPoint)},
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkTrailPrevRadius, sizeof(g_debrisChunkTrailPrevRadius)},
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkTrailRadius, sizeof(g_debrisChunkTrailRadius)},
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkTrailSegment, sizeof(g_debrisChunkTrailSegment)},
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkVariant1States, sizeof(g_debrisChunkVariant1States)},
    {"DAT/ST1D01T.BIN", (void *)&g_debrisChunkVariant2States, sizeof(g_debrisChunkVariant2States)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkStates, sizeof(g_debrisChunkStates)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkTrailDepth, sizeof(g_debrisChunkTrailDepth)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkTrailPoint, sizeof(g_debrisChunkTrailPoint)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkTrailPrevDepth, sizeof(g_debrisChunkTrailPrevDepth)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkTrailPrevPoint, sizeof(g_debrisChunkTrailPrevPoint)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkTrailPrevRadius, sizeof(g_debrisChunkTrailPrevRadius)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkTrailRadius, sizeof(g_debrisChunkTrailRadius)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkTrailSegment, sizeof(g_debrisChunkTrailSegment)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkVariant1States, sizeof(g_debrisChunkVariant1States)},
    {"DAT/ST1DT.BIN", (void *)&g_debrisChunkVariant2States, sizeof(g_debrisChunkVariant2States)},
    {"DAT/ST2DT.BIN", (void *)&g_debrisChunkStates, sizeof(g_debrisChunkStates)},
    {0},
};

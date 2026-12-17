#ifndef MML2_DEBRIS_CHUNK_TRAIL_WORK_H
#define MML2_DEBRIS_CHUNK_TRAIL_WORK_H

#include "entity.h"

/* The debris chunk's trail keeps sixteen points in a ring. */
typedef struct DebrisChunkTrailWork {
    int16_t firstPoint;
    int16_t nextPoint;
    int16_t x[16], y[16], z[16];
} DebrisChunkTrailWork;

#define DEBRIS_CHUNK_TRAIL(e) ((DebrisChunkTrailWork *)&(e)->rotation)

typedef struct TrailPointXY {
    int16_t x, y;
} TrailPointXY;

extern TrailPointXY g_debrisChunkTrailPrevPoint;
extern int g_debrisChunkTrailPrevRadius;
extern int16_t g_debrisChunkTrailPrevDepth;
extern uint16_t g_debrisChunkTrailSegment;
extern TrailPointXY g_debrisChunkTrailPoint;
extern int g_debrisChunkTrailRadius;
extern int16_t g_debrisChunkTrailDepth;

void DebrisChunk_ProjectPoint(Model *trail, short pointIndex, uint16_t *screen, uint16_t *depth, int *size);
void DebrisChunk_DrawTrailPolygons(Model *owner, short pointIndex);
void DebrisChunk_TraceOwnerTrail(Model *self);

#endif

#ifndef MML2_SCENE_PACKED_PROJECTION_H
#define MML2_SCENE_PACKED_PROJECTION_H

#include "entity.h"
#include "scalar_types.h"
#include "struct_copies.h"

typedef PaddedShortVector ScenePackedCoordinates;

typedef struct TrailScreenPoint {
    int16_t x, y;
} TrailScreenPoint;

/* Two screen points written into a GPU packet, each as one xy word. */
typedef union TrailScreenPair {
    TrailScreenPoint points[2];
    uint32_t xy[2];
    int16_t coordinates[4];
} TrailScreenPair;

typedef struct AttachedEntityWork {
    uint8_t state;
    uint8_t step;
    uint8_t phase;
    uint8_t subPhase;
    void *owner;
    ShortVector position;
    uint16_t part;
    TrailScreenPoint trail[4];
} AttachedEntityWork;

typedef union AttachedEntityData {
    Unit object;
    struct {
        uint8_t header[8];
        AttachedEntityWork work;
    } attachment;
} AttachedEntityData;

ScenePackedCoordinates GetAttachedEntityPosition(Unit *entity);

#endif

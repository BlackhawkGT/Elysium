#ifndef MML2_SERA_AFTER_FORBIDDEN_ISLAND_H
#define MML2_SERA_AFTER_FORBIDDEN_ISLAND_H

#include "entity.h"
#include "event_scene.h"
#include "scalar_types.h"

typedef struct SeraAfterForbiddenIslandData {
    FaceMotion face;
    Unit *light;
    uint8_t faceCues[2];
    uint8_t animationFrame;
    uint8_t unused[9];
} SeraAfterForbiddenIslandData;

#define SERA_AFTER_ISLAND_DATA(p) ((SeraAfterForbiddenIslandData *)(p))

#endif

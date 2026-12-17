#ifndef MML2_SCENE_GEOMETRY_PACKETS_H
#define MML2_SCENE_GEOMETRY_PACKETS_H

#include "scalar_types.h"
#include "libgte.h"
#include "shadow_queue.h"

/* One queued pulsing shape. The low byte of settings picks the shape, the next byte its colors, and the top half its
   size. */
typedef struct PulsingShape {
    uint32_t settings;
    SVECTOR position;
    SVECTOR angles;
} PulsingShape;

/* The two colors a pulsing shape fades between. */
typedef struct PulsingShapeColors {
    uint8_t first[4];
    uint8_t second[4];
} PulsingShapeColors;

/* A pulsing shape's rotation, copied from the shape as two words. */
typedef union PulsingShapeAngles {
    SVECTOR angles;
    struct {
        uint32_t xy, zpad;
    } words;
} PulsingShapeAngles;

extern PulsingShape g_pulsingShapes[64];
#define QUEUED_SHADOW_COUNT 64

extern QueuedShadow g_queuedShadows[QUEUED_SHADOW_COUNT];
extern uint32_t *g_pulsingShapeVertices[3];
extern PulsingShapeColors g_pulsingShapeColors[];

/* Fast memory that says where the next pulsing shape goes. */
typedef struct PulsingShapeQueue {
    PulsingShape *end;
} PulsingShapeQueue;

#define g_pulsingShapesEnd (*(PulsingShape **)FAST_MEMORY_POINTER(0x1F80006C))

#endif

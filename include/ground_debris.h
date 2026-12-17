#ifndef MML2_GROUND_DEBRIS_H
#define MML2_GROUND_DEBRIS_H

#include "entity.h"
#include "flat_triangle_drawing.h"

typedef struct GroundDebrisData {
    int16_t verticalSpeed;
    int16_t height;
    int16_t xVelocity[2];
    int16_t pointX[2];
    int16_t pointZ[2];
    int16_t zVelocity[2];
    uint8_t shape[2];
    uint8_t pitch;
    uint8_t yaw;
} GroundDebrisData;

/* The parts of GroundDebrisData that lie in the Unit's data. */
typedef struct GroundDebrisPoints {
    int16_t pointX[2];
    int16_t pointZ[2];
    int16_t zVelocity[2];
    uint8_t shape[2];
    uint8_t pitch;
    uint8_t yaw;
} GroundDebrisPoints;

/* A named view of the values that overlap the Unit's position and data. */
typedef union GroundDebrisUnit {
    Unit unit;
    struct {
        EntityHeader header;
        GroundDebrisData groundDebris;
    } debris;
} GroundDebrisUnit;

#define GROUND_DEBRIS(self) (((GroundDebrisUnit *)(self))->debris.groundDebris)

typedef struct GroundDebrisStyle {
    uint8_t step;
    uint8_t shape;
    int16_t verticalSpeed;
    int16_t scatterSpeed;
    uint8_t pitchStep;
    uint8_t yawStep;
} GroundDebrisStyle;

extern GroundDebrisStyle g_groundDebrisStyles[3];
extern DebrisShardCorner *g_groundDebrisShapes[3];
extern void (*g_groundDebrisSteps[2])(Unit *);

#endif

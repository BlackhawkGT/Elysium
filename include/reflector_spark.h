#ifndef MML2_REFLECTOR_SPARK_H
#define MML2_REFLECTOR_SPARK_H

#include "entity.h"

/* One of the twelve sparks a Reflector Arm shot throws off when it bounces. */
typedef struct ReflectorSpark {
    EntityRotation angles;
    int16_t length;
} ReflectorSpark;

#endif

#ifndef MML2_WOJIGAIRON_ROOT_ANGLES_H
#define MML2_WOJIGAIRON_ROOT_ANGLES_H
#include "entity.h"
#include "wojigairon.h"
extern void (*g_wojigaironStates[])(Actor *self);
typedef struct ModelRootAngles {
    uint16_t heading;
    uint16_t headTurn;
} ModelRootAngles;
#define g_modelRootAngles ((ModelRootAngles *)FAST_MEMORY(0x1F800100))
#endif

#ifndef MML2_BARRELL_OPENING_WORK_H
#define MML2_BARRELL_OPENING_WORK_H

#include "part_swap_sequence.h"
#include "scalar_types.h"

typedef struct BarrellOpeningWork {
    PartSwapSequence parts;
    uint8_t animationFlags;
    signed char animationPose;
    uint8_t animationFrame;
    uint8_t _0B[0x15];
} BarrellOpeningWork;

struct Actor;
struct EventScene;
typedef void (*BarrellSceneFunc)(struct Actor *self, BarrellOpeningWork *motion, struct EventScene *scene);

extern BarrellSceneFunc g_barrellOpeningPart1Scenes[];
extern BarrellSceneFunc g_reporterStage02Scripts[];

#endif

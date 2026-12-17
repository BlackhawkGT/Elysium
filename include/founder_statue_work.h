#ifndef MML2_FOUNDER_STATUE_WORK_H
#define MML2_FOUNDER_STATUE_WORK_H

#include "hit_record.h"

typedef struct FounderStatueWork {
    HitRecord hit;
    uint16_t flags;
    uint16_t unused;
} FounderStatueWork;
extern FounderStatueWork *g_founderStatueData;

#endif

#ifndef MML2_COMMON_UNIT_VIEWS_H
#define MML2_COMMON_UNIT_VIEWS_H

#include "common_unit_work.h"

typedef union ShiningLaserWorkData {
    ShiningLaserWork work;
    struct {
        uint8_t _00[0x10];
        uint32_t xy;
        uint16_t z;
        uint16_t pad;
    } sprite;
} ShiningLaserWorkData;

#define SHINING_LASER_WORK_DATA(work) ((ShiningLaserWorkData *)(work))

#endif

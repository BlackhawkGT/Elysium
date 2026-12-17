#ifndef MML2_RISING_SMOKE_PUFF_WORK_H
#define MML2_RISING_SMOKE_PUFF_WORK_H

#include "entity.h"
#include "scalar_types.h"

typedef struct RisingSmokePuffWork {
    int16_t height[8];
    uint8_t reservedHeight[8];
    int16_t timer[8];
    uint8_t reservedTimer[8];
    signed char ageLeft[8];
    uint8_t reservedAge[4];
    signed char riseSpeed[8];
    uint8_t reservedSpeed[4];
    signed char shade[8];
    uint8_t reservedShade[4];
    uint8_t phase;
} RisingSmokePuffWork;

typedef union RisingSmokePuffModel {
    Model model;
    struct {
        uint8_t _00[offsetof(Model, matrix)];
        RisingSmokePuffWork work;
    } smoke;
} RisingSmokePuffModel;

#endif

#ifndef MML2_DUST_PUFF_WORK_H
#define MML2_DUST_PUFF_WORK_H

#include "scalar_types.h"

typedef struct DustPuffSettings {
    uint32_t primaryColor;
    uint32_t secondaryColor;
    int16_t widthGrowth;
    uint16_t lifetime;
    int16_t xSpeed;
    int16_t ySpeed;
    int16_t initialForwardSpeed;
    int16_t speedStep;
} DustPuffSettings;

extern DustPuffSettings g_dustPuffSettings[33];

typedef struct DustPuffWork {
    DustPuffSettings *settings;
    int16_t xSpeed;
    int16_t ySpeed;
    int16_t forwardSpeed;
    int16_t speedStep;
    int16_t lifetime;
    int16_t age;
} DustPuffWork;
#define DUST_PUFF_DATA(e) ((DustPuffWork *)&(e)->data)

struct Unit;
typedef void (*DustPuffFunc)(struct Unit *self, DustPuffWork *work);

#endif

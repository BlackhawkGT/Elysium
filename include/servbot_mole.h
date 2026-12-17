#ifndef MML2_SERVBOT_MOLE_H
#define MML2_SERVBOT_MOLE_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct ServbotMoleData {
    HitRecord hit;
    union {
        uint16_t status;
        uint8_t statusLow;
    } statusData;
    uint16_t timer;
    int16_t headingToPlayer;
    uint16_t playerDistance;
    int16_t moveHeading;
    uint8_t _12[2];
    uint8_t servbotRemoved;
    uint8_t _15[0x0B];
} ServbotMoleData;
extern ServbotMoleData *g_servbotMoleData;

#endif

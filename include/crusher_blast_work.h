#ifndef MML2_CRUSHER_BLAST_WORK_H
#define MML2_CRUSHER_BLAST_WORK_H

#include "hit_record.h"
#include "scalar_types.h"

typedef struct CrusherBlastWork {
    HitRecord hit;
    uint8_t _08[8];
    int16_t attack;
    uint16_t weaponLevel;
    int16_t timeLeft;
    int16_t duration;
    int16_t style;
    int16_t _1A;
    int16_t targetRadius;
    int16_t radius;
    uint32_t _20;
    struct {
        int16_t pitch;
        int16_t heading;
        int16_t roll;
        int16_t unused;
    } orientations[3];
} CrusherBlastWork;

#endif

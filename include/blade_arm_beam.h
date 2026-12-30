#ifndef MML2_BLADE_ARM_BEAM_H
#define MML2_BLADE_ARM_BEAM_H

#include "struct_copies.h"

/* The Zet Saber's swing trail, with the last eight hilt positions and blade angles, newest at head. */
typedef struct ZetsabreTrail {
    uint16_t length;
    uint16_t attack;
    uint16_t size;
    uint16_t head;
    PaddedShortVector points[8];
    uint16_t pitch[8];
    uint16_t yaw[8];
} ZetsabreTrail;

void DrawZetsabreBeam(void *beam, ZetsabreTrail *trail);

#endif

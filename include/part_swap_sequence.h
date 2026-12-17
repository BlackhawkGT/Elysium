#ifndef MML2_PART_SWAP_SEQUENCE_H
#define MML2_PART_SWAP_SEQUENCE_H

#include "face_animation.h"

typedef struct {
    FaceStep **table;
    char set;
    char step;
    char timer;
    char done;
} PartSwapSequence;

#endif

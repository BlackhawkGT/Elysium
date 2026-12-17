#ifndef MML2_MODEL_PART_GROUP_H
#define MML2_MODEL_PART_GROUP_H

#include "scalar_types.h"
#include "player_struct.h"

typedef struct ModelPartGroup {
    EntityMatrix matrices[4];
    PartPosition positions[4];
    uint32_t scales[4];
#if POINTERS_ARE_8_BYTES
    uint8_t carPartsRoom[48]; /* the room the Gemeinschaft's car parts need with 8-byte pointers */
#endif
} ModelPartGroup;

#endif

#ifndef MML2_ATTACHED_FLAME_WORK_H
#define MML2_ATTACHED_FLAME_WORK_H

#include "scalar_types.h"

typedef struct AttachedFlameWork {
    struct {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad;
    } localPoint;
    struct EntityBody *owner;
    int16_t textureU;
    uint8_t mode;
    uint8_t _0F;
} AttachedFlameWork;

/* The Saul Kada Ruins B flame keeps only its texture scroll. */
typedef struct SaulKadaRuinsBFlameWork {
    uint8_t textureU;
} SaulKadaRuinsBFlameWork;

#define SAUL_KADA_RUINS_B_FLAME_DATA(e) ((SaulKadaRuinsBFlameWork *)&(e)->data)

#endif

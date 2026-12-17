#ifndef MML2_LOCK_ON_RETICLE_H
#define MML2_LOCK_ON_RETICLE_H

#include "scalar_types.h"

/* One light sprite of a lock-on reticle in the effect packet list. */
typedef struct ReticlePiece {
    uint32_t color;
    uint32_t outerColor;
    uint8_t innerSize;
    uint8_t size;
    uint8_t startAngle;
    uint8_t endAngle;
} ReticlePiece;

extern ReticlePiece g_specialWeaponReticlePieces[];

#endif

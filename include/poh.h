#ifndef MML2_POH_H
#define MML2_POH_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct PohData {
    HitRecord hit;
    uint8_t _08[8];
    uint32_t mapCollision;
    uint16_t partnerLink;
    int16_t goalHeading;
    int16_t timer;
    uint8_t status;
    signed char hitCount;
    uint8_t hitCapsuleStep;
    uint8_t areaSignal;
    uint8_t signalBits;
    uint8_t countdown;
} PohData;

#define POH_DATA(e) ((PohData *)&(e)->data)

/* PohData.status bits. */
#define POH_NO_HIT_CAPSULES 0x02
#define POH_IGNORES_DAMAGE 0x04
#define POH_STAGGERED 0x08
#define POH_NO_SHADOW 0x10
/* Set when the floor runs out and the fall starts; cleared on landing. No stagger meanwhile. */
#define POH_FALLING 0x20
/* Set within 64 of the player; it keeps its heading until 640 away. */
#define POH_PASSING_PLAYER 0x40

#endif

#ifndef MML2_ACTOR_DAMAGE_DATA_H
#define MML2_ACTOR_DAMAGE_DATA_H

#include "hit_record.h"

typedef struct ActorDamageData {
    HitRecord hits[2];
    uint8_t _10[0x0E];
    uint8_t hitStatus;
    uint8_t _1F;
} ActorDamageData;

#endif

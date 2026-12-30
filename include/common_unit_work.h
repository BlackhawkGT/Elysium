#ifndef MML2_COMMON_UNIT_WORK_H
#define MML2_COMMON_UNIT_WORK_H

#include "entity.h"
#include "scalar_types.h"

typedef struct ShiningLaserWork {
    uint16_t range;
    uint16_t attack;
    uint16_t level;
    uint16_t ringCount;
    uint16_t age;
    uint16_t soundTimer;
    uint16_t firing;
    uint16_t _0E;
    struct {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad;
    } position;
    EntityRotation rotation;
    int16_t pad;
    uint8_t spikeRadii[32];
    uint8_t spikeAngles[32];
} ShiningLaserWork;

/* A special weapon's drawing unit points at the weapon effect, or at the work that effect keeps in place of its
   matrix. */
typedef union WeaponUnitData {
    struct ParticleSet *vortex;
    struct ZetsabreTrail *trail;
    ShiningLaserWork *laser;
    struct Effect *shot;
} WeaponUnitData;

#define WEAPON_UNIT_DATA(e) ((WeaponUnitData *)&(e)->data)

#endif

#ifndef MML2_MACHINE_GUN_ARM_SHOT_WORK_H
#define MML2_MACHINE_GUN_ARM_SHOT_WORK_H
#include "entity.h"
typedef union MachineGunArmTrailUnit {
    Unit object;
    struct {
        uint8_t _00[offsetof(Unit, position.x)];
        uint32_t xy;
        uint32_t zAndExtra;
    } position;
} MachineGunArmTrailUnit;
#endif

#ifndef MML2_DRILL_ARM_SPIN_WORK_H
#define MML2_DRILL_ARM_SPIN_WORK_H

#include "entity.h"
#include "player_struct.h"

typedef struct DrillArmSpinWork {
    int16_t size;
    uint16_t unused;
    EntityBody *owner;
} DrillArmSpinWork;

typedef union DrillArmSpinModel {
    Model model;
    struct {
        uint8_t _00[offsetof(Model, rotation.pitch)];
        DrillArmSpinWork work;
    } spin;
} DrillArmSpinModel;

void DrawDrillArmSpin(void *unused, DrillArmSpinWork *data);

typedef void (*DrillArmSpinFunc)(Model *self, DrillArmSpinWork *data);
extern DrillArmSpinFunc g_drillArmSpinStates[];

#endif

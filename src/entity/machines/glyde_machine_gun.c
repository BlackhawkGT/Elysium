#include "entity.h"
#include "glyde_gun_functions.h"
#include "zimmerman_glyde_gun.h"

/* 0x800EFFC0 */
void GlydeMachineGun_StepGunTowardTarget(Actor *self)
{
    int current;
    int target;
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    current = data->gunPitch;
    target = data->targetPitch;
    if (target > current) {
        current += 16;
        if (current > target) {
            current = target;
        }
    } else {
        current -= 16;
        if (current < target) {
            current = target;
        }
    }
    data->gunPitch = current;
    current = data->gunTurn;
    target = data->targetTurn;
    if (target > current) {
        current += 16;
        if (current > target) {
            current = target;
        }
    } else {
        current -= 16;
        if (current < target) {
            current = target;
        }
    }
    data->gunTurn = current;
}

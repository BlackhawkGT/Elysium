#include "boss_functions.h"
#include "jagd_krabbe_turning.h"

/* 0x800ED118 */
void JagdKrabbe_TurnTowardAngleSlowly(struct Actor *self, uint32_t targetAngle)
{
    JagdKrabbe_TurnTowardAngle(self, targetAngle, 128, 2);
}

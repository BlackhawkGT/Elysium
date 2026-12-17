#include "entity.h"
#include "game_functions.h"

/* 0x80016C88 */
void StartCameraShakeAtShortPosition(int strength, int step, int nearRadius, uint32_t farRadius, short *position)
{
    EntityPosition fullPosition;

    fullPosition.x.value = position[0] << 16;
    fullPosition.y.value = position[1] << 16;
    fullPosition.z.value = position[2] << 16;
    StartCameraShakeAt(strength, step, nearRadius, farRadius, &fullPosition);
}

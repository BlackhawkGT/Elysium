#include "game_functions.h"
#include "entity.h"
#include "input_vibration.h"

/* 0x800473F0 */
void StartVibrationFromShortPoint(uint32_t smallMotor, uint32_t largeMotor, uint32_t nearDistance, uint32_t farDistance,
                                  const int16_t *position)
{
    EntityPosition converted;
    converted.x.value = position[0];
    converted.y.value = position[1];
    converted.z.value = position[2];
    StartVibrationFromPoint(smallMotor, largeMotor, nearDistance, farDistance, &converted);
}

#include "main_controllers.h"

/* 0x80011E00 */
void ResetBothControllersTapsAndRepeats(void)
{
    ResetControllerTapsAndRepeats(&g_controller0);
    ResetControllerTapsAndRepeats(&g_controller1);
}

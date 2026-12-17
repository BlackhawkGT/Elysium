#include "ps1_libds.h"
#include "main_disc_control_wait.h"

/* 0x8001AD88 */
int WaitAndSendDiscCommand(uint8_t command, uint8_t *parameters, uint8_t *result)
{
    uint8_t status[8];

    while (DsSync(0, status) == 0) {}
    while (DsControlB(command, parameters, result) == 0) {}
    return 0;
}

/* 0x8001ADF0 */

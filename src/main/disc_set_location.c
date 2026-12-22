#include "main_disc_set_location.h"
#include "ps1_libcd.h"
#include "ps1_libds.h"

/* 0x8001CEC0 */
void RestartDiscSectorRead(void)
{
    CdlLOC position;

    CdIntToPos(g_discReadState.currentSector, &position);
    DsCommand(DslSetloc, (uint8_t *)&position, RestartDiscReadCallback, -1);
}

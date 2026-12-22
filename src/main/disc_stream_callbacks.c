#include "main_disc_read_callback.h"
#include "main_disc_stream_callbacks.h"
#include "ps1_libds.h"

/* 0x8001CF00 */
void RestartDiscReadCallback(uint8_t interrupt, uint8_t *result)
{
    DsCommand(DslReadN, 0, StartDiscSectorRing, -1);
}

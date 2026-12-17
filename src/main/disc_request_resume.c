#include "ps1_libds.h"
#include "libds.h"
#include "main_disc_files.h"
#include "main_disc_queue_dispatch.h"
#include "main_runtime_helpers.h"
#include "main_state_words.h"
#include "main_tables.h"

/* 0x8001AD14 */
void ResumeDiscRequestWhenReady(DiscReadState *record)
{
    while (DsSystemStatus() != 1) {}
    CheckMainDisc();
    *(uint32_t *)&record->control = 0;
    record->state = g_currentDiscRequest->state;
    g_discRequestFlags &= ~DISC_DRIVE_BUSY;
}

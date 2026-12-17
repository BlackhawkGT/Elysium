#include "main_disc_queue.h"
#include "main_disc_queue_maintenance.h"

/* 0x8001AB18 */
void RunDiscPauseRequest(DiscReadState *record)
{
    PauseDisc();
    g_discRequestFlags &= ~DISC_SEEKING;
    ShiftDiscRequestQueue();
}

/* 0x8001AB58 */
void RunDiscStopRequest(DiscReadState *record)
{
    StopDisc();
    ShiftDiscRequestQueue();
}

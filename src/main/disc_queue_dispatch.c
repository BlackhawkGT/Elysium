#include "main_disc_queue_dispatch.h"
#include "main_disc_queue_maintenance.h"

/* 0x8001AB80 */
void RunDiscSoundRequest(DiscReadState *record)
{
    PlaySoundAlways(g_currentDiscRequest->fileIndex);
    ShiftDiscRequestQueue();
}

/* 0x8001ABB4 */
void RunDiscAudioFadeRequest(DiscReadState *record)
{
    MainDiscRequest *request = g_currentDiscRequest;

    QueueAudioCommand3(request->fileIndex, request->args.fade.step, request->args.fade.delay);
    ShiftDiscRequestQueue();
}

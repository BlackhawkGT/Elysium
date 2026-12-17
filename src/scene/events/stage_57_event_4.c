#include "staff_roll.h"

/* Queues the STAFF.BIN stream. */
/* 0x800E7650 */
void Stage57Event_StartPicturesAndMusic(EventScene *scene, AudioStreamState *stream)
{
    StaffRollData *data = STAFF_ROLL_DATA(scene);
    data->roll.picture = g_englishVoices ? g_staffRollPictures : g_staffRollPicturesJapanese;
    data->roll.brightness = 128;
    data->roll.fadeStepFlag = 0;
    QueueAudioStream(0);
    scene->cuePhase = 1;
}

#include "staff_roll_picture.h"

/* 0x800E76E0 */
void Stage57Event_ShowPicturesToMusic(EventScene *scene, AudioStreamState *stream)
{
    StaffRollData *data = STAFF_ROLL_DATA(scene);
    AudioStreamChannel *channel = &g_audioStreamState.channels[0];
    switch (scene->cueSubPhase) {
        case 0:
            data->roll.fadeStepFlag = 1;
            data->roll.brightness = 0;
            data->fadeFrames = 30;
            scene->cueSubPhase++;
        case 1:
            if (--data->fadeFrames == 0) {
                data->roll.brightness = 128;
                data->roll.fadeStepFlag = 1;
                data->fadeFrames = data->roll.picture->holdFrames;
                scene->cueSubPhase++;
            } else {
                data->roll.brightness = (30 - data->fadeFrames) * 128 / 30;
            }
            break;
        case 2:
            if (--data->fadeFrames == 0) {
                data->roll.fadeStepFlag = 1;
                data->fadeFrames = 30;
                data->roll.brightness = 128;
                scene->cueSubPhase++;
            }
            break;
        case 3:
            if (--data->fadeFrames == 0) {
                data->roll.brightness = 0;
                scene->cueSubPhase++;
            } else {
                data->roll.brightness = data->fadeFrames * 128 / 30;
            }
            break;
        case 4:
            if (STAFF_ROLL_CHANNEL_BEATS(channel) >= data->nextBeat) {
                data->nextBeat += data->roll.picture->duration;
                data->roll.picture++;
                scene->cueSubPhase = 0;
                if (data->roll.picture->overlay == -1) {
                    EVENT_START_CUE_PHASE(scene, 3);
                    data->roll.tintChange = 2;
                }
            }
            break;
    }
    Stage57EventDrawFadingImage(scene);
}

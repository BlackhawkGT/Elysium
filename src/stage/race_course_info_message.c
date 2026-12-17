#include "audio_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "message_ids.h"
#include "race_course_messages.h"
#include "race_state.h"
#include "stage_data.h"
#include "sound_names.h"

/* 0x800E8348 */
void RaceCourse_ShowInfoMessage(SmallEntity *course)
{
    switch (course->phase) {
        case 0:
            PlaySoundPanned(SOUND_MESSAGE_OPEN, 0, 0);
            ResetMessageBox(0, 1);
            OpenMessageBox(0, g_loadedMessages, (short)(g_raceCourseData->bestTimePlace + MESSAGE_RACE_RANKED_FIRST));
            ++course->phase;
            break;
        case 1:
            if (!GetMessageBoxStatus(0)) {
                course->step = 6;
                ENTITY_RESET_PHASE(course);
                return;
            }
    }
}

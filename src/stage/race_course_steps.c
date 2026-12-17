#include "game_globals.h"
#include "message_data.h"
#include "race_course_callbacks.h"
#include "race_state.h"
#include "stage_functions.h"

/* 0x800E78A4 */
void RaceCourse_RunStep(SmallEntity *self)
{
    g_raceCourseSteps[self->step](self);
    g_messageValue = g_currentRace->time;
}

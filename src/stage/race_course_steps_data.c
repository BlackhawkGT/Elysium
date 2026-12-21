#include "race_course_callbacks.h"
#include "race_course_messages.h"
#include "state_tables.h"

void RaceCourse_ShowStartMenu(SmallEntity *course);
void RaceCourse_StartRace(SmallEntity *race);
void RaceCourse_RunRace(SmallEntity *self);
void RaceCourse_FinishRace(SmallEntity *race);
void RaceCourse_TimeUpOrWrongWay(SmallEntity *race);
void WarpPlayerToSpawnPoint(SmallEntity *race);
void RaceCourse_Exit(SmallEntity *race);

/* 0x800E9B48 in DAT/ST59T.BIN */
SmallEntityFunc g_raceCourseSteps[] = {
    RaceCourse_ShowStartMenu,    RaceCourse_StartRace,       RaceCourse_RunRace,     RaceCourse_FinishRace,
    RaceCourse_TimeUpOrWrongWay, RaceCourse_ShowInfoMessage, WarpPlayerToSpawnPoint, RaceCourse_Exit,
};

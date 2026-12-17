#ifndef MML2_RACE_COURSE_CALLBACKS_H
#define MML2_RACE_COURSE_CALLBACKS_H

#include "callbacks.h"
#include "entity.h"
#include "state_tables.h"

extern SmallEntityFunc *g_raceCourseStates[4];
extern SmallEntityFunc g_raceCourseSteps[8];

void UpdateRaceCourse(SmallEntity *course);

void UpdatePlayerOnSpecialCellFlag(SmallEntity *self);
void WarpPlayerToSpawnPoint(SmallEntity *race);

#endif

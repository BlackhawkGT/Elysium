#ifndef MML2_STAFF_ROLL_STEPS_H
#define MML2_STAFF_ROLL_STEPS_H

#include "scene_event_steps.h"

extern EventSceneStepFunc g_staffRollSteps[3];
void PlayStage57Event(EventScene *scene);
void Stage57Event_StartStaffRoll(EventScene *scene);
void Stage57Event_RunStaffRoll(EventScene *scene);

#endif

#ifndef MML2_MAIN_FUNCTIONS_H
#define MML2_MAIN_FUNCTIONS_H

#include "entity.h"
#include "gameplay_state.h"
#include "main_records.h"
#include "game_globals.h"
#include "camera_views.h"
#include "scalar_types.h"
#include "main_display_state.h"

void SuspendTask(unsigned int index);
void ResumeTask(unsigned int index);
void SetCameraMode(int mode);

#endif

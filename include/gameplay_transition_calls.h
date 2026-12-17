#ifndef MML2_GAMEPLAY_TRANSITION_CALLS_H
#define MML2_GAMEPLAY_TRANSITION_CALLS_H
#include "gameplay_transition.h"
#include "game_globals.h"
#include "game_macros.h"
#include "flag_names.h"
#include "random.h"
#include "main_tables.h"
#include "main_flow_boot.h"
#include "main_video.h"
#include "player_functions.h"
#include "audio_functions.h"
#include "world_disc_files.h"
void RefreshSceneDatSelection(void);
void BeginRecordedInputPlayback(void);
void QueueStageFiles(int stage);
void ResetHud(void);
#endif

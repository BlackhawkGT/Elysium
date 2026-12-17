#ifndef MML2_GAME_BIN_FLAGS_H
#define MML2_GAME_BIN_FLAGS_H

#include "scalar_types.h"

#define g_sceneCommandFlags (g_eventScene.flags)
extern uint8_t g_gameFlags[0x120];

void ToggleSceneCommandPauseFlag(void);
void ClearInitialSceneCommandState(void);

#include "game_globals.h"
#endif

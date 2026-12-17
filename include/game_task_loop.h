#ifndef MML2_GAME_TASK_LOOP_H
#define MML2_GAME_TASK_LOOP_H

#include "gameplay_state.h"
#include "main_flow_functions.h"
#include "state_tables.h"

extern void (*g_gameplayStates[9])(GameplayState *gameplay);

void ResetEntityPools(int mode);
void ResetSceneGeometryPacketArena(void);
void InitializeCameraState(void);
void LoadGameFlags(int restore);
void ResetAutoNav(int restore);
void LoadVisitedMapCells(int restore);
void InitializePlayerState(int restore);
void GameplayStateInitialize(GameplayState *gameplay);
/* 0x8005158C: empty, though its callers pass an argument. */
void AudioSequenceNoop(int restore);

void UpdateRecordedInputPlayback(void);
void FreeRemovedEntities(void);
void UpdateGameplayTaskControl(void);

#endif

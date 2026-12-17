#ifndef MML2_GAMEPLAY_RUNTIME_STATE_H
#define MML2_GAMEPLAY_RUNTIME_STATE_H
#include "save_state_views.h"
#include "stage_shared_values.h"
typedef struct GameplayRuntimeState {
    SaveGameplayState save;
    StageSharedValues stage;
} GameplayRuntimeState;
extern GameplayRuntimeState g_gameplayMemory;

#define g_saveGameplayState (g_gameplayMemory.save)
#define g_stageSharedValues (g_gameplayMemory.stage)
#define g_pokteRepairCost (g_stageSharedValues.pokteVillage.repairCost)
#endif

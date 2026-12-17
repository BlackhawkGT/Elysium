#include "game_task_loop.h"
#include "gameplay_active.h"
#include "state_tables.h"

void GameplayStateLoadStage(GameplayState *gameplay);
void GameplayStateEnterArea(GameplayState *gameplay);
void GameplayStateMenuOverlay(GameplayState *gameplay);
void GameplayStateSubScreen(GameplayState *gameplay);
void GameplayStateQuitDiggerTest(GameplayState *gameplay);
void GameplayStateQuitRace(GameplayState *gameplay);
void GameplayStateDefeated(GameplayState *gameplay);

/* 0x800DB7B0 */
void (*g_gameplayStates[])(GameplayState *gameplay) = {
    GameplayStateInitialize,     GameplayStateLoadStage,   GameplayStateEnterArea,
    GameplayStateActive,         GameplayStateMenuOverlay, GameplayStateSubScreen,
    GameplayStateQuitDiggerTest, GameplayStateQuitRace,    GameplayStateDefeated,
};

#include "player_struct.h"
#include "state_tables.h"

void StartPlayerControl(Player *player);
void UpdatePlayerFreeState(Player *player);
void MoveDefeatedPlayer(Player *player);
void UpdatePlayerEventState(Player *player);

/* 0x800DC5A4 */
PlayerStateFunc g_playerStates[] = {
    StartPlayerControl,
    UpdatePlayerFreeState,
    MoveDefeatedPlayer,
    UpdatePlayerEventState,
};

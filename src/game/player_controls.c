#include "game_bin_functions.h"
#include "game_globals.h"
#include "player_struct.h"

/* 0x800C1128 */
void RestoreSceneControlLock(void)
{
    g_player.controlLock = g_savedSceneControlLock;
}

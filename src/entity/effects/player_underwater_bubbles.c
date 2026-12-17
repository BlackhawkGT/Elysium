#include "game_globals.h"
#include "player_underwater_bubbles.h"
#include "random.h"

/* 0x800F74D0 */
void SpawnUnderwaterBubblesOnPlayer(SmallEntity *spawner)
{
    unsigned seed;
    if (g_playerAction == 0xe || g_playerAction == 0xf || g_eventSceneFlags || !*(signed char *)&g_player.underwater)
        return;
    seed = NEXT_RANDOM2();
    if (!(seed & 0x3f))
        SpawnAttachedUnderwaterBubbles(&g_player);
}

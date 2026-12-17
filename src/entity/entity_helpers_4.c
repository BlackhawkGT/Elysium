#include "game_globals.h"
#include "player.h"
#include "scalar_types.h"

/* 0x800EF170 */
int IsPlayerStandingOnEntity(const void *entity)
{
    Player *player = &g_player;
    /* Compares the addresses without their memory segment bits. */
    if (player->onEntity && (((uintptr_t)player->groundEntity & 0x1fffff) == ((uintptr_t)entity & 0x1fffff)))
        return 1;
    return 0;
}

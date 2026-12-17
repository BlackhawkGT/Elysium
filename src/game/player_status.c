#include "game_globals.h"
#include "game_player_status.h"
#include "player_struct.h"
#include "flag_names.h"

/* 0x800CDBE4 */
void ReleasePlayerFromEvent(void)
{
    PLAYER_START_STATE(&g_player, PLAYER_STATE_FREE);
}

/* 0x800C3A1C */
void ResetPlayerInputMotionFlags(void)
{
    Player *player = &g_player;

    player->hiddenParts = 0;
    player->beingPulled = 0;
    player->maxSinkDepth = 0;
    player->slipping = 0;
    player->underwater = 0;
    player->drag = 0;
    player->status &= PLAYER_STATUSES | PLAYER_STATUS_EFFECTS_SHOWN | PLAYER_EFFECTS_CONTINUE;
}

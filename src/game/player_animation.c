#include "game_globals.h"
#include "game_player_animation.h"
#include "player_struct.h"

/* 0x800B0490 */
void ResetPlayerTransientState(void)
{
    Player *player = &g_player;

    player->status = 0;
    player->statusTimers[0] = 0;
    player->statusTimers[1] = 0;
    player->statusTimers[2] = 0;
    player->statusTimers[3] = 0;
    player->life = player->maxLife;
}

/* 0x800CDBF4 */
void RequestPlayerAnimation(int animation, int frame, int restartAnimation)
{
    Player *player = &g_player;

    player->requestedAnimation = animation;
    player->requestedAnimationFrame = frame;
    if (restartAnimation)
        player->previousAnimation = 0xFF;
}

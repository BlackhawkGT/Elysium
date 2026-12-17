#include "entity.h"
#include "game_globals.h"

/* 0x800E9320 */
int Jakko_FollowPlayerHeight(Actor *self)
{
    int heightDifference;
    int step;
    short height;
    height = self->position.components.y.parts.units;
    heightDifference = g_playerPosYHigh16 - height;
    step = heightDifference >> 3;
    if (step > 32) {
        step = 32;
    }
    if (step < -32) {
        step = -32;
    }
    height += step;
    self->position.components.y.parts.units = height;
    return heightDifference;
}

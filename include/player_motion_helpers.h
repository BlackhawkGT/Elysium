#ifndef MML2_PLAYER_MOTION_HELPERS_H
#define MML2_PLAYER_MOTION_HELPERS_H

struct Player;

int CheckDoorTriggers(struct Player *player);
void EasePlayerLeanAndTwist(struct Player *player);
void ApplyPlayerStatusDamage(struct Player *player);

#endif

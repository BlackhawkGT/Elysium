#ifndef MML2_PLAYER_TARGETING_H
#define MML2_PLAYER_TARGETING_H

struct Player;
struct EntityBody;

int IsTargetInLockOnArc(struct Player *seeker, struct EntityBody *target, short angle, int range);

#endif

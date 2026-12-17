#ifndef MML2_PLAYER_TURN_H
#define MML2_PLAYER_TURN_H

struct Player;

unsigned int TurnPlayerWithStick(struct Player *player, int acceleration, int maxSpeed, int softness);
unsigned int AcceleratePlayerTurn(struct Player *player, int acceleration, int maxSpeed, int direction);
unsigned int SteerPlayerWithStickAndAnimate(struct Player *player, int acceleration, int maxSpeed, int animate);
unsigned int SteerPlayerWithStick(struct Player *player, int acceleration, int maxSpeed);

#endif

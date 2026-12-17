#ifndef MML2_PLAYER_WEAPONS_H
#define MML2_PLAYER_WEAPONS_H

#include "scalar_types.h"

struct Player;
uint32_t TryStartPlayerFirePose(struct Player *player, uint16_t pose, short mode, short weaponSetting);

#endif

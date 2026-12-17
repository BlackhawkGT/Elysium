#ifndef MML2_CALBANIA_BATTLE_SCENE_H
#define MML2_CALBANIA_BATTLE_SCENE_H

#include "position_spot.h"

extern PositionSpot g_calbaniaEvent26ExplosionSpots[15];
void CalbaniaEvent26_SpawnExplosion(int spot);
void CalbaniaEvent26_SpawnSmoke(int spot);
void MovePlayerBackToFloor(void);

#endif

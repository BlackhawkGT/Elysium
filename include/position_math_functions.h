#ifndef MML2_POSITION_MATH_FUNCTIONS_H
#define MML2_POSITION_MATH_FUNCTIONS_H

#include "ps1_libgte.h"
#include "entity.h"
#include "struct_copies.h"

uint32_t AddZenny(int amount);
int GetDistance3DShort(ShortVector *a, ShortVector *b);
int GetDistance2D(short *target, short *from);
int GetAngleTo2D(short *target, short *from);
int GetHeadingToSpawner(Actor *entity, PaddedShortVector *spawnerSpot);
int GetEntityPartPosition(uint32_t handle, uint32_t part, uint16_t *position);
void MovePositionByRotation(EntityPosition *position, EntityRotation *angles, int localX, int localY, int localZ);
void MoveShortPositionByRotation(short *position, EntityRotation *angles, int localX, int localY, int localZ);

#endif

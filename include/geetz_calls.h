#ifndef MML2_GEETZ_CALLS_H
#define MML2_GEETZ_CALLS_H

#include "scalar_types.h"

struct Actor;
struct EntityBody;

void StepAngleToward(short *angle, short target, short speed);

void Geetz_SpawnObjectFromSidePart(struct Actor *self, int side);
void Geetz_SpawnWingShot(struct Actor *self, int side);
void GeetzBattle_SpawnGroundShockwaveAtPoint(struct Actor *self, int side);

void GeetzBattle_TurnPitchToward(struct Actor *self, short target, short speed);
void GeetzBattle_TurnRollToward(struct Actor *self, short target, short speed);
void GeetzBattle_TurnYawToward(struct Actor *self, short target, short speed);
void GeetzBattle_FireFromSideParts(struct Actor *self);
void GeetzBattle_FireGroundShockwaveBarrage(struct Actor *self);
void GeetzBattle_ShowRandomMessage(struct Actor *self);
void GeetzBattle_FireFlameSpray(struct Actor *self);
void Geetz_SpawnPartSmoke(struct EntityBody *owner, uint8_t statsRow);

#endif

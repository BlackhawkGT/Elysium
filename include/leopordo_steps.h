#ifndef MML2_LEOPORDO_STEPS_H
#define MML2_LEOPORDO_STEPS_H

#include "entity.h"
#include "state_tables.h"
#include "single_hit_damage.h"

#define TANK_LOB_SHOT 0x01
#define TANK_RECOIL 0x02
#define TANK_IGNORES_DAMAGE 0x8
#define TANK_FIRE_SHOT 0x10
#define TANK_NO_LOCK_ON 0x20
#define TANK_NO_RIDING 0x40
#define TANK_NO_HIT_SPHERE 0x80
#define TANK_IGNORES_SLOPE 0x4
#define BONNE_TANK_HIT_WALL 0x2

extern ActorFunc g_leopordoSteps[8];
extern ActorFunc g_leopordoVariants[1];
extern uint8_t g_leopordoModels[8];
extern CollisionShape g_leopordoCollisionShape[2];
void Leopordo_DieOnce(Actor *self);
void Leopordo_Die(Actor *self);
void Leopordo_TurnTowardPlayerByMode(Actor *self);
uint32_t Leopordo_MoveAndFollowGround(Actor *self);
void TurnTowardTargetAngles(Actor *self);
int Leopordo_GetGroundPitch(Actor *self, int searchFloor);
int Leopordo_GetGroundRoll(Actor *self, int searchFloor);

void BonneTank_IdleUntilPlayerNear(Actor *self);
void SpawnTankTreadEffectsAt(int x, int y, int z);

#endif

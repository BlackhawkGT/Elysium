#ifndef MML2_ENTITY_HELPERS_H
#define MML2_ENTITY_HELPERS_H

#include "scalar_types.h"

struct Actor;
struct EntityPosition;
struct Model;
struct SceneObject;
struct Unit;

int Blitzkrieg_IsPlayerNearOrOffFloor(void *self);
void Blitzkrieg_ThrowAtPlayer(struct Actor *self);
void BolaShared_SpawnDustPuff(struct Actor *self, int angle, uint8_t variant);
void DrillBon_LaunchArcTowardActor(struct Actor *self);
void HoverGustaffLockOn_DrawSpinningSprites(struct SceneObject *self);
struct Model *MatrixBatteryShell_SpawnAttachedSmokeTrail(void *owner);
unsigned Mutti_SpawnDamagedShipSmoke(struct Model *self, uint16_t *placement);

void RemoveActorState(struct Actor *self);
void UpdateSpinningStarFlash(struct Unit *self);
void StartWithRandomDrift(struct Unit *flash);

void AddBlitzkriegHitShapes(struct Actor *self, int mode);
void Blitzkrieg_ChooseNextMove(struct Actor *self);
void Blitzkrieg_ChooseStateFromPlayer(struct Actor *self);
void Blitzkrieg_MoveWithSharedLevel(struct Actor *self);
void Blitzkrieg_SpawnMessageTrigger(uint16_t spawnValue);
unsigned int Blitzkrieg_TakeDamage(struct Actor *self);
int TurnEntityTowardPoint(struct Actor *self, const struct EntityPosition *point, int turnSpeed);
void Wojigairon_TurnHeadTowardPlayer(struct Actor *self);
void Wojigairon_AimPitchAtPlayer(struct Actor *self);
void Wojigairon_EaseRotationToZero(struct Actor *self);
signed char Wojigairon_IsTargetBehind(struct Actor *self, const struct EntityPosition *target, int unusedThreshold);

#endif

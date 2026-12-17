#ifndef MML2_JOHNNY_DEFENSE_PLATFORM_FUNCTIONS_H
#define MML2_JOHNNY_DEFENSE_PLATFORM_FUNCTIONS_H

#include "entity.h"
#include "johnny_defense_platform_data.h"

int Johnny_DefensePlatform_FindNearestPoint(Actor *self);
void Johnny_DefensePlatform_SetPathPoint(JohnnyDefensePlatformData *data, int variant, int pointNumber);
extern int g_johnnyDefensePlatformCryIntervals[16];
void Johnny_DefensePlatform_HoldWhileLifted(Actor *self);
void Johnny_DefensePlatform_TumbleAndBounce(Actor *self);
int Johnny_DefensePlatform_TakeDamage(Actor *self);
Model *Johnny_DefensePlatform_GetLinkedModel(Actor *self);
int Johnny_DefensePlatform_IsLinkedModelAwayFromPlayer(Actor *self, JohnnyDefensePlatformData *unusedData);
uint32_t Johnny_DefensePlatform_FindCrateToCarry(Actor *self);
uint32_t Johnny_DefensePlatform_MoveWithCollision(Actor *self);
SceneObject *Johnny_DefensePlatform_SpawnDamagingParticles(Actor *self);
void Johnny_DefensePlatform_TurnDamagingParticles(int objectHandle, int heading);
void Johnny_DefensePlatform_LowerReputation(Actor *self);

#endif

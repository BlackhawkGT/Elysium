#ifndef MML2_SERVBOT_HELPERS_H
#define MML2_SERVBOT_HELPERS_H

#include "entity.h"

struct FaceCue;
struct ServbotData;

int GetActorDistanceToPointXZ(Actor *self, EntityPosition *point);
void Servbot_TurnTowardPlayer(Actor *self);
uint32_t Servbot_CheckHit(Actor *self);
void Servbot_SteerByMode(Actor *self);
void Servbot_Shooter_TurnTowardPlayer(Actor *self);
void Servbot_Ending_PlayCuedMotion(Actor *self, struct FaceCue *cues);
void Tron_Pokte_Variant1_SpawnDustPuffAt(uint16_t *position, int angle, uint8_t variant);
void Servbot_TiltTowardTargetHeight(struct Actor *self, struct ServbotData *data, short *target);

#endif

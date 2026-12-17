#ifndef MML2_GALGALFUMMI_STEP_CALLS_H
#define MML2_GALGALFUMMI_STEP_CALLS_H

#include "entity.h"
#include "state_tables.h"

#define GALGALFUMMI_FRONT_EXPOSED 0x40
#define GALGALFUMMI_HOLDING_ENTITY 0x200

void Galgalfummi_LaunchStageObjectFromPart(Actor *self);
void Galgalfummi_SpawnTongue(Actor *self);
void Galgalfummi_SpawnExplosionRandomly(Actor *self);
void Galgalfummi_SpawnExplosion(Actor *self);
void Galgalfummi_TakeDamage(Actor *self);
void Galgalfummi_CheckDamage(Actor *self);
void Galgalfummi_AttachLinkedEntityToPart(Actor *self);

extern ActorFunc g_galgalfummiFightSteps[];

#endif

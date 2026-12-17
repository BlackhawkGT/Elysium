#ifndef MML2_BONNE_DRACHE_STATE_CALLS_H
#define MML2_BONNE_DRACHE_STATE_CALLS_H

#include "entity.h"
#include "drache_ships.h"

extern void (*g_bonneDracheSaulKadaSteps[])(Model *self);
int BonneDrache_TakeDamage(Model *self);
void BonneDrache_SaulKada_Init(Model *self);
void BonneDrache_SaulKada_SpinAndCrash(Model *self);
void BonneDrache_TurnTowardHeading(Model *self);
int BonneDrache_SaulKada_CollideWithMap(Model *self);
extern uint8_t g_bonneDracheCruiseTimes[];

#endif

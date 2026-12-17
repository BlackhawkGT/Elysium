#ifndef MML2_GATZ_SCENE_STATES_H
#define MML2_GATZ_SCENE_STATES_H

#include "entity.h"
#include "state_tables.h"

extern ActorSceneFunc g_gatzOpeningPart2Variants[];

void Gatz_AfterForbiddenIsland_RunVariantStateAndAnimate(Actor *self);
void UpdateGatz_OpeningPart2(Actor *self);

#endif

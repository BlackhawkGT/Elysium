#ifndef MML2_DISTANT_GATZ_SCENES_H
#define MML2_DISTANT_GATZ_SCENES_H

#include "entity.h"
#include "handler_tables.h"
#include "scene_actors.h"
#include "state_tables.h"

extern Handler g_distantGatzVariants[];

void SpawnCutsceneBattleEffectSet(Actor *owner, uint32_t kind);
void UpdateDistantGatz(Actor *self);

#endif

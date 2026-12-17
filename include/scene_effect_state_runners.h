#ifndef MML2_SCENE_EFFECT_STATE_RUNNERS_H
#define MML2_SCENE_EFFECT_STATE_RUNNERS_H

#include "entity_pool_updates.h"

extern UnitFunc *g_cutsceneLightEffectStates[];
extern UnitFunc *g_flutterECutsceneLightEffectStates[];

void UpdateCutsceneLightEffect(Unit *self);
void UpdateCutsceneLightEffect_FlutterE(Unit *self);

#endif

#ifndef MML2_FLUTTER_SCENE_EFFECT_FUNCTIONS_H
#define MML2_FLUTTER_SCENE_EFFECT_FUNCTIONS_H

#include "collision_shape.h"
#include "effect_sprite.h"
#include "entity.h"
#include "scalar_types.h"

extern CollisionShape g_arcAndBounceCollisionShape;
extern uint16_t g_flutterTintValueSteps[6];
extern SpriteKeyframeSettings g_flutterTintKeyframeSettings[5];

void FlutterSceneEffects_StartOrangeTint(Unit *self);
void FlutterSceneEffects_RiseAndAnimate(Unit *effect);
void FlutterSceneEffects_FadeWhiteFlash(Unit *self);
void FlutterSceneEffects_StartTrail(Unit *self);

#endif

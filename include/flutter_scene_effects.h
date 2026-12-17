#ifndef MML2_FLUTTER_SCENE_EFFECTS_H
#define MML2_FLUTTER_SCENE_EFFECTS_H

#include "scalar_types.h"
#include "entity.h"
#include "effect_sprite.h"

typedef struct FlutterSceneEffectSpot {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t spare;
} FlutterSceneEffectSpot;

extern FlutterSceneEffectSpot g_flutterTalkScenesEffectSpots[8];

extern uint16_t g_arcUntilCollisionStartValues[4];
extern SpriteKeyframe g_arcUntilCollisionKeyframes[3][16];
extern uint8_t g_arcUntilCollisionKeyframeSettings[];
extern uint8_t g_arcAndSpawnKeyframeSettings[];
extern SpriteKeyframe g_arcAndSpawnKeyframes[1][16];
extern CollisionShape g_arcAndSpawnCollisionShape[2];

void AddUnitHitSphere(Unit *self);
void Flutter_ForbiddenIslandFlight_Init(Actor *self, void *data);
void Flutter_ForbiddenIslandFlight_FlyForward(Actor *self, void *data);
void Flutter_NinoArrival_FlyForward(Actor *self);
void Flutter_NinoArrival_FlyForwardTurning(Actor *self);
void Flutter_SpawnSmoke(EntityPosition *spot);

#endif

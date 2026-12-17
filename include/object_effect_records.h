#ifndef MML2_OBJECT_EFFECT_RECORDS_H
#define MML2_OBJECT_EFFECT_RECORDS_H

#include "collision_shape.h"
#include "player.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "entity.h"
#include "scene_objects.h"

extern CollisionShape g_appleCollisionShape;
extern CollisionCylinder g_appleExtraCollisionShapes[];
extern CollisionShape g_founderStatueCollisionShape;
extern CollisionShape g_energyBallShotCollisionShape;
extern uint16_t g_slidingDoorLockFlags[];

EntityPosition GetSeraDashOrbPartPosition(SceneObject *self, SeraDashOrbData *data);
void DrawSeraDashOrbGlow(SceneObject *self, SeraDashOrbData *data);

#endif

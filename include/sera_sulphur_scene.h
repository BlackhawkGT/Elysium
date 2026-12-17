#ifndef MML2_SERA_SULPHUR_SCENE_H
#define MML2_SERA_SULPHUR_SCENE_H

#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"
#include "collision_shape.h"

extern FaceAnimation g_seraSulphurBottomEyeAnimations[];
extern FaceAnimation g_seraSulphurBottomMouthAnimations[];

void Sera_SulphurBottom_RunVariant(Actor *self, EventScene *scene);

extern CollisionShape g_seraAfterGeetzBattleCollisionShape;
extern FaceAnimation g_seraAfterGeetzBattleEyeAnimations[];
extern FaceAnimation g_seraAfterGeetzBattleMouthAnimations[];

#endif

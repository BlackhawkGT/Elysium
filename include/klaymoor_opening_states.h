#ifndef MML2_KLAYMOOR_OPENING_STATES_H
#define MML2_KLAYMOOR_OPENING_STATES_H
#include "entity.h"
#include "face_animation.h"
#include "event_scene.h"
#include "scene_actors.h"
#include "collision_shape.h"
#include "player.h"
#include "struct_copies.h"
extern SceneActorFunc g_klaymoorOpeningPart1Scenes[];
extern void (*g_klaymoorOpeningPart2Variants[])(Actor *self, EventScene *scene);
extern CollisionShape g_klaymoorOpeningPart1CollisionShape;
extern CollisionShape g_klaymoorOpeningPart2CollisionShape;
extern FaceAnimation g_klaymoorOpeningEyeAnimations[];
#endif

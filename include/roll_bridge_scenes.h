#ifndef MML2_ROLL_BRIDGE_SCENES_H
#define MML2_ROLL_BRIDGE_SCENES_H

#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"
#include "state_tables.h"

extern CollisionShape g_rollFlutterBridgeSceneCollisionShape;
extern CollisionShape g_rollSulphurBottomSceneCollisionShape;
extern FaceAnimation g_rollFlutterQuestionsEyeAnimations[];
extern FaceAnimation g_rollFlutterQuestionsMouthAnimations[];
extern FaceAnimation g_rollSulphurBottomSceneEyeAnimations[];
extern FaceAnimation g_rollSulphurBottomSceneMouthAnimations[];
extern ActorSceneFunc g_rollFlutterBridgeSceneVariants[];
extern ActorSceneFunc g_rollSulphurBottomSceneVariants[];

void Roll_FlutterQuestions_PlayScriptedScene(Actor *self, EventScene *scene);

void Roll_FlutterQuestions_RunSceneActor(Actor *self, EventScene *scene);

#endif

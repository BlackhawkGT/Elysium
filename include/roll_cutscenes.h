#ifndef MML2_ROLL_CUTSCENES_H
#define MML2_ROLL_CUTSCENES_H

#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"
#include "handler_tables.h"
#include "state_tables.h"

typedef struct RollNinoArrivalData {
    Actor *linked; /* the actor she brings along, or 0 */
    FaceMotion face;
} RollNinoArrivalData;
#define ROLL_NINO_ARRIVAL_DATA(e) ((RollNinoArrivalData *)&(e)->data)

extern ActorFunc g_rollNinoArrivalStates[];
extern ActorFunc g_rollFlyingShipDockSceneStates[];
extern ActorSceneFunc g_rollAfterGeetzBattleVariants[];
extern ActorSceneFunc g_rollFlutterBeforeElysiumVariants[];
extern Handler g_rollSulphurBottomStates[];
extern ActorDataFunc g_rollEndingStates[];
extern CollisionShape g_rollAfterGeetzBattleCollisionShape;
extern FaceAnimation g_rollAfterGeetzBattleEyeAnimations[];
extern FaceAnimation g_rollAfterGeetzBattleMouthAnimations[];
extern FaceAnimation g_rollSulphurBottomEyeAnimations[];
extern FaceAnimation g_rollSulphurBottomMouthAnimations[];
extern FaceCue g_rollEndingAnimation2EyeCues[2];
extern FaceCue g_rollEndingAnimation2MouthCues[2];
extern FaceCue g_rollEndingAnimation3EyeCues[2];
extern FaceCue g_rollEndingAnimation3MouthCues[3];
extern FaceCue g_rollEndingAnimation4EyeCues[2];
extern FaceCue g_rollEndingAnimation4MouthCues[2];
extern FaceCue g_rollEndingAnimation5EyeCues[2];
extern FaceCue g_rollEndingAnimation5MouthCues[3];
extern FaceCue g_rollEndingAnimation6EyeCues[2];
extern FaceCue g_rollEndingAnimation6MouthCues[3];
extern FaceCue g_rollEndingAnimation7EyeCues[2];
extern FaceCue g_rollEndingAnimation7MouthCues[7];

void Roll_SulphurBottom_RunVariant(Actor *self, EventScene *scene);

#endif

#ifndef MML2_BARRELL_SCENE_H
#define MML2_BARRELL_SCENE_H

#include "entity.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "part_swap_sequence.h"
#include "state_tables.h"
#include "collision_shape.h"

extern ActorFunc g_barrellAfterForbiddenIslandStates[];
extern ActorSceneFunc g_barrellOpeningPart2Variants[];
extern ActorSceneFunc g_barrellGrampsShipSceneVariants[];
extern ActorSceneFunc g_barrellAfterGeetzBattleVariants[];
extern ActorSceneFunc g_barrellSulphurBottomStates[];
extern ActorSceneFunc g_barrellVariants[];
extern ActorSceneFunc g_sulphurBottomDeckBarrellVariants[];
extern ActorSceneFunc g_barrellEndingStates[];
extern ActorSceneFunc g_barrellEndingSteps[2];
extern CollisionShape g_barrellGrampsShipSceneCollisionShape;
extern CollisionShape g_barrellAfterGeetzBattleCollisionShape;
extern uint16_t g_barrellEndingTalkCues[][2];
extern ActorFunc *g_barrellAfterForbiddenIslandSceneSteps[];
extern FaceAnimation g_barrellAfterForbiddenIslandEyeAnimations[];
extern FaceAnimation g_barrellAfterForbiddenIslandMouthAnimations[];
extern FaceCue g_barrellSceneAnimation6EyeCues[];
extern FaceCue g_barrellSceneAnimation6MouthCues[];
extern FaceCue g_barrellSceneAnimation7To8EyeCues[];
extern FaceCue g_barrellSceneAnimation7To8MouthCues[];
extern FaceCue g_barrellSceneAnimation11To16EyeCues[];
extern FaceCue g_barrellSceneAnimation11To16MouthCues[];
extern FaceCue g_barrellSceneAnimation3To5EyeCues[];
extern FaceCue g_barrellSceneAnimation3To5MouthCues[];

void Barrell_AfterForbiddenIsland_RunSceneStepAndAnimate(Actor *self);
void Barrell_AfterForbiddenIsland_StepPartSwap(Actor *self);
void Barrell_OpeningPart2_SwapParts(Actor *self);
void Barrell_SwapPartVisibility(Actor *self);
void Barrell_GrampsShipScene_TalkOnCue2(Actor *self, EventScene *scene);
void Barrell_SulphurBottom_Init(Actor *self, EventScene *scene);
void Barrell_RunVariant(Actor *self, EventScene *scene);
void Barrell_SulphurBottomDeck_RunVariant(Actor *self, EventScene *scene);
void UpdateBarrell_SulphurBottom(Actor *self);
void Barrell_Ending_SwapParts(Actor *self);
void SetSceneMotionTrackIndices(PartSwapSequence *trackData, unsigned firstIndex, unsigned secondIndex);

void Barrell_Ending_CloseMouth(Actor *self, EventScene *scene);
void Barrell_Ending_TalkOnCues(Actor *self, EventScene *scene);

#endif
